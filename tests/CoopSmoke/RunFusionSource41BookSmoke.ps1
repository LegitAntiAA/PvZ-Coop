#requires -Version 5.1
[CmdletBinding()]
param(
    [Parameter(Mandatory=$true)][string]$GameExe,
    [Parameter(Mandatory=$true)][string]$BuildGuardPath,
    [string]$RepoPath='', [string]$ArtifactsRoot='',
    [ValidateSet(800,1066)][int]$WindowWidth=800,
    [ValidateSet('ru','en')][string]$ExpectedLocale='ru',
    [ValidateSet('plants','zombies')][string]$Group='plants',
    [ValidateRange(90,240)][int]$TimeoutSeconds=120,
    [ValidatePattern('^\d+(,\d+){0,7}$')][string]$Ids='1328,1385,1386,1387,1388'
)
$ErrorActionPreference='Stop'
if(!$RepoPath){$RepoPath=(Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '../..')).Path}
$RepoPath=Get-Item -LiteralPath $RepoPath|Select-Object -ExpandProperty FullName
if($Group-eq 'zombies'-and !$PSBoundParameters.ContainsKey('Ids')){$Ids='38,39,41,42'}
$wanted=@($Ids.Split(',')|ForEach-Object{[uint32]$_})
if($Ids.Length-gt 47-or @($wanted|Where-Object{$_-ge 65535}).Count-or @($wanted|Select-Object -Unique).Count-ne $wanted.Count){throw 'IDs require1..8 unique admitted decimal source IDs.'}
$selectedWidth=$WindowWidth;$selectedArtifacts=$ArtifactsRoot
. (Join-Path $RepoPath 'tests/CoopSmoke/RunCoopSmoke.ps1') -FunctionsOnly -Background -GameExe $GameExe -TimeoutSeconds $TimeoutSeconds -HostWindowWidth $selectedWidth -ClientWindowWidth $selectedWidth
$ArtifactsRoot=$selectedArtifacts
$GameExe=Get-NormalizedPath $GameExe;$protocol=[int]([regex]::Match((Get-Content -LiteralPath (Join-Path $RepoPath 'Lawn/Net/NetCommon.cpp') -Raw),'NET_PROTOCOL_VERSION\s*=\s*(\d+)').Groups[1].Value)
$fns=[int]([regex]::Match((Get-Content -LiteralPath (Join-Path $RepoPath 'Lawn/Fusion/FusionNativeWire.h') -Raw),'kNativeFusionSnapshotVersion\s*=\s*(\d+)').Groups[1].Value)
$hash=(Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash;$guard=Get-Content -LiteralPath $BuildGuardPath -Raw|ConvertFrom-Json
if($guard.observedBuildExitCode-ne 0-or $guard.sha256-ne $hash-or $guard.protocol-ne $protocol-or $guard.fns-ne $fns){throw 'Fresh Root build/executable/protocol/FNS guard mismatch.'}
if(!$ArtifactsRoot){$ArtifactsRoot=Join-Path $RepoPath 'work/fusion/v41/native-garlic41-books'}
$runId=[guid]::NewGuid().ToString('N');$run=Join-Path (Get-NormalizedPath $ArtifactsRoot) ('run_'+$WindowWidth+'_'+$runId)
$hostDir=Join-Path $run 'host';$logs=Join-Path $hostDir 'logs';$result=Join-Path $hostDir 'result.json'
$process=$null;$failure='';$frames=@();$saved=@{};$cleaned=$false
foreach($entry in @(Get-ChildItem Env:|Where-Object Name -like 'PVZ_COOP_SMOKE_*')){$saved[$entry.Name]=$entry.Value}
foreach($name in @('PVZ_COOP_SMOKE_FUSION_NATIVE','PVZ_COOP_SMOKE_FUSION_GARLIC41','PVZ_COOP_SMOKE_FUSION_GARLIC41_BOOK_ONLY','PVZ_COOP_SMOKE_GARLIC41_BOOK_IDS','PVZ_COOP_SMOKE_GARLIC41_BOOK_GROUP','PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY')){if(!$saved.ContainsKey($name)){$saved[$name]=$null}}
try{
    if(@(Get-CimInstance Win32_Process -Filter "Name='PlantsVsZombies.exe'").Count){throw 'Another game is active; no process was touched.'}
    foreach($name in $saved.Keys){[Environment]::SetEnvironmentVariable($name,$null,'Process')}
    $env:PVZ_COOP_SMOKE_FUSION_NATIVE='1';$env:PVZ_COOP_SMOKE_FUSION_GARLIC41='1';$env:PVZ_COOP_SMOKE_FUSION_GARLIC41_BOOK_ONLY='1';$env:PVZ_COOP_SMOKE_GARLIC41_BOOK_IDS=$Ids;$env:PVZ_COOP_SMOKE_GARLIC41_BOOK_GROUP=$Group;$env:PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY='1'
    Ensure-Directory $logs;Ensure-Directory (Join-Path $hostDir 'appdata');$port=Get-FreeLoopbackPort
    Write-CoopConfig -Path (Join-Path $hostDir 'coop.ini') -Nickname Garlic41Book -WindowWidth $selectedWidth -WindowHeight 600
    Write-SmokeManifest -Path (Join-Path $hostDir 'smoke.ini') -Role host -Nickname Garlic41Book -AppDataDirectory (Join-Path $hostDir 'appdata') -ConfigPath (Join-Path $hostDir 'coop.ini') -LogDirectory $logs -ResultPath $result -SelectedPort $port -SelectedMode fusion_validation -SelectedLevel 1 -SelectedSeed 424242 -SelectedTimeoutMs ($TimeoutSeconds*1000) -RequiredSnapshots 1 -SelectedSkipIntro 0
    $process=Start-SmokeProcess -Executable $GameExe -WorkingDirectory (Split-Path -Parent $GameExe) -ManifestPath (Join-Path $hostDir 'smoke.ini') -Role host -RunId $runId -EnableUnicodeChat $false
    Save-PidLedger -Path (Join-Path $run 'pids.json') -Executable $GameExe -HostProcess $process -ClientProcess $null
    Wait-ForLogPattern -LogDirectory $logs -Pattern '(?im)host listening port=' -Process $process -Role host -TimeoutSeconds ([Math]::Min(60,$TimeoutSeconds))
    $deadline=[DateTime]::UtcNow.AddSeconds($TimeoutSeconds)
    while(!(Test-Path -LiteralPath $result -PathType Leaf)){
        if([DateTime]::UtcNow-ge $deadline){throw 'Native book result timed out.'}
        $process.Refresh();if($process.HasExited){throw ('Owned process exited without result: '+$process.ExitCode)}
        if(!(Test-OwnedProcessIdentity $process)){throw 'Owned process identity changed.'}
        Assert-NoLiveFailure -HostLogDirectory $logs -ClientLogDirectory $logs;Start-Sleep -Milliseconds 200
    }
    $native=Get-Content -LiteralPath $result -Raw -Encoding utf8|ConvertFrom-Json
    if($native.status-ne 'pass'-or $native.role-ne 'host'-or $native.mode-ne 'fusion_validation'-or $native.protocol-ne $protocol){throw 'Native book result/protocol failed.'}
    Wait-ForLogPattern -LogDirectory $logs -Pattern ('SMOKE_GARLIC41_BOOK_COMPLETE entries='+$wanted.Count+' plants=\d+ zombies=\d+ noBoard=1 freshNativeFrames=1 actualBakedPortraits=1 publicApi=1') -Process $process -Role host -TimeoutSeconds 15
    $text=Get-CombinedLogText -LogDirectory $logs
    if($text-match 'TRACE_EVIDENCE_INCOMPLETE|TRACE_QUEUE_OVERFLOW|SMOKE_FAIL'){throw 'Incomplete/failed book evidence.'}
    $capacity=if($Group-eq 'plants'){40}else{25}
    if([regex]::Matches($text,('SMOKE_SOURCE41_BOOK_GROUP group='+$Group+' capacity='+$capacity+' admittedOnly=1\b')).Count-ne 1){throw 'Actual native selected book group/capacity differs.'}
    Add-Type -AssemblyName System.Drawing
    foreach($kind in $wanted){
        $pattern='SMOKE_GARLIC41_BOOK_ENTRY kind='+$kind+' page=\d+ actualSelection=1 baked=1 portrait=1 visible=(\d+) ready=(\d+) noBoard=1 requestedDraw=(\d+) capturedDraw=(\d+) locale=(ru|en) translated=1 nameFits=1 expectedName="([^"\r\n]+)"'
        $entryMatches=@([regex]::Matches($text,$pattern));if($entryMatches.Count-ne 1){throw ('Missing/duplicate rendered entry '+$kind)};$entry=$entryMatches[0]
        if($entry.Groups[5].Value-ne $ExpectedLocale){throw ('Actual rendered locale differs from expected '+$ExpectedLocale)}
        if([int]$entry.Groups[1].Value-le 0-or $entry.Groups[1].Value-ne $entry.Groups[2].Value-or [int]$entry.Groups[4].Value-lt [int]$entry.Groups[3].Value){throw 'Visible card/fresh frame proof failed.'}
        $path=Join-Path $hostDir ('fusion_garlic41_book_'+$kind+'.bmp');if(!(Test-Path -LiteralPath $path -PathType Leaf)){throw ('Missing actual book BMP '+$kind)}
        $image=[Drawing.Bitmap]::new($path);try{if($image.Width-ne $selectedWidth-or $image.Height-ne 600){throw 'Native viewport differs.'};$colors=[Collections.Generic.HashSet[int]]::new();for($y=20;$y-lt 590;$y+=31){for($x=20;$x-lt $selectedWidth;$x+=37){[void]$colors.Add($image.GetPixel($x,$y).ToArgb())}};if($colors.Count-lt 8){throw 'Actual UI frame is blank.'}}finally{$image.Dispose()}
        $frames+=@{kind=$kind;path=$path;sha256=(Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash;locale=$entry.Groups[5].Value;expectedName=$entry.Groups[6].Value}
    }
    if((Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash-ne $hash){throw 'Executable changed during UI run.'}
    Request-OwnedProcessClose -Process $process -Role host;Wait-ForCleanProcessExit -Process $process -Role host -TimeoutSeconds 15
}catch{$failure=$_.Exception.Message}
finally{foreach($name in $saved.Keys){[Environment]::SetEnvironmentVariable($name,$saved[$name],'Process')};$cleaned=Stop-OwnedProcess -Process $process -Role host;if(!$cleaned){$failure+=' Owned process cleanup failed.'}}
Ensure-Directory $run
Write-Utf8NoBom -Path (Join-Path $run 'summary.json') -Text ((@{status=$(if($failure){'Failed'}else{'Passed'});fixture='Garlic41BookOnly';group=$Group;error=$failure;ids=$wanted;expectedLocale=$ExpectedLocale;protocol=$protocol;executableSha256=$hash;ownedCleanup=[bool]$cleaned;frames=$frames;nameGlyphVisualReview='Pending Root; expected names are from exact active source-bound provider, no OCR/direct private name getter';gameplay='NotExecuted; no Board'}|ConvertTo-Json -Depth 6)+[Environment]::NewLine)
if($failure){throw ($failure+'; '+$run)}
Write-SmokeStatus ('Native book UI evidence Passed; actual name/art visual review pending: '+$run)
