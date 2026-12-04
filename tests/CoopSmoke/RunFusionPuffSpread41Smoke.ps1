#requires -Version 5.1
[CmdletBinding()]
param([string]$GameExe='',[string]$RepoPath='',[string]$ArtifactsRoot='',
 [Parameter(Mandatory=$true)][string]$BuildGuardPath,[ValidateRange(150,600)][int]$TimeoutSeconds=300,[uint32]$Seed=424242)
$ErrorActionPreference='Stop'
if(!$RepoPath){$RepoPath=[IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../..'))}
if(!$GameExe){$GameExe=Join-Path $RepoPath 'build/ReleaseGOTY_Win32/bin/PlantsVsZombies.exe'}
if(!$ArtifactsRoot){$ArtifactsRoot=Join-Path $RepoPath 'work/fusion/v41/native-spread41'}
$savedArtifacts=$ArtifactsRoot;$savedSeed=$Seed
$spreadInputs41=@{RepoPath=$RepoPath;GameExe=$GameExe;ArtifactsRoot=$ArtifactsRoot;BuildGuardPath=$BuildGuardPath;TimeoutSeconds=$TimeoutSeconds;Seed=$Seed}
# Reuse the existing multiplicity-safe snapshot matcher; this path loads functions only.
. (Join-Path $RepoPath 'tests/CoopSmoke/RunFusionOrdinary7Smoke.ps1') -FunctionsOnly -RepoPath $spreadInputs41.RepoPath -GameExe $spreadInputs41.GameExe -ArtifactsRoot $spreadInputs41.ArtifactsRoot -BuildGuardPath $spreadInputs41.BuildGuardPath -TimeoutSeconds ([Math]::Min(300,$spreadInputs41.TimeoutSeconds)) -Seed $spreadInputs41.Seed
$RepoPath=$spreadInputs41.RepoPath;$GameExe=$spreadInputs41.GameExe;$ArtifactsRoot=$spreadInputs41.ArtifactsRoot;$BuildGuardPath=$spreadInputs41.BuildGuardPath;$TimeoutSeconds=$spreadInputs41.TimeoutSeconds;$Seed=$spreadInputs41.Seed
. (Join-Path $RepoPath 'tests/CoopSmoke/RunCoopSmoke.ps1') -FunctionsOnly -Background -GameExe $GameExe -ArtifactsRoot $savedArtifacts -TimeoutSeconds $TimeoutSeconds -Seed $savedSeed -HostWindowWidth 1066 -ClientWindowWidth 800
$Seed=$savedSeed;$ArtifactsRoot=$savedArtifacts;$GameExe=Get-NormalizedPath $GameExe;$gameDir=Split-Path -Parent $GameExe
$protocol=[int]([regex]::Match((Get-Content -LiteralPath (Join-Path $RepoPath 'Lawn/Net/NetCommon.cpp') -Raw),'NET_PROTOCOL_VERSION\s*=\s*(\d+)').Groups[1].Value)
$fns=[int]([regex]::Match((Get-Content -LiteralPath (Join-Path $RepoPath 'Lawn/Fusion/FusionNativeWire.h') -Raw),'kNativeFusionSnapshotVersion\s*=\s*(\d+)').Groups[1].Value)
$exeHash=(Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash;$guard=Get-Content -LiteralPath $BuildGuardPath -Raw|ConvertFrom-Json
if($guard.observedBuildExitCode-ne 0-or $guard.sha256-ne $exeHash-or $guard.protocol-ne $protocol-or $guard.fns-ne $fns){throw 'Fresh build/executable/protocol/FNS guard mismatch.'}
$runId=[guid]::NewGuid().ToString('N');$run=Join-Path (Get-NormalizedPath $ArtifactsRoot) $runId
$hostRoot=Join-Path $run 'host';$clientRoot=Join-Path $run 'client';$hostLogs=Join-Path $hostRoot 'logs';$clientLogs=Join-Path $clientRoot 'logs'
$hostProcess=$null;$clientProcess=$null;$failure='';$frames=@();$post=@();$environment=@{}
foreach($item in Get-ChildItem Env:|Where-Object Name -like 'PVZ_COOP_SMOKE_*'){$environment[$item.Name]=$item.Value}
foreach($key in @('PVZ_COOP_SMOKE_FUSION_PUFF_SPREAD41','PVZ_COOP_SMOKE_FUSION_NATIVE','PVZ_COOP_SMOKE_HIDE_CONTROL_CHAT','PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY')){if(!$environment.ContainsKey($key)){$environment[$key]=$null}}
function Assert-Spread41([bool]$Condition,[string]$Message){if(!$Condition){throw $Message}}
function Read-Spread41Peer([string]$Text,[string]$Role){
 Assert-Spread41 ($Text-notmatch 'SMOKE_FAIL|SMOKE_STOPPED|TRACE_EVIDENCE_INCOMPLETE|TRACE_QUEUE_OVERFLOW|invalid snapshot|snapshot[^\r\n]*reject|seq-gap|Access Violation|Fatal:|unhandled exception') ('Runtime/evidence error on '+$Role)
 $boot=[regex]::Match($Text,('SMOKE_SPREAD41_BOOT role='+$Role+' epoch=([1-9]\d*) sourceMode=0 level=10 cycle=2 replay=1 isolatedUnlock45=1 initialSun=(\d+) progressionEarned=0 HPWrites=0 timerWrites=0 RNGWrites=0'))
 Assert-Spread41 $boot.Success 'Missing real Night10 replay boot/full intro witness.'
 $canonical=@();$wallet=[int]$boot.Groups[2].Value
 foreach($case in @(0,1)){
  $incoming=if($case){9}else{7};$helper=if($case){1397}else{1396};$count=if($case){3}else{1};$results=if($case){7}else{2};$price=if($case){25}else{75}
  $initial=@([regex]::Matches($Text,('SMOKE_SPREAD41_INITIAL role='+$Role+' case='+$case+' index=(\d+) id=([1-9]\d*) token=([1-9]\d*) localUID=([1-9]\d*) col=(\d+) row=(\d+) slot=(\d+) owner=0 packet=0 acquisition=FreeFixture HPWrites=0 timerWrites=0 RNGWrites=0')))
  Assert-Spread41 ($initial.Count-eq $count) 'Missing exact1/3 free real host-owned prerequisites.'
  foreach($m in $initial){$canonical+=('old'+$case+':'+$m.Groups[2].Value+':'+$m.Groups[3].Value)}
  $paid=[regex]::Match($Text,('SMOKE_SPREAD41_PAID role='+$Role+' case='+$case+' incoming='+$incoming+' helper='+$helper+' packet=([1-9]\d*) price='+$price+' sunBefore=(\d+) sunAfter=(\d+) cooldown=750 results='+$results+' oldRetired='+$count+' digest=([0-9a-f]{8}) hostSourceOrder='+[int]($Role-eq 'host')+' nativeSDL=1'))
  Assert-Spread41 ($paid.Success-and [int]$paid.Groups[2].Value-eq $wallet-and [int]$paid.Groups[3].Value-eq $wallet-$price) 'Real paid card/wallet/cooldown/retirement/source order witness differs.'
  $wallet-=$price;$canonical+=('paid'+$case+':'+$paid.Groups[1].Value+':'+$paid.Groups[4].Value)
  if($Role-eq 'client'){Assert-Spread41 ([regex]::IsMatch($Text,('SMOKE_SPREAD41_HELD role=client case='+$case+' packet='+$paid.Groups[1].Value+' authoritativeEcho=1'))) 'No genuine client SDL paid-card held echo.'}
  $final=@([regex]::Matches($Text,('SMOKE_SPREAD41_RESULT role='+$Role+' case='+$case+' id=([1-9]\d*) token=([1-9]\d*) kind=(\d+) col=(\d+) row=(\d+) owner=1 packet='+$paid.Groups[1].Value+'\b')))
  Assert-Spread41 ($final.Count-eq $results) 'Wrong final7/9/children count.'
  foreach($m in @($final|Sort-Object {[int]$_.Groups[1].Value})){$canonical+=('new'+$case+':'+((1..5|ForEach-Object{$m.Groups[$_].Value})-join ':'))}
  $done=[regex]::Match($Text,('SMOKE_SPREAD41_CASE role='+$Role+' case='+$case+' postSnapshots=(\d+) digest='+$paid.Groups[4].Value+'\b'));Assert-Spread41 ($done.Success-and [int]$done.Groups[1].Value-ge 8) 'Fewer than8 actual post-action snapshots or changed result.'
 }
 $terminal=[regex]::Match($Text,('SMOKE_SPREAD41_COMPLETE role='+$Role+' epoch='+$boot.Groups[1].Value+' cases=2 paidIncoming=7,9 freeInitialPuffs=1,3 oldRetired=4 results=2,7 sunBefore='+$boot.Groups[2].Value+' sunAfter='+$wallet+' progressionEarned=0 HPWrites=0 timerWrites=0 RNGWrites=0 nativeWorld=1'))
 Assert-Spread41 $terminal.Success 'Missing honest terminal evidence.'
 return $canonical-join '|'
}
try{
 Assert-Spread41 (@(Get-CimInstance Win32_Process -Filter "Name='PlantsVsZombies.exe'").Count-eq 0) 'Existing game lease active; not touched.'
 foreach($key in $environment.Keys){[Environment]::SetEnvironmentVariable($key,$null,'Process')}
 $env:PVZ_COOP_SMOKE_FUSION_PUFF_SPREAD41='1';$env:PVZ_COOP_SMOKE_FUSION_NATIVE='1';$env:PVZ_COOP_SMOKE_HIDE_CONTROL_CHAT='1';$env:PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY='1'
 $port=Get-FreeLoopbackPort
 foreach($role in @('host','client')){
  $root=if($role-eq 'host'){$hostRoot}else{$clientRoot};$width=if($role-eq 'host'){1066}else{800};$logs=Join-Path $root 'logs';Ensure-Directory $logs;Ensure-Directory (Join-Path $root 'appdata')
  Write-CoopConfig -Path (Join-Path $root 'coop.ini') -Nickname ('Spread41'+$role) -WindowWidth $width -WindowHeight 600
  # Isolated fixture unlocks only: no user config/save is read or written; not earned progress.
  Add-Content -LiteralPath (Join-Path $root 'coop.ini') -Value @('fusion_source_completed=35184372088831','fusion_source_cycle=2','fusion_source_frontier=1') -Encoding utf8
  Write-SmokeManifest -Path (Join-Path $root 'smoke.ini') -Role $role -Nickname ('Spread41'+$role) -AppDataDirectory (Join-Path $root 'appdata') -ConfigPath (Join-Path $root 'coop.ini') -LogDirectory $logs -ResultPath (Join-Path $root 'result.json') -SelectedPort $port -SelectedMode fusion_validation -SelectedLevel 1 -SelectedSeed $Seed -SelectedTimeoutMs ($TimeoutSeconds*1000) -RequiredSnapshots 8 -SelectedSkipIntro 0
 }
 $hostProcess=Start-SmokeProcess -Executable $GameExe -WorkingDirectory $gameDir -ManifestPath (Join-Path $hostRoot 'smoke.ini') -Role host -RunId $runId -EnableUnicodeChat $false
 Save-PidLedger -Path (Join-Path $run 'pids.json') -Executable $GameExe -HostProcess $hostProcess -ClientProcess $null
 Wait-ForLogPattern -LogDirectory $hostLogs -Pattern ('(?im)host listening port='+$port+'\b') -Process $hostProcess -Role host -TimeoutSeconds 120
 $clientProcess=Start-SmokeProcess -Executable $GameExe -WorkingDirectory $gameDir -ManifestPath (Join-Path $clientRoot 'smoke.ini') -Role client -RunId $runId -EnableUnicodeChat $false
 Save-PidLedger -Path (Join-Path $run 'pids.json') -Executable $GameExe -HostProcess $hostProcess -ClientProcess $clientProcess
 $results=@(Wait-ForResults -HostResultPath (Join-Path $hostRoot 'result.json') -ClientResultPath (Join-Path $clientRoot 'result.json') -HostProcess $hostProcess -ClientProcess $clientProcess -HostLogDirectory $hostLogs -ClientLogDirectory $clientLogs -TimeoutSeconds $TimeoutSeconds)
 Assert-Spread41 ($results.Count-eq 2) 'Expected two peer results.'
 foreach($result in $results){$samples=if($result.role-eq 'host'){[int]$result.snapshotsSent}else{[int]$result.snapshotsApplied};Assert-Spread41 ($result.status-eq 'pass'-and $result.protocol-eq $protocol-and $result.mode-eq 'fusion_validation'-and $samples-ge 16) 'Native result/protocol/mode/snapshot failure.'}
 $settle=[Diagnostics.Stopwatch]::StartNew();do{$ht=Get-CombinedLogText -LogDirectory $hostLogs;$ct=Get-CombinedLogText -LogDirectory $clientLogs;if($ht-match 'SMOKE_SPREAD41_COMPLETE role=host'-and $ct-match 'SMOKE_SPREAD41_COMPLETE role=client'){break};Start-Sleep -Milliseconds 50}while($settle.ElapsedMilliseconds-lt 5000)
 Assert-Spread41 ((Read-Spread41Peer $ht host)-eq (Read-Spread41Peer $ct client)) 'Peer canonical old/new IDs/tokens/cells/wallet differ.'
 foreach($case in @(0,1)){
  $h=[regex]::Match($ht,'SMOKE_SPREAD41_PAID role=host case='+$case+'\b');$c=[regex]::Match($ct,'SMOKE_SPREAD41_PAID role=client case='+$case+'\b')
  $hend=[regex]::Match($ht,'SMOKE_SPREAD41_CASE role=host case='+$case+'\b');$cend=[regex]::Match($ct,'SMOKE_SPREAD41_CASE role=client case='+$case+'\b')
  Assert-Spread41 ($hend.Index-gt $h.Index-and $cend.Index-gt $c.Index) 'Invalid post-action evidence interval.'
  $common=@(Get-Ordinary7CommonSnapshots $ht.Substring($h.Index,$hend.Index-$h.Index) $ct.Substring($c.Index,$cend.Index-$c.Index));Assert-Spread41 ($common.Count-ge 8) 'Fewer than8 matched distinct-index post-action snapshots before the case barrier.';$post+=@{case=$case;matched=$common.Count}
 }
 Add-Type -AssemblyName System.Drawing
 foreach($role in @('host','client')){
  $root=if($role-eq 'host'){$hostRoot}else{$clientRoot};$width=if($role-eq 'host'){1066}else{800};$text=if($role-eq 'host'){$ht}else{$ct}
  foreach($tag in @('chooser','before7','after7','before9','after9','complete')){
   $name='fusion_puff280_spread41_'+$tag;$path=Join-Path $root ($name+'.bmp');Assert-Spread41 (Test-Path -LiteralPath $path) ('Missing actual frame: '+$name)
   $draw=[regex]::Match($text,'SMOKE_PUFF280_RENDER role='+$role+' frame='+$name+' requestedDraw=(\d+) capturedDraw=(\d+)');Assert-Spread41 ($draw.Success-and [int]$draw.Groups[2].Value-ge [int]$draw.Groups[1].Value) 'Missing actual fresh-render receipt.'
   $image=[Drawing.Bitmap]::new($path);try{Assert-Spread41 ($image.Width-eq $width-and $image.Height-eq 600) 'Viewport size mismatch.';$colors=New-Object 'System.Collections.Generic.HashSet[int]';for($x=16;$x-lt $width;$x+=37){for($y=16;$y-lt 600;$y+=31){[void]$colors.Add($image.GetPixel($x,$y).ToArgb())}};Assert-Spread41 ($colors.Count-ge 8) 'Blank frame.'}finally{$image.Dispose()}
   $frames+=@{role=$role;name=$name;sha256=(Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash;path=$path}
  }
 }
}catch{$failure=$_.Exception.Message;if($_.ScriptStackTrace){$failure+=' | '+$_.ScriptStackTrace}}
finally{
 foreach($key in $environment.Keys){[Environment]::SetEnvironmentVariable($key,$environment[$key],'Process')}
 $clientStopped=Stop-OwnedProcess -Process $clientProcess -Role client;$hostStopped=Stop-OwnedProcess -Process $hostProcess -Role host
 if(!$clientStopped-or !$hostStopped){$failure+=' Owned process cleanup failed.'}
 Ensure-Directory $run
 [ordered]@{status=$(if($failure){'Failed'}else{'Passed'});error=$failure;fixture='SourcePuffSpread41';run_id=$runId;protocol=$protocol;fns=$fns;executable_sha256=$exeHash;build_guard=$BuildGuardPath;seed=$Seed;frames=$frames;postActionSnapshots=$post;owned_cleanup=[bool]($clientStopped-and $hostStopped);initialAcquisition='4 free real Source6 prerequisites owner0';paidAcquisition='client SDL normal7/9, one debit each';isolatedProfile='cycle2/full45 bits/frontier1; not earned';progressionEarned=$false;nativeSourceStartOrder='Host actual sourcePlantListOrder41 vs pinned authored cells; client canonical ID/token/cell set';HPWrites=$false;timerWrites=$false;RNGWrites=$false;visualReview='Pending Root frame inspection';artifacts=$run}|ConvertTo-Json -Depth 7|Set-Content -LiteralPath (Join-Path $run 'summary.json') -Encoding utf8
}
if($failure){Write-SmokeStatus ('FAIL SourcePuffSpread41: '+$failure+'; '+$run);exit 1}
Write-SmokeStatus ('PASS SourcePuffSpread41; '+$run);exit 0
