#requires -Version 5.1
[CmdletBinding()]
param(
    [Parameter(Mandatory=$true)][string]$GameExe,
    [ValidateSet(800,1066)][int]$WindowWidth=800,
    [ValidateRange(90,1800)][int]$TimeoutSeconds=900,
    [string]$OutputDirectory='',
    [string]$ArtifactsRoot=''
)
$ErrorActionPreference='Stop'
$presentationWidth=$WindowWidth
$presentationArtifacts=$ArtifactsRoot
$presentationRepo=(Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '../..')).Path
. (Join-Path $presentationRepo 'tests/CoopSmoke/RunCoopSmoke.ps1') -FunctionsOnly -Background `
    -GameExe $GameExe -TimeoutSeconds $TimeoutSeconds -HostWindowWidth $presentationWidth -ClientWindowWidth $presentationWidth
$GameExe=Get-NormalizedPath $GameExe
if(-not(Test-Path -LiteralPath $GameExe -PathType Leaf)){throw 'Missing game executable'}
$ArtifactsRoot=$presentationArtifacts
if([string]::IsNullOrWhiteSpace($ArtifactsRoot)){$ArtifactsRoot=Join-Path $presentationRepo 'work/fusion/stage377/portrait-export'}
$presentationRunId=[Guid]::NewGuid().ToString('N')
$presentationRun=Join-Path (Get-NormalizedPath $ArtifactsRoot) ('run_'+$presentationWidth+'_'+$presentationRunId)
$presentationHost=Join-Path $presentationRun 'host'
$presentationLogs=Join-Path $presentationHost 'logs'
$presentationResult=Join-Path $presentationHost 'result.json'
if([string]::IsNullOrWhiteSpace($OutputDirectory)){$OutputDirectory=Join-Path $presentationRun 'baked'}
$OutputDirectory=Get-NormalizedPath $OutputDirectory
if((Test-Path -LiteralPath $OutputDirectory)-and @(Get-ChildItem -LiteralPath $OutputDirectory -Force).Count){throw 'Native portrait export requires fresh empty output directory'}
$presentationPrimaryPath=Join-Path (Split-Path -Parent $GameExe) 'fusion/almanac/portraits/manifest.json'
$presentationPrimary=Get-Content -LiteralPath $presentationPrimaryPath -Raw -Encoding UTF8 | ConvertFrom-Json
$presentationPlantCount=@($presentationPrimary.groups.plants.PSObject.Properties).Count
$presentationZombieCount=@($presentationPrimary.groups.zombies.PSObject.Properties).Count
$presentationCompletion='SMOKE_PORTRAIT_EXPORT377_COMPLETE plants='+$presentationPlantCount+' zombies='+$presentationZombieCount+' nativeBake=1 allAlphaVisible=1 noBoard=1'
$presentationProcess=$null
$presentationPassed=$false
$presentationError=''
$presentationEnvironment=@{}
foreach($item in Get-ChildItem Env: | Where-Object Name -Like 'PVZ_COOP_SMOKE_*'){$presentationEnvironment[$item.Name]=$item.Value}
if(!$presentationEnvironment.ContainsKey('PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY')){$presentationEnvironment['PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY']=$null}
$presentationFrames=@()
$presentationLatency=@()
$presentationExeHash=(Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash
try{
    foreach($name in $presentationEnvironment.Keys){[Environment]::SetEnvironmentVariable($name,$null,'Process')}
    $env:PVZ_COOP_SMOKE_PRESENTATION377='1'
    $env:PVZ_COOP_SMOKE_PORTRAIT_EXPORT377=$OutputDirectory
    $env:PVZ_COOP_SMOKE_FUSION_NATIVE='1'
    $env:PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY='1'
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
    Wait-ForLogPattern -LogDirectory $presentationLogs -Pattern $presentationCompletion `
        -Process $presentationProcess -Role host -TimeoutSeconds 15
    $presentationText=Get-CombinedLogText $presentationLogs
    if($presentationText -notmatch $presentationCompletion){
        throw 'Presentation377 completion evidence missing'
    }
    & (Join-Path $PSScriptRoot 'TestFusionPortraitPages377.ps1') -FusionRoot (Join-Path (Split-Path -Parent $GameExe) 'fusion') -BakedDirectory $OutputDirectory
    if((Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash -ne $presentationExeHash){throw 'Executable changed during owned run'}
    Request-OwnedProcessClose -Process $presentationProcess -Role host
    Wait-ForCleanProcessExit -Process $presentationProcess -Role host -TimeoutSeconds 15
    $presentationPassed=$true
}catch{
    $presentationError=$_.Exception.Message
    Write-SmokeStatus ('Presentation377 Failed: '+$presentationError)
}finally{
    [Environment]::SetEnvironmentVariable('PVZ_COOP_SMOKE_PRESENTATION377',$null,'Process')
    [Environment]::SetEnvironmentVariable('PVZ_COOP_SMOKE_PORTRAIT_EXPORT377',$null,'Process')
    [Environment]::SetEnvironmentVariable('PVZ_COOP_SMOKE_FUSION_NATIVE',$null,'Process')
    foreach($name in $presentationEnvironment.Keys){[Environment]::SetEnvironmentVariable($name,$presentationEnvironment[$name],'Process')}
    $presentationStopped=Stop-OwnedProcess -Process $presentationProcess -Role host
    if(-not $presentationStopped){$presentationPassed=$false;$presentationError+=' Owned process cleanup failed.'}
    Ensure-Directory $presentationRun
    $presentationSummary=@{status=$(if($presentationPassed){'Passed'}else{'Failed'});task='TASK377-B31-NATIVE-EXPORT';baked_directory=$OutputDirectory;width=$presentationWidth;error=$presentationError;
        executable_sha256=$presentationExeHash;process_cleaned=[bool]$presentationStopped;frames=$presentationFrames;latencies=$presentationLatency;
        visual_review='All visible Almanac pages NotExecuted; native export and source closure only';
        performance_acceptance='Normal runtime first/cold/warm/page timings NotExecuted'}
    Write-Utf8NoBom -Path (Join-Path $presentationRun 'summary.json') -Text (($presentationSummary|ConvertTo-Json -Depth 6)+[Environment]::NewLine)
}
if(-not $presentationPassed){throw ('Presentation377 Failed: '+$presentationError+'; artifacts: '+$presentationRun)}
Write-SmokeStatus ('Native portrait export/source-closure Passed; all-page UI acceptance pending: '+$presentationRun)
