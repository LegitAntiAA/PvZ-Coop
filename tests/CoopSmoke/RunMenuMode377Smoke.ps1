#requires -Version 5.1
[CmdletBinding()]
param([Parameter(Mandatory=$true)][string]$GameExe,[string]$RepoPath='',
    [string]$ArtifactsRoot='',[ValidateRange(90,300)][int]$TimeoutSeconds=150)
$ErrorActionPreference='Stop'
if(!$RepoPath){
    $relative=if(Test-Path -LiteralPath (Join-Path $PSScriptRoot 'RunCoopSmoke.ps1')){'../..'}else{'../../../..'}
    $RepoPath=(Resolve-Path -LiteralPath (Join-Path $PSScriptRoot $relative)).Path
}
if(!$ArtifactsRoot){$ArtifactsRoot=Join-Path $RepoPath 'work/fusion/stage377/menu-pair'}
$protocolMatch=[regex]::Match((Get-Content -LiteralPath (Join-Path $RepoPath 'Lawn/Net/NetCommon.cpp') -Raw),'NET_PROTOCOL_VERSION\s*=\s*(\d+)')
if(!$protocolMatch.Success){throw 'Current protocol definition missing.'}
$menuProtocol=[int]$protocolMatch.Groups[1].Value
$menuArtifacts=$ArtifactsRoot
. (Join-Path $RepoPath 'tests/CoopSmoke/RunCoopSmoke.ps1') -FunctionsOnly -Background -GameExe $GameExe `
    -ArtifactsRoot $ArtifactsRoot -TimeoutSeconds $TimeoutSeconds -HostWindowWidth 1066 -ClientWindowWidth 800
$ArtifactsRoot=$menuArtifacts;$GameExe=Get-NormalizedPath $GameExe
$exeHash=(Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash
$runId=[guid]::NewGuid().ToString('N');$run=Join-Path (Get-NormalizedPath $ArtifactsRoot) $runId
$hostRoot=Join-Path $run 'host';$clientRoot=Join-Path $run 'client'
$hostLogs=Join-Path $hostRoot 'logs';$clientLogs=Join-Path $clientRoot 'logs'
$hostProcess=$null;$clientProcess=$null;$failure='';$frames=@();$saved=@{}
foreach($entry in @(Get-ChildItem Env: | Where-Object Name -like 'PVZ_COOP_SMOKE_*')){$saved[$entry.Name]=$entry.Value}
foreach($name in @('PVZ_COOP_SMOKE_MENU_MODE377','PVZ_COOP_SMOKE_HIDE_CONTROL_CHAT','PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY')){if(!$saved.ContainsKey($name)){$saved[$name]=$null}}
try{
    if(@(Get-CimInstance Win32_Process -Filter "Name='PlantsVsZombies.exe'").Count){throw 'Existing game lease is active.'}
    foreach($name in $saved.Keys){[Environment]::SetEnvironmentVariable($name,$null,'Process')}
    $env:PVZ_COOP_SMOKE_MENU_MODE377='1';$env:PVZ_COOP_SMOKE_HIDE_CONTROL_CHAT='1';$env:PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY='1'
    $port=Get-FreeLoopbackPort
    foreach($role in @('host','client')){
        $root=if($role-eq 'host'){$hostRoot}else{$clientRoot};$width=if($role-eq 'host'){1066}else{800}
        Ensure-Directory (Join-Path $root 'logs');Ensure-Directory (Join-Path $root 'appdata')
        Write-CoopConfig -Path (Join-Path $root 'coop.ini') -Nickname ('M377'+$role) -WindowWidth $width -WindowHeight 600
        Write-SmokeManifest -Path (Join-Path $root 'smoke.ini') -Role $role -Nickname ('M377'+$role) `
            -AppDataDirectory (Join-Path $root 'appdata') -ConfigPath (Join-Path $root 'coop.ini') -LogDirectory (Join-Path $root 'logs') `
            -ResultPath (Join-Path $root 'result.json') -SelectedPort $port -SelectedMode adventure -SelectedLevel 1 -SelectedSeed 424242 `
            -SelectedTimeoutMs ($TimeoutSeconds*1000) -RequiredSnapshots 1 -SelectedSkipIntro 0
    }
    $hostProcess=Start-SmokeProcess -Executable $GameExe -WorkingDirectory (Split-Path -Parent $GameExe) -ManifestPath (Join-Path $hostRoot 'smoke.ini') -Role host -RunId $runId -EnableUnicodeChat $false
    Save-PidLedger -Path (Join-Path $run 'pids.json') -Executable $GameExe -HostProcess $hostProcess -ClientProcess $null
    Wait-ForLogPattern -LogDirectory $hostLogs -Pattern ('(?im)host listening port='+$port+'\b') -Process $hostProcess -Role host -TimeoutSeconds 120
    $clientProcess=Start-SmokeProcess -Executable $GameExe -WorkingDirectory (Split-Path -Parent $GameExe) -ManifestPath (Join-Path $clientRoot 'smoke.ini') -Role client -RunId $runId -EnableUnicodeChat $false
    Save-PidLedger -Path (Join-Path $run 'pids.json') -Executable $GameExe -HostProcess $hostProcess -ClientProcess $clientProcess
    $results=@(Wait-ForResults -HostResultPath (Join-Path $hostRoot 'result.json') -ClientResultPath (Join-Path $clientRoot 'result.json') `
        -HostProcess $hostProcess -ClientProcess $clientProcess -HostLogDirectory $hostLogs -ClientLogDirectory $clientLogs -TimeoutSeconds $TimeoutSeconds)
    if($results.Count-ne 2){throw 'Expected two real peer results.'}
    if((@($results.role|Sort-Object)-join ',')-ne 'client,host'){throw 'Actual host/client roles differ.'}
    foreach($result in $results){if($result.status-ne 'pass' -or $result.mode-ne 'adventure' -or [int]$result.protocol-ne $menuProtocol -or [int]$result.snapshotsSent-ne 0 -or [int]$result.snapshotsApplied-ne 0){throw 'Menu fixture status/protocol/mode/no-board snapshots differ.'}}
    foreach($role in @('host','client')){
        $logs=if($role-eq 'host'){$hostLogs}else{$clientLogs};$process=if($role-eq 'host'){$hostProcess}else{$clientProcess}
        Wait-ForLogPattern -LogDirectory $logs -Pattern ('SMOKE_MENU_MODE377_COMPLETE role='+$role+' ') -Process $process -Role $role -TimeoutSeconds 10
    }
}catch{$failure=$_.Exception.Message}
finally{
    foreach($name in $saved.Keys){[Environment]::SetEnvironmentVariable($name,$saved[$name],'Process')}
    $clientStopped=Stop-OwnedProcess -Process $clientProcess -Role client
    $hostStopped=Stop-OwnedProcess -Process $hostProcess -Role host
    if(!$clientStopped -or !$hostStopped){$failure+=' Owned cleanup failed.'}
}
if(!$failure){try{
    Add-Type -AssemblyName System.Drawing
    foreach($role in @('host','client')){
        $logs=if($role-eq 'host'){$hostLogs}else{$clientLogs};$root=if($role-eq 'host'){$hostRoot}else{$clientRoot};$width=if($role-eq 'host'){1066}else{800}
        $text=Get-CombinedLogText $logs
        if($text-match 'SMOKE_FAIL|SMOKE_STOPPED|seq-gap'){throw ('Native failure: '+$role)}
        foreach($stage in 0..2){
            $mode=if($stage-eq 1){'Fusion'}else{'Classic'};$active=if($stage-eq 1){1}else{0}
            $pattern='(?i)SMOKE_MENU_MODE377_STATE role='+$role+' stage='+$stage+' mode='+$mode+' sourceActive='+$active+' noBoard=1 noChooser=1 capturedDraw=\d+ nativeRenderer=1 authoritativeLobby=1'
            if($text-notmatch $pattern){throw ('Missing authoritative fresh menu state: '+$role+' stage'+$stage)}
        }
        $settled=[regex]::Match($text,'SMOKE_MENU_MODE377_STATE role='+$role+' stage=1 [^\r\n]*sourceEntranceSettledMs=(\d+)')
        if(!$settled.Success -or [int]$settled.Groups[1].Value-lt 2000){throw ('Source MainMenu entrance captured before2s: '+$role)}
        if($text-notmatch ('SMOKE_MENU_MODE377_COMPLETE role='+$role+' switches=2 noBoard=1 hostInputOnly=1 peerEcho=1 freshFrames=3 visualReviewPending=1')){throw 'Missing menu completion proof.'}
        $selects=@([regex]::Matches($text,'SMOKE_MENU_MODE377_SELECT role=host stage=([12]) mode=(\w+) nativeSDL=1'))
        if(($role-eq 'host' -and $selects.Count-ne 2)-or($role-eq 'client' -and $selects.Count-ne 0)){throw 'Mode input did not belong exclusively to host twice.'}
        if($role-eq 'host' -and ($text-notmatch '(?i)content mode broadcast mode=fusion' -or $text-notmatch '(?i)content mode broadcast mode=classic')){throw 'Existing authoritative lobby broadcast path missing.'}
        foreach($tag in @('pair_classic_initial','pair_fusion','pair_classic_return')){
            $path=Join-Path $root ('presentation377_'+$tag+'.bmp')
            if(!(Test-Path -LiteralPath $path -PathType Leaf)){throw ('Missing native frame '+$path)}
            $bitmap=[Drawing.Bitmap]::new($path)
            try{
                if($bitmap.Width-ne $width -or $bitmap.Height-ne 600){throw 'Wrong native frame dimensions.'}
                $colors=[Collections.Generic.HashSet[int]]::new()
                for($y=16;$y-lt 600;$y+=31){for($x=16;$x-lt $width;$x+=37){[void]$colors.Add($bitmap.GetPixel($x,$y).ToArgb())}}
                if($colors.Count-lt 8){throw 'Blank native frame.'}
            }finally{$bitmap.Dispose()}
            $frames+=@{role=$role;tag=$tag;path=$path;sha256=(Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash}
        }
    }
    if((Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash-ne $exeHash){throw 'Executable changed during fixture.'}
}catch{$failure=$_.Exception.Message}}
Ensure-Directory $run
@{status=$(if($failure){'Failed'}else{'Passed'});error=$failure;task='W10 paired menu';executable_sha256=$exeHash;frames=$frames;board='Not started';switches='Host SDL Classic->Fusion->Classic; client authoritative lobby echo';visualReview='Pending Root inspection of both peers profile baseline/build text/source art/Classic restore';owned_cleanup=[bool]($clientStopped-and $hostStopped)}|ConvertTo-Json -Depth 6|Set-Content -LiteralPath (Join-Path $run 'summary.json') -Encoding UTF8
if($failure){throw ('MenuMode377 failed: '+$failure+'; '+$run)}
Write-SmokeStatus ('MenuMode377 paired flow Passed; six native frames; visual review pending: '+$run)
