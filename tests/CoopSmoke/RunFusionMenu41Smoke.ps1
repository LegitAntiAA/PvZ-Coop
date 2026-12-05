#requires -Version 5.1
[CmdletBinding()]
param([Parameter(Mandatory=$true)][string]$GameExe,[ValidateSet(800,1066)][int]$WindowWidth=1066,
    [ValidateRange(120,600)][int]$TimeoutSeconds=300,[ValidateSet('ru','en')][string]$ExpectedLocale='ru',[string]$RepoPath='',[string]$ArtifactsRoot='', [switch]$OfflineAdventure,[switch]$PortraitPages)
$ErrorActionPreference='Stop'
if(!$RepoPath){$RepoPath=[IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../..'))}
if(!$ArtifactsRoot){$ArtifactsRoot=Join-Path $RepoPath 'work/fusion/v41/menu41-all'}
$requestedArtifacts=$ArtifactsRoot
. (Join-Path $RepoPath 'tests/CoopSmoke/RunCoopSmoke.ps1') -FunctionsOnly -Background -GameExe $GameExe -TimeoutSeconds $TimeoutSeconds
$ArtifactsRoot=$requestedArtifacts;$GameExe=Get-NormalizedPath $GameExe
$hash=(Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash
$runId=[Guid]::NewGuid().ToString('N');$run=Join-Path (Get-NormalizedPath $ArtifactsRoot) $runId
$root=Join-Path $run 'host';$logs=Join-Path $root 'logs';$result=Join-Path $root 'result.json'
$process=$null;$failure='';$frames=@();$environment=@{}
foreach($item in Get-ChildItem Env: | Where-Object Name -like 'PVZ_COOP_SMOKE_*'){$environment[$item.Name]=$item.Value}
foreach($key in @('PVZ_COOP_SMOKE_FUSION_MENU41','PVZ_COOP_SMOKE_FUSION_MENU41_LOCALE','PVZ_COOP_SMOKE_FUSION_SOLO41','PVZ_COOP_SMOKE_FUSION_NATIVE','PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY','PVZ_COOP_SMOKE_PORTRAIT_PAGES377')){
    if(!$environment.ContainsKey($key)){$environment[$key]=$null}}
try{
    if(@(Get-CimInstance Win32_Process -Filter "Name='PlantsVsZombies.exe'").Count){throw 'Existing game lease is active; not touched.'}
    foreach($key in $environment.Keys){[Environment]::SetEnvironmentVariable($key,$null,'Process')}
    $env:PVZ_COOP_SMOKE_FUSION_MENU41_LOCALE=$ExpectedLocale;$env:PVZ_COOP_SMOKE_FUSION_MENU41='1';$env:PVZ_COOP_SMOKE_FUSION_NATIVE='1';$env:PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY='1'
    if($OfflineAdventure){$env:PVZ_COOP_SMOKE_FUSION_SOLO41='1'}
    if($PortraitPages){$env:PVZ_COOP_SMOKE_PORTRAIT_PAGES377='1'}
    Ensure-Directory $logs;Ensure-Directory (Join-Path $root 'appdata')
    Write-CoopConfig -Path (Join-Path $root 'coop.ini') -Nickname Menu41 -WindowWidth $WindowWidth -WindowHeight 600
    # The common config explicitly sets unlock_all_minigames=1 inside this private fixture.
    Write-SmokeManifest -Path (Join-Path $root 'smoke.ini') -Role host -Nickname Menu41 -AppDataDirectory (Join-Path $root 'appdata') `
        -ConfigPath (Join-Path $root 'coop.ini') -LogDirectory $logs -ResultPath $result -SelectedPort (Get-FreeLoopbackPort) `
        -SelectedMode fusion_validation -SelectedLevel 1 -SelectedSeed 424242 -SelectedTimeoutMs ($TimeoutSeconds*1000) -RequiredSnapshots 1 -SelectedSkipIntro 0
    $process=Start-SmokeProcess -Executable $GameExe -WorkingDirectory (Split-Path -Parent $GameExe) -ManifestPath (Join-Path $root 'smoke.ini') -Role host -RunId $runId -EnableUnicodeChat $false
    Save-PidLedger -Path (Join-Path $run 'pids.json') -Executable $GameExe -HostProcess $process -ClientProcess $null
    Wait-ForLogPattern -LogDirectory $logs -Pattern '(?im)host listening port=' -Process $process -Role host -TimeoutSeconds ([Math]::Max(120,$TimeoutSeconds))
    $deadline=[DateTime]::UtcNow.AddSeconds($TimeoutSeconds)
    $data=$null
    while(!($data=Read-JsonIfComplete -Path $result)){
        if([DateTime]::UtcNow-ge$deadline){throw 'Source menu41 result deadline.'}
        $process.Refresh();if($process.HasExited){throw ('Source menu41 exited without result: '+$process.ExitCode)}
        if(!(Test-OwnedProcessIdentity $process)){throw 'Owned Source menu41 process identity changed.'}
        Assert-NoLiveFailure -HostLogDirectory $logs -ClientLogDirectory $logs
        Start-Sleep -Milliseconds 200
    }
    if($data.status-ne'pass' -or $data.role-ne'host' -or $data.mode-ne'fusion_validation'){throw ('Source menu41 result failed: '+($data|ConvertTo-Json -Compress))}
    $marker='SMOKE_FUSION_MENU41_COMPLETE views=7 nativeSDL=1 fixtureUnlockAll=1 sourceActionIDs=1 classicRestore=1 deferredStart=1 validBoard=1 visualReviewPending=1'
    if($OfflineAdventure){$marker='SMOKE_FUSION_SOLO41_COMPLETE netActive=0 nativeSDL=1 validBoard=1'}
    Wait-ForLogPattern -LogDirectory $logs -Pattern $marker -Process $process -Role host -TimeoutSeconds 15
    $text=Get-CombinedLogText $logs;if(!$OfflineAdventure -and $text-notmatch ('SMOKE_FUSION_MENU41_COMPLETE [^\r\n]*locale='+$ExpectedLocale+'\b')){throw 'Missing actual installed-locale proof.'};if($text-match'SMOKE_FAIL|Access Violation|seq-gap'){throw 'Source menu41 native failure.'}
    Add-Type -AssemblyName System.Drawing
    if($PortraitPages){
        $catalog=Get-Content -LiteralPath (Join-Path (Split-Path -Parent $GameExe) 'fusion/almanac/portraits/manifest.json') -Raw -Encoding UTF8|ConvertFrom-Json
        $proofs=@([regex]::Matches($text,'SMOKE_PORTRAIT_PAGES377_READY group=(plants|zombies) page=(\d+) visit=(\d+) visible=(\d+) ready=(\d+) baked=1 actualDraw=(\d+) freshDraws=(\d+)'))
        $expected=0
        foreach($group in @('plants','zombies')){
            $count=@($catalog.groups.$group.PSObject.Properties).Count
            $capacity=if($group-eq'plants'){40}else{25}
            $pages=[int][Math]::Ceiling($count/[double]$capacity)
            $visits=@(0,1,2,3,0)+@(4..($pages-1));$expected+=$visits.Count
            for($visit=0;$visit-lt$visits.Count;$visit++){
                $page=$visits[$visit];$visible=[Math]::Min($capacity,$count-$page*$capacity)
                $proof=@($proofs|Where-Object{$_.Groups[1].Value-eq$group-and [int]$_.Groups[3].Value-eq$visit})
                if($proof.Count-ne1-or [int]$proof[0].Groups[2].Value-ne$page-or [int]$proof[0].Groups[4].Value-ne$visible-or [int]$proof[0].Groups[5].Value-ne$visible-or [int]$proof[0].Groups[7].Value-lt2){throw ('Incomplete actual portrait page '+$group+'/'+$page)}
                $tag='portraits_'+$group+'_page'+$page+$(if($visit-eq4){'_revisit'}else{''})
                $file=Join-Path $root ('presentation377_'+$tag+'.bmp')
                if(!(Test-Path -LiteralPath $file -PathType Leaf)){throw ('Missing actual portrait page frame '+$tag)}
                $frames+=@{tag=$tag;path=$file;sha256=(Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash}
            }
        }
        if($proofs.Count-ne$expected){throw 'Unexpected portrait readiness proof count'}
    }
    $tags=if($OfflineAdventure){@('solo_main','solo_board')}else{@('main','challenge','star_chapter1','star_chapter2','star_challenges','travel','unavailable_notice','native_almanac','hotlevels','nightsnow','nightsnow_scrolled','classic_restored','started_board')}
    foreach($tag in $tags){
        $file=Join-Path $root ('presentation377_menu41_'+$tag+'.bmp')
        if(!(Test-Path -LiteralPath $file -PathType Leaf)){throw ('Missing Source menu41 actual frame: '+$tag)}
        $image=[Drawing.Bitmap]::new($file)
        try{
            if($image.Width-ne$WindowWidth -or $image.Height-ne600){throw 'Source menu41 frame bounds mismatch.'}
            $colors=[Collections.Generic.HashSet[int]]::new()
            for($y=16;$y-lt600;$y+=31){for($x=16;$x-lt$WindowWidth;$x+=37){[void]$colors.Add($image.GetPixel($x,$y).ToArgb())}}
            if($colors.Count-lt8){throw ('Blank Source menu41 frame: '+$tag)}
        }finally{$image.Dispose()}
        $frames+=@{tag=$tag;path=$file;sha256=(Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash}
    }
    if((Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash-ne$hash){throw 'Game executable changed during Source menu41 fixture.'}
}catch{$failure=$_.Exception.Message}
finally{
    foreach($key in $environment.Keys){[Environment]::SetEnvironmentVariable($key,$environment[$key],'Process')}
    $stopped=Stop-OwnedProcess -Process $process -Role host
    if(!$stopped){$failure+=' Owned cleanup failed.'}
}
Ensure-Directory $run
@{task='Source menu41 seven views';status=$(if($failure){'Failed'}else{'Passed'});error=$failure;executable_sha256=$hash;frames=$frames;
  owned_cleanup=[bool]$stopped;locale=$ExpectedLocale;offlineAdventure=[bool]$OfflineAdventure;visualReview='Pending actual frame inspection; does not establish all campaigns or gameplay parity';fixture='Private profile/unlock_all_minigames=1; no user progress claims'}|
  ConvertTo-Json -Depth 6|Set-Content -LiteralPath (Join-Path $run 'summary.json') -Encoding UTF8
if($failure){throw ('Source menu41 failed: '+$failure+'; '+$run)}
Write-SmokeStatus ('Source menu41 seven-view native flow Passed; visual review pending: '+$run)
