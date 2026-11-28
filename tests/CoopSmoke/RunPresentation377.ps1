#requires -Version 5.1
[CmdletBinding()]
param(
    [Parameter(Mandatory=$true)][string]$GameExe,
    [ValidateSet(800,1066)][int]$WindowWidth=800,
    [switch]$PortraitPages,
    [ValidateRange(90,300)][int]$TimeoutSeconds=150,
    [string]$ArtifactsRoot=''
)
$ErrorActionPreference='Stop'
$presentationWidth=$WindowWidth
$presentationPages=[bool]$PortraitPages
$presentationArtifacts=$ArtifactsRoot
$presentationRepo=(Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '../..')).Path
. (Join-Path $presentationRepo 'tests/CoopSmoke/RunCoopSmoke.ps1') -FunctionsOnly -Background `
    -GameExe $GameExe -TimeoutSeconds $TimeoutSeconds -HostWindowWidth $presentationWidth -ClientWindowWidth $presentationWidth
$GameExe=Get-NormalizedPath $GameExe
if(-not(Test-Path -LiteralPath $GameExe -PathType Leaf)){throw 'Missing game executable'}
$ArtifactsRoot=$presentationArtifacts
if([string]::IsNullOrWhiteSpace($ArtifactsRoot)){$ArtifactsRoot=Join-Path $presentationRepo 'work/fusion/stage377/presentation'}
$presentationRunId=[Guid]::NewGuid().ToString('N')
$presentationRun=Join-Path (Get-NormalizedPath $ArtifactsRoot) ('run_'+$presentationWidth+'_'+$presentationRunId)
$presentationHost=Join-Path $presentationRun 'host'
$presentationLogs=Join-Path $presentationHost 'logs'
$presentationResult=Join-Path $presentationHost 'result.json'
$presentationProcess=$null
$presentationPassed=$false
$presentationError=''
$presentationEnvironment=@{}
foreach($item in Get-ChildItem Env: | Where-Object Name -Like 'PVZ_COOP_SMOKE_*'){$presentationEnvironment[$item.Name]=$item.Value}
if(!$presentationEnvironment.ContainsKey('PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY')){$presentationEnvironment['PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY']=$null}
if(!$presentationEnvironment.ContainsKey('PVZ_COOP_SMOKE_PORTRAIT_PAGES377')){$presentationEnvironment['PVZ_COOP_SMOKE_PORTRAIT_PAGES377']=$null}
$presentationFrames=@()
$presentationLatency=@()
$presentationExeHash=(Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash
try{
    foreach($name in $presentationEnvironment.Keys){[Environment]::SetEnvironmentVariable($name,$null,'Process')}
    $env:PVZ_COOP_SMOKE_PRESENTATION377='1'
    $env:PVZ_COOP_SMOKE_FUSION_NATIVE='1'
    $env:PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY='1'
    if($presentationPages){$env:PVZ_COOP_SMOKE_PORTRAIT_PAGES377='1'}
    Ensure-Directory $presentationLogs
    Ensure-Directory (Join-Path $presentationHost 'appdata')
    $presentationPort=Get-FreeLoopbackPort
    Write-CoopConfig -Path (Join-Path $presentationHost 'coop.ini') -Nickname Presentation377 -WindowWidth $presentationWidth -WindowHeight 600
    Write-SmokeManifest -Path (Join-Path $presentationHost 'smoke.ini') -Role host -Nickname Presentation377 `
        -AppDataDirectory (Join-Path $presentationHost 'appdata') -ConfigPath (Join-Path $presentationHost 'coop.ini') `
        -LogDirectory $presentationLogs -ResultPath $presentationResult -SelectedPort $presentationPort -SelectedMode fusion_validation `
        -SelectedLevel 1 -SelectedSeed 424242 -SelectedTimeoutMs ($TimeoutSeconds*1000) -RequiredSnapshots 1 -SelectedSkipIntro 0
    $presentationProcess=Start-SmokeProcess -Executable $GameExe -WorkingDirectory (Split-Path -Parent $GameExe) `
        -ManifestPath (Join-Path $presentationHost 'smoke.ini') -Role host -RunId $presentationRunId -EnableUnicodeChat $false
    Save-PidLedger -Path (Join-Path $presentationRun 'pids.json') -Executable $GameExe -HostProcess $presentationProcess -ClientProcess $null
    Wait-ForLogPattern -LogDirectory $presentationLogs -Pattern '(?im)host listening port=' `
        -Process $presentationProcess -Role host -TimeoutSeconds ([Math]::Min(60,$TimeoutSeconds))
    $presentationProcess.Refresh()
    $presentationDeadline=[DateTime]::UtcNow.AddSeconds($TimeoutSeconds)
    while(-not(Test-Path -LiteralPath $presentationResult -PathType Leaf)){
        if([DateTime]::UtcNow -ge $presentationDeadline){throw 'Presentation377 UI result timed out'}
        if($presentationProcess.HasExited){throw ('Presentation377 exited without result: '+$presentationProcess.ExitCode)}
        if(-not(Test-OwnedProcessIdentity $presentationProcess)){throw 'Owned presentation377 process identity changed'}
        Assert-NoLiveFailure -HostLogDirectory $presentationLogs -ClientLogDirectory $presentationLogs
        Start-Sleep -Milliseconds 200
    }
    $presentationResultData=Get-Content -LiteralPath $presentationResult -Raw -Encoding UTF8 | ConvertFrom-Json
    if($presentationResultData.status -ne 'pass' -or $presentationResultData.role -ne 'host' -or $presentationResultData.mode -ne 'fusion_validation'){
        throw ('Presentation377 failed: '+($presentationResultData|ConvertTo-Json -Compress))
    }
    # Result JSON can become visible before the buffered diagnostic sink flushes.
    Wait-ForLogPattern -LogDirectory $presentationLogs -Pattern 'SMOKE_PRESENTATION377_COMPLETE nativeSDL=1 noBoard=1 mini206Portrait=1' `
        -Process $presentationProcess -Role host -TimeoutSeconds 15
    $presentationText=Get-CombinedLogText $presentationLogs
    if($presentationText -notmatch 'SMOKE_PRESENTATION377_COMPLETE nativeSDL=1 noBoard=1 mini206Portrait=1'){
        throw 'Presentation377 completion evidence missing'
    }
    $presentationTags=@('menu','modes','zen_refusal','zen_returned','book_index_cold','plants','book_index_warm','zombies','mini_kirov206','store','complete_menu')
    if($presentationPages){
        if($presentationText -notmatch 'SMOKE_PORTRAIT_PAGES377_COMPLETE plantPages=8 zombiePages=4 catalogIDs=369 page3To0Revisits=2 readyAfterActualDraw=1 nativeSDL=1 offlineAlphaAudit=Required'){throw 'All-page portrait completion proof missing'}
        $readyMatches=@([regex]::Matches($presentationText,'SMOKE_PORTRAIT_PAGES377_READY group=(plants|zombies) page=(\d+) visit=(\d+) visible=(\d+) ready=(\d+) baked=1 actualDraw=(\d+) freshDraws=(\d+)'))
        if($readyMatches.Count -ne 14){throw 'Expected fourteen all-visible portrait readiness proofs'}
        foreach($group in @('plants','zombies')){
            $visits=if($group -eq 'plants'){@(0,1,2,3,0,4,5,6,7)}else{@(0,1,2,3,0)}
            for($visit=0;$visit -lt $visits.Count;$visit++){
                $page=$visits[$visit]
                $proof=@($readyMatches|Where-Object {$_.Groups[1].Value -eq $group -and [int]$_.Groups[3].Value -eq $visit})
                $visible=if($group -eq 'plants'){if($page -eq 7){1}else{40}}else{if($page -eq 3){13}else{25}}
                if($proof.Count -ne 1 -or [int]$proof[0].Groups[2].Value -ne $page -or [int]$proof[0].Groups[4].Value -ne $visible -or [int]$proof[0].Groups[5].Value -ne $visible -or [int]$proof[0].Groups[7].Value -lt 2){throw ('Incomplete visible portrait proof '+$group+'/'+$visit)}
                $presentationTags+=('portraits_'+$group+'_page'+$page+$(if($visit -eq 4){'_revisit'}else{''}))
            }
        }
    }
    foreach($tag in $presentationTags){
        if($presentationText -notmatch ('SMOKE_PRESENTATION377_FRAME tag='+$tag+' width='+$presentationWidth+' ')){
            throw ('Missing actual UI screenshot evidence: '+$tag)
        }
        $presentationFrame=Get-ChildItem -LiteralPath $presentationLogs -File -Recurse -Filter ('presentation377_'+$tag+'.bmp')|Select-Object -First 1
        if(-not $presentationFrame){$presentationFrame=Get-ChildItem -LiteralPath $presentationHost -File -Recurse -Filter ('presentation377_'+$tag+'.bmp')|Select-Object -First 1}
        if(-not $presentationFrame){throw ('Missing actual frame file: '+$tag)}
        $presentationFrames+=@{tag=$tag;path=$presentationFrame.FullName;sha256=(Get-FileHash -LiteralPath $presentationFrame.FullName -Algorithm SHA256).Hash}
    }
    foreach($match in [regex]::Matches($presentationText,'SMOKE_PRESENTATION377_LATENCY tag=(\S+) ms=([0-9.]+) qpc=1 actualDraw=1')){
        $presentationLatency+=@{tag=$match.Groups[1].Value;milliseconds=[double]::Parse($match.Groups[2].Value,[Globalization.CultureInfo]::InvariantCulture)}
    }
    if($presentationLatency.Count -lt 5){throw 'Missing measured cold/warm/tab/mini206 QPC timings'}
    if((Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash -ne $presentationExeHash){throw 'Executable changed during owned run'}
    Request-OwnedProcessClose -Process $presentationProcess -Role host
    Wait-ForCleanProcessExit -Process $presentationProcess -Role host -TimeoutSeconds 15
    $presentationPassed=$true
}catch{
    $presentationError=$_.Exception.Message
    Write-SmokeStatus ('Presentation377 Failed: '+$presentationError)
}finally{
    [Environment]::SetEnvironmentVariable('PVZ_COOP_SMOKE_PRESENTATION377',$null,'Process')
    [Environment]::SetEnvironmentVariable('PVZ_COOP_SMOKE_FUSION_NATIVE',$null,'Process')
    foreach($name in $presentationEnvironment.Keys){[Environment]::SetEnvironmentVariable($name,$presentationEnvironment[$name],'Process')}
    $presentationStopped=Stop-OwnedProcess -Process $presentationProcess -Role host
    if(-not $presentationStopped){$presentationPassed=$false;$presentationError+=' Owned process cleanup failed.'}
    Ensure-Directory $presentationRun
    $presentationSummary=@{status=$(if($presentationPassed){'Passed'}else{'Failed'});task='TASK377-UI-QA';width=$presentationWidth;error=$presentationError;
        executable_sha256=$presentationExeHash;process_cleaned=[bool]$presentationStopped;frames=$presentationFrames;latencies=$presentationLatency;all_portrait_pages=$presentationPages;
        visual_review='Not executed by runner; Root must inspect typography, panel edges, background and Store lamp/button alignment';
        performance_acceptance='Measured timings only; compare observed cold/warm timings. No fixed latency threshold is asserted.'}
    Write-Utf8NoBom -Path (Join-Path $presentationRun 'summary.json') -Text (($presentationSummary|ConvertTo-Json -Depth 6)+[Environment]::NewLine)
}
if(-not $presentationPassed){throw ('Presentation377 Failed: '+$presentationError+'; artifacts: '+$presentationRun)}
Write-SmokeStatus ('Presentation377 structural/UI flow Passed; visual review pending: '+$presentationRun)
