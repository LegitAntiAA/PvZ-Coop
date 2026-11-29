#requires -Version 5.1
[CmdletBinding()]
param([string]$GameExe='', [string]$RepoPath='', [string]$ArtifactsRoot='', [string]$BuildGuardPath='', [ValidateRange(120,300)][int]$TimeoutSeconds=295, [uint32]$Seed=424242, [switch]$FunctionsOnly)
$ErrorActionPreference='Stop'
function Assert-Garlic41([bool]$Condition,[string]$Message){if(!$Condition){throw $Message}}
function Get-Garlic41Number([string]$Value){return [double]::Parse($Value,[Globalization.CultureInfo]::InvariantCulture)}
function Get-Garlic41Peer([string]$Text,[string]$Role){
 Assert-Garlic41 ($Text -notmatch 'TRACE_EVIDENCE_INCOMPLETE|TRACE_QUEUE_OVERFLOW|SMOKE_FAIL|snapshot[^\r\n]*reject') ($Role+' trace contains failure/rejection/incomplete evidence.')
 $refs=@();$acquired=@();$base=@(0,1030,1090,1032,14);$kinds=@(1385,1386,1387,1388,1328);$sun=500
 $rows=@([regex]::Matches($Text,('SMOKE_GARLIC41_ACQUIRE role='+$Role+' index=(\d+) epoch=([1-9]\d*) base=(\d+) incoming=29 result=(\d+) id=([1-9]\d*) token=([1-9]\d*) owner=1 packet=([1-9]\d*) cost=(\d+) sunBefore=(\d+) sunAfter=(\d+) cooldown=(\d+)\b')))
 Assert-Garlic41 ($rows.Count -eq 5) ($Role+' needs five real paid acquisitions.')
 for($i=0;$i-lt 5;++$i){$m=$rows[$i];Assert-Garlic41 ([int]$m.Groups[1].Value-eq $i-and [int]$m.Groups[3].Value-eq $base[$i]-and [int]$m.Groups[4].Value-eq $kinds[$i]) 'Wrong recipe order/direction.'
  Assert-Garlic41 ([int]$m.Groups[8].Value-eq 50-and [int]$m.Groups[9].Value-eq $sun-and [int]$m.Groups[10].Value-eq $sun-50-and [int]$m.Groups[11].Value-eq 750) 'Paid Garlic29 price/balance/CD differs from source.';$sun-=50
  $id=$m.Groups[5].Value;$token=$m.Groups[6].Value;$acquired+=@{id=$id;token=$token;kind=$kinds[$i]};$refs+=('paid:'+((1..11|ForEach-Object{$m.Groups[$_].Value})-join ':'))
  Assert-Garlic41 ([regex]::Matches($Text,('SMOKE_GARLIC41_PREREQ role='+$Role+' index='+$i+' kind='+$base[$i]+' id=([1-9]\d*) token=([1-9]\d*) freeFactory=1\b')).Count-eq 1) 'Missing genuine prerequisite reference.'
  Assert-Garlic41 ([regex]::Matches($Text,('SMOKE_GARLIC41_DRAW role='+$Role+' index='+$i+' kind='+$kinds[$i]+' id='+$id+' token='+$token+' stage=0 alpha=([1-9]\d*)\b')).Count-ge 1) 'Missing actual nonblank source plant draw.'
 }
 $targets=@([regex]::Matches($Text,('SMOKE_GARLIC41_TARGET role='+$Role+' index=(\d+) kind=4 id=([1-9]\d*) token=([1-9]\d*) row=(\d+) health=270 armor=1100 ghost='+[int]($Role-eq 'client')+'\b')))
 Assert-Garlic41 ($targets.Count-eq 4) 'Missing four genuine canonical Bucket4 target/ghost bindings.'
 for($i=0;$i-lt 4;++$i){$m=$targets[$i];Assert-Garlic41 ([int]$m.Groups[1].Value-eq $i-and [int]$m.Groups[4].Value-eq $i) 'Target row/order differs.';$refs+=('target:'+((1..4|ForEach-Object{$m.Groups[$_].Value})-join ':'))}
 $shots=@([regex]::Matches($Text,('SMOKE_GARLIC41_PROJECTILE role='+$Role+' id=([1-9]\d*) kind=177 phase=([0-4]) motion=(\d+) row=(\d+) sourceX=([-+\d.eE]+) ghost='+[int]($Role-eq 'client')+' velocityWitness=')))
 $phases=@{};$unique=@{};foreach($m in $shots){$id=$m.Groups[1].Value;$phase=[int]$m.Groups[2].Value;$key=$id+':'+$phase;Assert-Garlic41 (!$unique.ContainsKey($key)) 'Duplicate projectile phase evidence.';$unique[$key]=$true
  $motion=@(0,6,0,2,2)[$phase];Assert-Garlic41 ([int]$m.Groups[3].Value-eq $motion) 'Wrong representative native phase/motion.'
  if(!$phases.ContainsKey($phase)){$phases[$phase]=@()};$phases[$phase]+=$id
 }
 foreach($phase in 0..4){Assert-Garlic41 ($phases.ContainsKey($phase)-and $phases[$phase].Count-gt 0) ('Actual phase missing '+$phase)}
 $travel=@{};foreach($m in [regex]::Matches($Text,('SMOKE_GARLIC41_TRAVEL role='+$Role+' id=([1-9]\d*) phase=([0-4]) dx=([-+\d.eE]+) dy=([-+\d.eE]+) canonicalPositions=1\b'))){$phase=[int]$m.Groups[2].Value;$dx=Get-Garlic41Number $m.Groups[3].Value;$dy=Get-Garlic41Number $m.Groups[4].Value
  Assert-Garlic41 ($(if($phase-eq 1){$dx-lt -4}else{$dx-gt 4})-and $(if($phase-eq 3){$dy-lt -1}elseif($phase-eq 4){$dy-gt 1}else{[math]::Abs($dy)-le .25})) 'Actual phase travel/direction missing.'
  if(!$travel.ContainsKey($phase)){$travel[$phase]=@()};Assert-Garlic41 ($travel[$phase]-notcontains $m.Groups[1].Value) 'Duplicate travel witness.';$travel[$phase]+=$m.Groups[1].Value}
 foreach($phase in 0..4){Assert-Garlic41 ($travel.ContainsKey($phase)-and $travel[$phase].Count-gt 0) 'Phase birth without actual travel cannot pass.'}
 # Sparse client snapshots may first observe the return after it has moved forward.
 # The host proves the strict boundary; the pair check joins every client return ID.
 $returned=@();foreach($id in $phases[1]){if($phases[2]-contains $id){$one=$shots|Where-Object{$_.Groups[1].Value-eq $id-and $_.Groups[2].Value-eq '1'}|Select-Object -First 1;$two=$shots|Where-Object{$_.Groups[1].Value-eq $id-and $_.Groups[2].Value-eq '2'}|Select-Object -First 1;Assert-Garlic41 ($one.Index-lt $two.Index) 'Split return must retain the same real projectile in phase order.';if($Role-eq 'host'){Assert-Garlic41 ((Get-Garlic41Number $two.Groups[5].Value)-lt -10) 'Authoritative split return must cross strict minX.'};$returned+=$id}}
 Assert-Garlic41 ($returned.Count-gt 0) 'No actual same-id1→2 return.'
 foreach($label in @('BITE','ROW','EASE')){Assert-Garlic41 ([regex]::Matches($Text,('SMOKE_GARLIC41_'+$label+' role='+$Role+' ')).Count-eq 1) ('Missing naturalGarlic '+$label)}
 $bite=[regex]::Match($Text,('SMOKE_GARLIC41_BITE role='+$Role+' plant='+$acquired[0].id+' plantToken='+$acquired[0].token+' biter='+$targets[0].Groups[2].Value+' token='+$targets[0].Groups[3].Value+' hpBefore=300 hpAfter=285 wait=(\d+) policy=1\b'))
 Assert-Garlic41 ($bite.Success-and [int]$bite.Groups[1].Value-gt 0-and [int]$bite.Groups[1].Value-le 100) 'Natural bite15/wait/policy proof differs.'
 Assert-Garlic41 ([regex]::IsMatch($Text,('SMOKE_GARLIC41_ROW role='+$Role+' id='+$targets[0].Groups[2].Value+' token='+$targets[0].Groups[3].Value+' from=0 target=1 row=1 wait=0\b'))) 'Source logical row failed after waiting.'
 $pause=[regex]::Match($Text,('SMOKE_GARLIC41_PAUSE role='+$Role+' hash=([1-9]\d*) localClockFrozen=1 canonicalFieldsFrozen=1\b'));Assert-Garlic41 $pause.Success 'Missing settledpause proof.';$refs+=('pause:'+$pause.Groups[1].Value)
 $taps=@([regex]::Matches($Text,('SMOKE_GARLIC41_TAP role='+$Role+' index=([01]) from=(138[67]) to=(138[78]) oldId=([1-9]\d*) oldToken=([1-9]\d*) id=([1-9]\d*) token=([1-9]\d*) owner=1 packet=([1-9]\d*) first=(138[67]) second=0 sunBefore=250 sunAfter=250 coinsBefore=(\d+) coinsAfter=(\d+) cost=0 packetCDReset=0 naturalCooldown=1\b')))
 Assert-Garlic41 ($taps.Count-eq 2) 'Two natural zero-cost tap upgrades required.'
 for($i=0;$i-lt 2;++$i){$m=$taps[$i];Assert-Garlic41 ([int]$m.Groups[1].Value-eq $i-and [int]$m.Groups[2].Value-eq 1386+$i-and [int]$m.Groups[3].Value-eq 1387+$i-and $m.Groups[2].Value-eq $m.Groups[9].Value) 'Tap recipe lineage differs.'
  Assert-Garlic41 ([regex]::IsMatch($Text,('SMOKE_GARLIC41_TAP_READY role='+$Role+' index='+$i+' kind='+(1386+$i)+' id='+$m.Groups[4].Value+' token='+$m.Groups[5].Value+' counter=0 naturalCooldown=1\b'))) 'Tap lacks natural zero-counter identity witness.'
  Assert-Garlic41 ($m.Groups[10].Value-eq $m.Groups[11].Value) 'Tap changed coin balance.'
  if($Role-eq 'client'){Assert-Garlic41 ([regex]::IsMatch($Text,('SMOKE_GARLIC41_COOLDOWN role=client kind='+$m.Groups[3].Value+' id='+$m.Groups[6].Value+' token='+$m.Groups[7].Value+' countdown=([1-9]\d*) canonicalMirror=1 localClockWrites=0\b'))) 'Tap child lacks positive canonical native cooldown mirror.'}
  $refs+=('tap:'+((1..11|ForEach-Object{$m.Groups[$_].Value})-join ':'))}
 $retired=@([regex]::Matches($Text,('SMOKE_GARLIC41_CLOUD_RETIRED role='+$Role+' id=([1-9]\d*) token=([1-9]\d*) maxLife=([-+\d.eE]+) maxAge=(\d+) naturalTTL=1\b')))
 Assert-Garlic41 ($retired.Count-gt 0) 'No naturally retired6s cloud.'
 $cloudRefs=@();$leaseDeaths=@();foreach($m in $retired){Assert-Garlic41 ((Get-Garlic41Number $m.Groups[3].Value)-ge 5.8-and [int]$m.Groups[4].Value-ge 580) 'Cloud lifecycle proof too short.';$id=$m.Groups[1].Value;$token=$m.Groups[2].Value
  Assert-Garlic41 ([regex]::IsMatch($Text,('SMOKE_GARLIC41_CLOUD role='+$Role+' id='+$id+' token='+$token+' row=\d+ ghost='+[int]($Role-eq 'client')+' realAUX=1\b'))) 'Retired cloud lacks actual typed AUX birth.'
  $born=@([regex]::Matches($Text,('Fusion Miasma41 presentation birth role='+$Role+' id='+$id+' localUID=[1-9]\d* token='+$token+' resource=7200 system=([1-9]\d*) ownerAge=\d+ phaseSeek=unsupported')))
  Assert-Garlic41 ($born.Count-eq 1) 'Cloud needs one real persistent7200system, not per-loop respawning.'
  $dead=[regex]::Match($Text,('SMOKE_GARLIC41_PS7200_RETIRED role='+$Role+' system='+$born[0].Groups[1].Value+' dead=1\b'));Assert-Garlic41 ($dead.Success-and $dead.Index-gt $born[0].Index) 'Actual ownerPS retirement missing.';$leaseDeaths+=$dead.Index;$cloudRefs+=($id+':'+$token)
 }
 $poison=@([regex]::Matches($Text,('SMOKE_GARLIC41_POISON role='+$Role+' id=([1-9]\d*) token=([1-9]\d*) level=(\d+) remaining=([-+\d.eE]+) pulse=([-+\d.eE]+) ticks=(\d+) ghost='+[int]($Role-eq 'client')+'\b')))
 Assert-Garlic41 ($poison.Count-gt 0) 'No real canonicalPoison41 snapshot.'
 foreach($m in $poison){Assert-Garlic41 ((Get-Garlic41Number $m.Groups[4].Value)-gt 0-and [int]$m.Groups[6].Value-gt 0) 'Inactive poison cannot satisfy proof.'}
 $complete=[regex]::Match($Text,('SMOKE_GARLIC41_COMPLETE role='+$Role+' recipes=5 paidIncoming=5 freePrerequisites=5 phases=31 splitReturn=1 poison=1 naturalCloudTTL=1 bite15=1 rowEase=1 taps=2 tapCost=0 ghostHolds=(\d+) HPWrites=0 timerWrites=0 speedWrites=0 RNGWrites=0 HitLand=NotExecuted campaign=NotExecuted\b'))
 Assert-Garlic41 $complete.Success 'Missing complete bounded fixture/scope marker.';if($Role-eq 'client'){Assert-Garlic41 ([int]$complete.Groups[1].Value-ge 10) 'Client no-own-clock witness missing.'}
 foreach($m in $retired){Assert-Garlic41 ($m.Index-lt $complete.Index) 'Process cleanup cannot satisfy native cloud retirement.'}
 foreach($offset in $leaseDeaths){Assert-Garlic41 ($offset-lt $complete.Index) 'Process cleanup cannot satisfy ownedPS retirement.'}
 $fx=@([regex]::Matches($Text,('SMOKE_GARLIC41_PS57 role='+$Role+' system=([1-9]\d*) x=([-+\d.eE]+) y=([-+\d.eE]+) order=(-?\d+) realAllocation=1\b')))
 Assert-Garlic41 ($fx.Count-ge 6) 'Fewer than six actual57allocations.'
 return @{refs=$refs;acquired=$acquired;phases=$phases;travel=$travel;returned=$returned;clouds=$cloudRefs;poison=$poison;fx=@($fx|Where-Object{$_.Index-lt $complete.Index});complete=$complete.Index;retired=$retired}
}
function Assert-Garlic41Pair([string]$HostText,[string]$ClientText){
 $h=Get-Garlic41Peer $HostText host;$c=Get-Garlic41Peer $ClientText client
 Assert-Garlic41 (($h.refs-join ',')-eq ($c.refs-join ',')) 'Canonical paid/target/tap/pause identities differ.'
 foreach($phase in 0..4){Assert-Garlic41 (@($h.phases[$phase]|Where-Object{$c.phases[$phase]-contains $_}).Count-gt 0) 'No common actual projectile per phase.'}
 foreach($phase in 0..4){Assert-Garlic41 (@($h.travel[$phase]|Where-Object{$c.travel[$phase]-contains $_}).Count-gt 0) 'No common actual projectile travel per phase.'}
 Assert-Garlic41 (@($h.returned|Where-Object{$c.returned-contains $_}).Count-gt 0) 'No common same-id split1→2 witness.'
 foreach($id in $c.returned){Assert-Garlic41 ($h.returned-contains $id) 'Client split return lacks its same-ID authoritative boundary witness.'}
 Assert-Garlic41 (@($h.clouds|Where-Object{$c.clouds-contains $_}).Count-gt 0) 'No common canonical cloud natural retirement.'
 $hits=@([regex]::Matches($HostText,'SMOKE_GARLIC41_HIT role=host projectile=([1-9]\d*) generation=([1-9]\d*) phase=([0-4]) target=([1-9]\d*) token=([1-9]\d*) hits=(\d+) level=(\d+) remaining=([-+\d.eE]+) health=([-+\d.eE]+) x=([-+\d.eE]+) y=([-+\d.eE]+) order=(-?\d+) actualCallback=1\b'))
 Assert-Garlic41 (@($hits|Where-Object{$_.Index-ge $h.complete}).Count-eq 0) 'Impact observer emitted after fixture completion.';Assert-Garlic41 ($hits.Count-ge 6) 'Missing six actual accepted host contacts.';$ids=@{};$target=@{};$six=$false
 $hostFX=@{};$clientFX=@{};foreach($m in $h.fx){$key=$m.Groups[2].Value+':'+$m.Groups[3].Value+':'+$m.Groups[4].Value;if(!$hostFX.ContainsKey($key)){$hostFX[$key]=0};$hostFX[$key]++};foreach($m in $c.fx){$key=$m.Groups[2].Value+':'+$m.Groups[3].Value+':'+$m.Groups[4].Value;if(!$clientFX.ContainsKey($key)){$clientFX[$key]=0};$clientFX[$key]++}
 foreach($m in $hits){$uid=$m.Groups[2].Value;Assert-Garlic41 (!$ids.ContainsKey($uid)) 'One projectile caused repeated accepted impact callbacks.';$ids[$uid]=$true
  $key=$m.Groups[4].Value+':'+$m.Groups[5].Value;if(!$target.ContainsKey($key)){$target[$key]=0};$target[$key]++;Assert-Garlic41 ([int]$m.Groups[6].Value-eq $target[$key]) 'Contact count skips/repeats.'
  if($target[$key]-ge 6-and (Get-Garlic41Number $m.Groups[8].Value)-gt 0){$six=$true;Assert-Garlic41 (@($c.poison|Where-Object{($_.Groups[1].Value+':'+$_.Groups[2].Value)-eq $key}).Count-gt 0) 'Six-hit target poison never applied on client.'}
  $fx=$m.Groups[10].Value+':'+$m.Groups[11].Value+':'+$m.Groups[12].Value;Assert-Garlic41 ($hostFX.ContainsKey($fx)-and $hostFX[$fx]-gt 0-and $clientFX.ContainsKey($fx)-and $clientFX[$fx]-gt 0) 'Accepted impact lacks matching actual57allocation on both peers.';$hostFX[$fx]--;$clientFX[$fx]--
 }
 Assert-Garlic41 $six 'No actual six-hit target with active poison.'
 foreach($i in 0..4){$actor=$h.acquired[$i];$pattern=if($actor.kind-eq 1328){'Fusion native Batch projectile plant='+$actor.id+' kind=1328 id=([1-9]\d*) payload=177 row=\d+ phase=([034])'}else{'Fusion native CherryShooter projectile plant='+$actor.id+' id=([1-9]\d*) kind=177 damage=30 sun=0 [^\r\n]*special=([01])'};Assert-Garlic41 ([regex]::IsMatch($HostText,$pattern)) 'A paid source actor never emitted actual177.'}
 return @{host=$h;client=$c;contacts=$hits.Count}
}
if($FunctionsOnly){return}
if(!$RepoPath){$RepoPath=(Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '../..')).Path};$RepoPath=[IO.Path]::GetFullPath($RepoPath)
if(!$GameExe){$GameExe=Join-Path $RepoPath 'build/ReleaseGOTY_Win32/bin/PlantsVsZombies.exe'}
if(!$ArtifactsRoot){$ArtifactsRoot=Join-Path $RepoPath 'work/fusion/v41/native-garlic41'}
Assert-Garlic41 (![string]::IsNullOrWhiteSpace($BuildGuardPath)) 'Fresh Root build guard required.'
$savedSeed=$Seed;$savedArtifacts=$ArtifactsRoot
$protocol=[int]([regex]::Match((Get-Content -LiteralPath (Join-Path $RepoPath 'Lawn/Net/NetCommon.cpp') -Raw),'NET_PROTOCOL_VERSION\s*=\s*(\d+)').Groups[1].Value)
$fns=[int]([regex]::Match((Get-Content -LiteralPath (Join-Path $RepoPath 'Lawn/Fusion/FusionNativeWire.h') -Raw),'kNativeFusionSnapshotVersion\s*=\s*(\d+)').Groups[1].Value)
. (Join-Path $RepoPath 'tests/CoopSmoke/RunCoopSmoke.ps1') -FunctionsOnly -Background -GameExe $GameExe -ArtifactsRoot $ArtifactsRoot -TimeoutSeconds $TimeoutSeconds -Seed $Seed -HostWindowWidth 1066 -ClientWindowWidth 800
$Seed=$savedSeed;$ArtifactsRoot=$savedArtifacts;$GameExe=Get-NormalizedPath $GameExe;$gameDir=Split-Path -Parent $GameExe
$exeHash=(Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash;$guard=Get-Content -LiteralPath $BuildGuardPath -Raw|ConvertFrom-Json
Assert-Garlic41 ($guard.observedBuildExitCode-eq 0-and $guard.sha256-eq $exeHash-and $guard.protocol-eq $protocol-and $guard.fns-eq $fns) 'Build/executable/protocol/FNS guard mismatch.'
$runId=[guid]::NewGuid().ToString('N');$runDir=Join-Path (Get-NormalizedPath $ArtifactsRoot) ('run_'+$runId)
$hostDir=Join-Path $runDir 'host';$clientDir=Join-Path $runDir 'client';$hostLogs=Join-Path $hostDir 'logs';$clientLogs=Join-Path $clientDir 'logs'
$hostProcess=$null;$clientProcess=$null;$failure='';$frames=@();$common=@();$environment=@{}
foreach($entry in @(Get-ChildItem Env:|Where-Object Name -like 'PVZ_COOP_SMOKE_*')){$environment[$entry.Name]=$entry.Value}
foreach($name in @('PVZ_COOP_SMOKE_FUSION_NATIVE','PVZ_COOP_SMOKE_FUSION_GARLIC41','PVZ_COOP_SMOKE_HIDE_CONTROL_CHAT','PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY')){if(!$environment.ContainsKey($name)){$environment[$name]=$null}}
try{
 if(@(Get-CimInstance Win32_Process -Filter "Name='PlantsVsZombies.exe'").Count){throw 'Existing game running; refusing to touch it.'}
 $port=Get-FreeLoopbackPort;foreach($name in $environment.Keys){[Environment]::SetEnvironmentVariable($name,$null,'Process')}
 $env:PVZ_COOP_SMOKE_FUSION_NATIVE='1';$env:PVZ_COOP_SMOKE_FUSION_GARLIC41='1';$env:PVZ_COOP_SMOKE_HIDE_CONTROL_CHAT='1';$env:PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY='1'
 foreach($role in @('host','client')){
  $root=if($role-eq 'host'){$hostDir}else{$clientDir};$width=if($role-eq 'host'){1066}else{800};$logs=Join-Path $root 'logs';$appData=Join-Path $root 'appdata';Ensure-Directory $logs;Ensure-Directory $appData
  Write-CoopConfig -Path (Join-Path $root 'coop.ini') -Nickname ('GARLIC41'+$role) -WindowWidth $width -WindowHeight 600
  Write-SmokeManifest -Path (Join-Path $root 'smoke.ini') -Role $role -Nickname ('GARLIC41'+$role) -AppDataDirectory $appData -ConfigPath (Join-Path $root 'coop.ini') -LogDirectory $logs -ResultPath (Join-Path $root 'result.json') -SelectedPort $port -SelectedMode fusion_validation -SelectedLevel 1 -SelectedSeed $Seed -SelectedTimeoutMs ($TimeoutSeconds*1000) -RequiredSnapshots 8 -SelectedSkipIntro 0
 }
 Write-SmokeStatus ('Garlic41 owned pair protocol='+$protocol+' FNS='+$fns+' artifacts='+$runDir)
 $hostProcess=Start-SmokeProcess -Executable $GameExe -WorkingDirectory $gameDir -ManifestPath (Join-Path $hostDir 'smoke.ini') -Role host -RunId $runId -EnableUnicodeChat $false
 Save-PidLedger -Path (Join-Path $runDir 'pids.json') -Executable $GameExe -HostProcess $hostProcess -ClientProcess $null
 Wait-ForLogPattern -LogDirectory $hostLogs -Pattern ('(?im)host listening port='+$port+'\b') -Process $hostProcess -Role host -TimeoutSeconds 90
 $clientProcess=Start-SmokeProcess -Executable $GameExe -WorkingDirectory $gameDir -ManifestPath (Join-Path $clientDir 'smoke.ini') -Role client -RunId $runId -EnableUnicodeChat $false
 Save-PidLedger -Path (Join-Path $runDir 'pids.json') -Executable $GameExe -HostProcess $hostProcess -ClientProcess $clientProcess
 $results=@(Wait-ForResults -HostResultPath (Join-Path $hostDir 'result.json') -ClientResultPath (Join-Path $clientDir 'result.json') -HostProcess $hostProcess -ClientProcess $clientProcess -HostLogDirectory $hostLogs -ClientLogDirectory $clientLogs -TimeoutSeconds $TimeoutSeconds)
 Assert-Garlic41 ($results.Count-eq 2) 'Expected two actual peer results.'
 foreach($result in $results){$samples=if($result.role-eq 'host'){[int]$result.snapshotsSent}else{[int]$result.snapshotsApplied};Assert-Garlic41 ($result.status-eq 'pass'-and $result.protocol-eq $protocol-and $result.mode-eq 'fusion_validation'-and $samples-ge 8) 'Actual native result/protocol/mode/snapshots failed.'}
}catch{$failure=$_.Exception.Message}
finally{
 foreach($name in $environment.Keys){[Environment]::SetEnvironmentVariable($name,$environment[$name],'Process')}
 $clientStopped=Stop-OwnedProcess -Process $clientProcess -Role client;$hostStopped=Stop-OwnedProcess -Process $hostProcess -Role host
 if(!$clientStopped-or !$hostStopped){$failure+=' Owned process cleanup failed.'}
}
if(!$failure){try{
 Add-Type -AssemblyName System.Drawing
 $hostText=Get-CombinedLogText -LogDirectory $hostLogs;$clientText=Get-CombinedLogText -LogDirectory $clientLogs;$evidence=Assert-Garlic41Pair $hostText $clientText
 foreach($role in @('host','client')){
  $root=if($role-eq 'host'){$hostDir}else{$clientDir};$width=if($role-eq 'host'){1066}else{800};$text=if($role-eq 'host'){$hostText}else{$clientText};$lastDraw=0
  foreach($tag in @('acquired','birth','combat','pause','tap_1','tap_2','complete')){
   $marks=@([regex]::Matches($text,('SMOKE_GARLIC41_FRAME role='+$role+' tag='+$tag+' draw=([1-9]\d*)\b')));Assert-Garlic41 ($marks.Count-eq 1-and [int]$marks[0].Groups[1].Value-gt $lastDraw) 'Missing/duplicate/nonfresh native frame marker.';$lastDraw=[int]$marks[0].Groups[1].Value
   $path=Join-Path $root ('fusion_garlic41_'+$tag+'.bmp');Assert-Garlic41 (Test-Path -LiteralPath $path -PathType Leaf) ('Missing actual frame '+$tag)
   $image=[Drawing.Bitmap]::new($path);try{Assert-Garlic41 ($image.Width-eq $width-and $image.Height-eq 600) 'Wrong viewport.';$colors=[Collections.Generic.HashSet[int]]::new();for($y=16;$y-lt 600;$y+=31){for($x=16;$x-lt $width;$x+=37){[void]$colors.Add($image.GetPixel($x,$y).ToArgb())}};Assert-Garlic41 ($colors.Count-ge 8) 'Blank actual frame.'}finally{$image.Dispose()}
   $frames+=@{role=$role;tag=$tag;path=$path;sha256=(Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash}
  }
 }
 $tx=@(Get-SnapshotHashes -Text $hostText.Substring($evidence.host.retired[0].Index) -Marker SMOKE_SNAPSHOT_TX);$rx=@(Get-SnapshotHashes -Text $clientText.Substring($evidence.client.retired[0].Index) -Marker SMOKE_SNAPSHOT_APPLIED);$common=@($rx|Where-Object{$tx-contains $_}|Select-Object -Unique)
 Assert-Garlic41 ($common.Count-ge 5) 'Fewer than five actual common snapshots after natural cloud retirement.'
 Assert-Garlic41 ((Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash-eq $exeHash) 'Executable changed during run.'
}catch{$failure=$_.Exception.Message}}
Ensure-Directory $runDir
[ordered]@{status=$(if($failure){'Failed'}else{'Passed'});error=$failure;fixture='Garlic41';protocol=$protocol;fns=$fns;seed=$Seed;executable_sha256=$exeHash;commonSnapshots=$common.Count;frames=$frames;owned_cleanup=[bool]($clientStopped-and $hostStopped);paidRecipes='5selected directions of22 source directions';freePrerequisites=5;factoryTargets='4genuineBucket4 +4source1027barriers';tap='2realclientSDLTaps,cost0,natural15s';HitLand='NotExecuted,noauthenticDayway0/7/2caller';campaign='NotExecuted';visualReview='PendingRootinspection,actualframechecksnotartisticapproval'}|ConvertTo-Json -Depth 7|Set-Content -LiteralPath (Join-Path $runDir 'summary.json') -Encoding utf8
if($failure){Write-SmokeStatus ('FAIL Garlic41: '+$failure+'; '+$runDir);exit 1}
Write-SmokeStatus ('PASS Garlic41 commonSnapshots='+$common.Count+' frames='+$frames.Count+'; '+$runDir);exit 0
