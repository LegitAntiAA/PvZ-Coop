#requires -Version 5.1
[CmdletBinding()]
param(
    [string]$GameExe='',
    [string]$ArtifactsRoot='',
    [string]$RepoPath='',
    [ValidateSet(16,28)][int]$SourceLevel=16,
    [ValidateRange(180,1800)][int]$TimeoutSeconds=300,
    [int]$ExpectedProtocol=0,
    [switch]$Victory,
    [switch]$Perf377
)
$ErrorActionPreference='Stop'
if(!$RepoPath){
    $candidate=Get-Item -LiteralPath $PSScriptRoot
    while($candidate -and !(Test-Path -LiteralPath (Join-Path $candidate.FullName 'Lawn\Net\NetCommon.h') -PathType Leaf)){$candidate=$candidate.Parent}
    if(!$candidate){throw 'Cannot locate repository; pass -RepoPath.'}
    $RepoPath=$candidate.FullName
}
$RepoPath=[IO.Path]::GetFullPath($RepoPath)
if(!$GameExe){$GameExe=Join-Path $RepoPath 'build\ReleaseGOTY_Win32\bin\PlantsVsZombies.exe'}
if(!$ExpectedProtocol){
    $header=Get-Content -LiteralPath (Join-Path $RepoPath 'Lawn\Net\NetCommon.cpp') -Raw
    $version=[regex]::Match($header,'NET_PROTOCOL_VERSION\s*=\s*(\d+)')
    if(!$version.Success){throw 'Cannot read expected protocol.'}
    $ExpectedProtocol=[int]$version.Groups[1].Value
}
if(!$ArtifactsRoot){$ArtifactsRoot=Join-Path $RepoPath 'work\fusion\stage377\doom377'}
if($Victory -and $TimeoutSeconds -lt 900){$TimeoutSeconds=900}
. (Join-Path $RepoPath 'tests\CoopSmoke\RunCoopSmoke.ps1') -FunctionsOnly -Background -GameExe $GameExe -ArtifactsRoot $ArtifactsRoot -TimeoutSeconds $TimeoutSeconds -HostWindowWidth 1066 -ClientWindowWidth 800
$GameExe=Get-NormalizedPath $GameExe
$gameDir=Split-Path -Parent $GameExe
$exeSha=(Get-FileHash -LiteralPath $GameExe).Hash
$runId=[Guid]::NewGuid().ToString('N')
$runDir=Join-Path (Get-NormalizedPath $ArtifactsRoot) ('run_'+$runId)
$hostDir=Join-Path $runDir 'host';$clientDir=Join-Path $runDir 'client'
$hostLogs=Join-Path $hostDir 'logs';$clientLogs=Join-Path $clientDir 'logs'
$hostProcess=$null;$clientProcess=$null;$failure='';$frames=@();$common=@();$environment=@{}
foreach($entry in @(Get-ChildItem Env: | Where-Object Name -like 'PVZ_COOP_SMOKE_FUSION_*')){$environment[$entry.Name]=$entry.Value}
foreach($name in @('PVZ_COOP_SMOKE_FUSION_NATIVE','PVZ_COOP_SMOKE_FUSION_SOURCE273','PVZ_COOP_SMOKE_FUSION_DOOM377','PVZ_COOP_SMOKE_FUSION_DOOM377_LEVEL','PVZ_COOP_SMOKE_FUSION_DOOM377_VICTORY','PVZ_COOP_SMOKE_FUSION_PERF377','PVZ_COOP_SMOKE_HIDE_CONTROL_CHAT')){
    $environment[$name]=[Environment]::GetEnvironmentVariable($name,'Process')
}
try{
    if(@(Get-CimInstance Win32_Process -Filter "Name='PlantsVsZombies.exe'").Count){throw 'An existing game is running; it will not be touched.'}
    $port=Get-FreeLoopbackPort
    $completedFixture=([uint64]1 -shl ($SourceLevel-1))-1
    $soundCache=Join-Path $RepoPath 'work\fusion\batch40-269\smoke-cached-sounds'
    $stamp=Join-Path $soundCache 'main-pak.sha256'
    $cacheValid=(Test-Path -LiteralPath $stamp) -and ([IO.File]::ReadAllText($stamp).Trim() -eq (Get-FileHash -LiteralPath (Join-Path $gameDir 'main.pak')).Hash)
    foreach($role in @('host','client')){
        $root=if($role -eq 'host'){$hostDir}else{$clientDir}
        $width=if($role -eq 'host'){1066}else{800}
        $appDir=Join-Path $root 'appdata';$logDir=Join-Path $root 'logs'
        Ensure-Directory $appDir;Ensure-Directory $logDir
        if($cacheValid){$destination=Join-Path $appDir 'cached';Ensure-Directory $destination;Copy-Item -LiteralPath (Join-Path $soundCache 'sounds') -Destination $destination -Recurse}
        Write-CoopConfig -Path (Join-Path $root 'coop.ini') -Nickname ('D377'+$role) -WindowWidth $width -WindowHeight 600
        Add-Content -LiteralPath (Join-Path $root 'coop.ini') -Value @(('fusion_source_completed='+$completedFixture),'fusion_source_cycle=1',('fusion_source_frontier='+$SourceLevel)) -Encoding utf8
        Write-SmokeManifest -Path (Join-Path $root 'smoke.ini') -Role $role -Nickname ('D377'+$role) -AppDataDirectory $appDir -ConfigPath (Join-Path $root 'coop.ini') -LogDirectory $logDir -ResultPath (Join-Path $root 'result.json') -SelectedPort $port -SelectedMode fusion_validation -SelectedLevel 1 -SelectedSeed 424242 -SelectedTimeoutMs ($TimeoutSeconds*1000) -RequiredSnapshots 8 -SelectedSkipIntro 0
    }
    foreach($name in $environment.Keys){[Environment]::SetEnvironmentVariable($name,$null,'Process')}
    $env:PVZ_COOP_SMOKE_FUSION_NATIVE='1';$env:PVZ_COOP_SMOKE_FUSION_SOURCE273='1';$env:PVZ_COOP_SMOKE_FUSION_DOOM377='1'
    $env:PVZ_COOP_SMOKE_FUSION_DOOM377_LEVEL=[string]$SourceLevel;$env:PVZ_COOP_SMOKE_HIDE_CONTROL_CHAT='1'
    if($Victory){$env:PVZ_COOP_SMOKE_FUSION_DOOM377_VICTORY='1'}
    if($Perf377){$env:PVZ_COOP_SMOKE_FUSION_PERF377='1'}
    Write-SmokeStatus ('Doom377 owned hidden pair: '+$runDir+' sourceLevel='+$SourceLevel+' victory='+[bool]$Victory)
    $hostProcess=Start-SmokeProcess -Executable $GameExe -WorkingDirectory $gameDir -ManifestPath (Join-Path $hostDir 'smoke.ini') -Role host -RunId $runId -EnableUnicodeChat $false
    Save-PidLedger -Path (Join-Path $runDir 'pids.json') -Executable $GameExe -HostProcess $hostProcess -ClientProcess $null
    Wait-ForLogPattern -LogDirectory $hostLogs -Pattern ('(?im)host listening port='+$port+'\b') -Process $hostProcess -Role host -TimeoutSeconds 120
    $clientProcess=Start-SmokeProcess -Executable $GameExe -WorkingDirectory $gameDir -ManifestPath (Join-Path $clientDir 'smoke.ini') -Role client -RunId $runId -EnableUnicodeChat $false
    Save-PidLedger -Path (Join-Path $runDir 'pids.json') -Executable $GameExe -HostProcess $hostProcess -ClientProcess $clientProcess
    $results=@(Wait-ForResults -HostResultPath (Join-Path $hostDir 'result.json') -ClientResultPath (Join-Path $clientDir 'result.json') -HostProcess $hostProcess -ClientProcess $clientProcess -HostLogDirectory $hostLogs -ClientLogDirectory $clientLogs -TimeoutSeconds $TimeoutSeconds)
    if($results.Count -ne 2 -or @($results | Where-Object {$_.status -ne 'pass' -or $_.protocol -ne $ExpectedProtocol}).Count){throw 'Both Doom peers must pass using the expected protocol.'}
}catch{$failure=$_.Exception.Message}
finally{
    foreach($name in $environment.Keys){[Environment]::SetEnvironmentVariable($name,$environment[$name],'Process')}
    $clientStopped=Stop-OwnedProcess -Process $clientProcess -Role client
    $hostStopped=Stop-OwnedProcess -Process $hostProcess -Role host
    if(!$clientStopped -or !$hostStopped){$failure+=' Owned pair cleanup failed.'}
}
if(!$failure){
    try{
        $hostText=Get-CombinedLogText $hostLogs;$clientText=Get-CombinedLogText $clientLogs
        $craterIds=@();$plantRefs=@()
        foreach($role in @('host','client')){
            $root=if($role -eq 'host'){$hostDir}else{$clientDir}
            $log=if($role -eq 'host'){$hostText}else{$clientText}
            if($log -match 'SMOKE_FAIL|Adventure273 stopped|native Fusion snapshot (encode|preflight) rejected|seq-gap'){throw ('Native source failure on '+$role)}
            $ending=if($Victory){'fullNaturalVictory=Passed trophyClientClick=1 profileEarned=1'}else{'fullNaturalVictory=NotExecuted trophy=NotExecuted'}
            if($log -notmatch ('SMOKE_DOOM377_COMPLETE role='+$role+' level='+$SourceLevel+' craterNextWave=Passed '+$ending)){throw ('Missing honest Doom377 completion on '+$role)}
            $plant=[regex]::Matches($log,('SMOKE_DOOM377_PLANT role='+$role+' id=(\d+) token=(\d+) packet=\d+ kind=11 col=5 row=(4|5) actualSDL=1'))
            $crater=[regex]::Matches($log,('SMOKE_DOOM377_CRATER role='+$role+' id=(\d+) col=5 row=(4|5) ticks=\d+ beforeWave=\d+ world313=1 world342=1 schedulerFailed=0'))
            if($plant.Count -ne 1 -or $crater.Count -ne 1){throw ('Expected exactly one actual Doom and crater on '+$role)}
            $plantRefs+=($plant[0].Groups[1].Value+'_'+$plant[0].Groups[2].Value)
            $craterIds+=$crater[0].Groups[1].Value
            if($log -notmatch ('SMOKE_DOOM377_NEXTWAVE role='+$role+' before=\d+ wave=[1-9]\d* id=[1-9]\d* token=[1-9]\d* kind=\d+ schedulerFailed=0 naturalBirth=1')){throw ('Missing genuine post-crater source wave on '+$role)}
            $suffixes=@('chooser','crater','nextwave')
            if($Victory){
                $suffixes+=@('trophy','trophy_clicked','next_chooser')
                if($log -notmatch ('SMOKE_DOOM377_LAST_ENEMY role='+$role+' waves=\d+ observedWaves=\d+ enemies=\d+ realFinalRetirement=1 schedulerFailed=0')){throw ('Missing natural final retirement on '+$role)}
                if($log -notmatch ('SMOKE_DOOM377_COMMIT role='+$role+' trophy=[1-9]\d* token=[1-9]\d* frontier='+($SourceLevel+1)+'\b')){throw ('Missing earned Doom progression on '+$role)}
            }
            foreach($suffix in $suffixes){
                $frame=Join-Path $root ('fusion_doom377_'+$suffix+'.bmp')
                if(!(Test-Path -LiteralPath $frame -PathType Leaf)){throw ('Missing native frame '+$frame)}
                $frames+=$frame
            }
        }
        if(@($craterIds | Select-Object -Unique).Count -ne 1 -or @($plantRefs | Select-Object -Unique).Count -ne 1){throw 'Host/client Doom or crater canonical identities differ.'}
        if($Victory -and $clientText -notmatch 'SMOKE_DOOM377_TROPHY_INPUT role=client id=[1-9]\d* token=[1-9]\d* actualSDL=1 authenticatedCommand=AdventureRewardCollect'){throw 'Missing actual client trophy SDL input.'}
        $tx=@(Get-SnapshotHashes -Text $hostText -Marker SMOKE_SNAPSHOT_TX)
        $rx=@(Get-SnapshotHashes -Text $clientText -Marker SMOKE_SNAPSHOT_APPLIED)
        $common=@($rx | Where-Object {$tx -contains $_} | Select-Object -Unique)
        if($common.Count -lt 16){throw 'Insufficient common Doom source snapshots.'}
        if((Get-FileHash -LiteralPath $GameExe).Hash -ne $exeSha){throw 'Executable changed during Doom smoke.'}
    }catch{$failure=$_.Exception.Message}
}
Ensure-Directory $runDir
$perfFiles=@()
if($Perf377){
    # Preserve measured windows even when this gameplay fixture fails. Failure
    # remains a failure; a profiling artifact is not gameplay acceptance.
    foreach($role in @('host','client')){
        $logs=if($role -eq 'host'){$hostLogs}else{$clientLogs}
        $lines=@((Get-CombinedLogText $logs) -split "`r?`n" | Where-Object {$_ -match '\bFUSION_PERF377(?:_LOAD| role=)'})
        $path=Join-Path $runDir ('perf377_'+$role+'.log')
        $lines | Set-Content -LiteralPath $path -Encoding utf8
        $perfFiles+=$path
    }
}
[ordered]@{
    status=$(if($failure){'fail'}else{'pass'});error=$failure;fixture='Doom377';sourceLevel=$SourceLevel;sha256=$exeSha
    craterNextWave=$(if($failure){'Failed'}else{'Passed'});fullNaturalVictory=$(if(!$Victory){'Not executed'}elseif($failure){'Failed'}else{'Passed'})
    profileInitial='Isolated fixture';defenseFactoryFixture=[bool]$Victory;economyAcceptance='Not executed';common=$common.Count;frames=$frames
    owned_cleanup=[bool]($clientStopped -and $hostStopped)
    perf377=[bool]$Perf377;perfLogs=$perfFiles;warmRestart='Not executed';syntheticCrowd='Not used'
} | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $runDir 'summary.json') -Encoding utf8
if($failure){Write-SmokeStatus ('FAIL Doom377: '+$failure);exit 1}
Write-SmokeStatus ('PASS Doom377, common='+$common.Count+' frames='+$frames.Count+' fullNaturalVictory='+[bool]$Victory)
exit 0
