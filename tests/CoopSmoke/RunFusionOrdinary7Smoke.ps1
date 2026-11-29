#requires -Version 5.1
[CmdletBinding()]
param([string]$GameExe='', [string]$RepoPath='', [string]$ArtifactsRoot='', [string]$BuildGuardPath='', [ValidateRange(0,3)][int]$Group=0, [ValidateSet('Ordinary7','ThrowerReuse','Fume5')][string]$Suite='Ordinary7', [ValidateRange(120,300)][int]$TimeoutSeconds=270, [uint32]$Seed=424242, [switch]$FunctionsOnly)
$ErrorActionPreference='Stop'
if($Suite-eq 'ThrowerReuse'-and $Group-gt 3){throw 'ThrowerReuse supports exactly groups0..3.'}
if($Suite-eq 'Fume5'-and $Group-gt 1){throw 'Fume5 supports exactly groups0/1.'}
$completeMarker=if($Suite-eq 'Fume5'){'SMOKE_FUME5_COMPLETE'}elseif($Suite-eq 'ThrowerReuse'){'SMOKE_THROWER_REUSE_COMPLETE'}else{'SMOKE_ORDINARY7_COMPLETE'}
function Assert-Ordinary7([bool]$Condition,[string]$Message){if(!$Condition){throw $Message}}
function Get-Ordinary7Number([string]$Value){return [double]::Parse($Value,[Globalization.CultureInfo]::InvariantCulture)}
function Get-Ordinary7Peer([string]$Text,[string]$Role,[int]$Group){
 Assert-Ordinary7 ($Text-notmatch 'TRACE_EVIDENCE_INCOMPLETE|TRACE_QUEUE_OVERFLOW|SMOKE_FAIL|snapshot[^\r\n]*reject') 'Rejected/incomplete native evidence.'
 $spec=@(@(25,28,1209,1211,100,1),@(6,32,1280,0,300,3),@(25,32,1314,1315,300,1),@(25,26,1489,1490,100,1))[$Group];$refs=@()
 $acq=@([regex]::Matches($Text,('SMOKE_ORDINARY7_ACQUIRE role='+$Role+' group='+$Group+' index=(\d+) base=(\d+) incoming=(\d+) result=(\d+) id=([1-9]\d*) token=([1-9]\d*) owner=1 packet=([1-9]\d*) cost=(\d+) sunBefore=500 sunAfter=(\d+) cooldown=750 bodyOnly=([01]) awake=1\b')))
 Assert-Ordinary7 ($acq.Count-eq $spec[5]) 'Missing paid recipe children (one charge must support every real Puff recipient).'
 $seen=@{};for($i=0;$i-lt $acq.Count;++$i){$m=$acq[$i];Assert-Ordinary7 ([int]$m.Groups[1].Value-eq $i-and [int]$m.Groups[2].Value-eq $spec[0]-and [int]$m.Groups[3].Value-eq $spec[1]-and [int]$m.Groups[4].Value-eq $spec[2]-and [int]$m.Groups[8].Value-eq $spec[4]-and [int]$m.Groups[9].Value-eq 500-$spec[4]-and [int]$m.Groups[10].Value-eq [int]($Group-eq 1)) 'Paid child lineage/cost/body-only facts differ.'
 $key=$m.Groups[5].Value+':'+$m.Groups[6].Value;Assert-Ordinary7 (!$seen.ContainsKey($key)) 'Duplicate child identity.';$seen[$key]=$true;$refs+=('acq:'+((1..10|ForEach-Object{$m.Groups[$_].Value})-join ':'))}
 if($Role-eq 'client'){Assert-Ordinary7 ([regex]::IsMatch($Text,('SMOKE_ORDINARY7_HELD role=client group='+$Group+' packet='+$acq[0].Groups[7].Value+' incoming='+$spec[1]+' authoritativeEcho=1'))) 'No genuine client paid-card held echo.'}
 if($Group-ne 1){
 $upgrade=[regex]::Match($Text,('SMOKE_ORDINARY7_UPGRADE role='+$Role+' group='+$Group+' from='+$spec[2]+' to='+$spec[3]+' old=([1-9]\d*) oldToken=([1-9]\d*) id=([1-9]\d*) token=([1-9]\d*) owner=255 packet=0 first=65535 second=65535 item=([1-9]\d*) itemToken=([1-9]\d*) consumed=1 sun='+(500-$spec[4])+' samePacket='+$acq[0].Groups[7].Value+' packetReadyBefore=1 packetReadyAfter=1\b'))
 Assert-Ordinary7 ($upgrade.Success-and $upgrade.Groups[1].Value-eq $acq[0].Groups[5].Value-and $upgrade.Groups[2].Value-eq $acq[0].Groups[6].Value-and $upgrade.Groups[1].Value-ne $upgrade.Groups[3].Value-and $upgrade.Groups[2].Value-ne $upgrade.Groups[4].Value) 'Real item replacement/sharedowner/emptyancestry/UID differs.'
 $refs+=('item:'+((1..6|ForEach-Object{$upgrade.Groups[$_].Value})-join ':'))
 if($Role-eq 'client'){Assert-Ordinary7 ([regex]::IsMatch($Text,('SMOKE_ORDINARY7_ITEM_HELD role=client group='+$Group+' id='+$upgrade.Groups[5].Value+' token='+$upgrade.Groups[6].Value+' claimSlot=1 authoritativeEcho=1'))) 'Missing actual client typed Bucket held echo.'}
 }
 foreach($phase in $(if($Group-eq 1){@(0)}else{@(0,1)})){$bridge=if($phase){$spec[3]}else{$spec[2]};$counts=if($Group-eq 1){'1,0,1'}else{'3,3,3'};$graph=[regex]::Match($Text,('SMOKE_ORDINARY7_GRAPH role='+$Role+' group='+$Group+' phase='+$phase+' bridge='+$bridge+' counts='+$counts+' bridgeOwnProfile=0 canonicalFactories=3 ids=([1-9]\d*:[1-9]\d*,[1-9]\d*:[1-9]\d*,[1-9]\d*:[1-9]\d*)'));Assert-Ordinary7 $graph.Success 'Missing real shared three-node graph/fullUID probe.';$refs+=('graph'+$phase+':'+$graph.Groups[1].Value)}
 $kinds=@(@(117,118,121,122),@(156),@(172,173),@(258,259))[$Group];$shots=@{};$travel=@{}
 foreach($kind in $kinds){$phase=[int]($kind-in @(121,122,173,259));$birth=@([regex]::Matches($Text,('SMOKE_ORDINARY7_SHOT role='+$Role+' group='+$Group+' phase='+$phase+' id=([1-9]\d*) kind='+$kind+' damage=([1-9]\d*) motion=1 ghost='+[int]($Role-eq 'client')+'\b')));Assert-Ordinary7 ($birth.Count-gt 0) ('Missing genuine payload'+$kind);$shots[$kind]=@($birth|ForEach-Object{$_.Groups[1].Value})
 $move=@([regex]::Matches($Text,('SMOKE_ORDINARY7_TRAVEL role='+$Role+' group='+$Group+' phase='+$phase+' id=([1-9]\d*) kind='+$kind+' dx=([-+\d.eE]+) canonicalPosition=1\b')));Assert-Ordinary7 (@($move|Where-Object{(Get-Ordinary7Number $_.Groups[2].Value)-gt 4-and $shots[$kind]-contains $_.Groups[1].Value}).Count-gt 0) ('No actual trajectory for'+$kind);$travel[$kind]=@($move|ForEach-Object{$_.Groups[1].Value})
 if($Role-eq 'host'){$hits=@([regex]::Matches($Text,('SMOKE_ORDINARY7_DAMAGE role=host group='+$Group+' kind='+$kind+' projectile=([1-9]\d*) target=[1-9]\d* targetToken=[1-9]\d* damage=([1-9]\d*) nativeFlags='+$(if($kind-in @(172,173)){2}else{1})+' before=([-+\d.eE]+) after=([-+\d.eE]+) actualCall=1\b')));Assert-Ordinary7 (@($hits|Where-Object{(Get-Ordinary7Number $_.Groups[3].Value)-gt (Get-Ordinary7Number $_.Groups[4].Value)-and $shots[$kind]-contains $_.Groups[1].Value}).Count-gt 0) ('No actual primary impact/type/damage proof'+$kind)}
 }
 foreach($m in $acq){$draw=[regex]::Match($Text,('SMOKE_ORDINARY7_DRAW role='+$Role+' index='+$m.Groups[1].Value+' kind='+$spec[2]+' id='+$m.Groups[5].Value+' token='+$m.Groups[6].Value+' stage=0 alpha=(\d+)'));Assert-Ordinary7 ($draw.Success-and [int]$draw.Groups[1].Value-ge 16) 'Missing actual nonblank acquired plant Draw.'}
 if($Group-ne 1){$draw=[regex]::Match($Text,('SMOKE_ORDINARY7_DRAW role='+$Role+' index=0 kind='+$spec[3]+' id='+$upgrade.Groups[3].Value+' token='+$upgrade.Groups[4].Value+' stage=1 alpha=(\d+)'));Assert-Ordinary7 ($draw.Success-and [int]$draw.Groups[1].Value-ge 16) 'Missing actual nonblank upgraded plant Draw.'}
 foreach($kind in $kinds){$draw=[regex]::Match($Text,('SMOKE_ORDINARY7_PROJECTILE_DRAW role='+$Role+' group='+$Group+' kind='+$kind+' id=[1-9]\d* alpha=(\d+) actualNativeDraw=1'));Assert-Ordinary7 ($draw.Success-and [int]$draw.Groups[1].Value-ge 8) 'Missing actual nonblank projectile Draw.'}
 $effects=@(@(44,18),@(111),@(123,124),@(46,18))[$Group];foreach($source in $effects){Assert-Ordinary7 ([regex]::IsMatch($Text,('SMOKE_ORDINARY7_EFFECT role='+$Role+' group='+$Group+' source='+$source+' system=[1-9]\d* x=([-+\d.eE]+) y=([-+\d.eE]+) order=-?\d+ realAllocation=1\b'))) ('Actual effect allocation missing'+$source)}
 $pause=[regex]::Match($Text,('SMOKE_ORDINARY7_PAUSE role='+$Role+' group='+$Group+' hash=([1-9]\d*) localRawFrozen=1 canonicalShared=1\b'));Assert-Ordinary7 $pause.Success 'Missing local-clock and canonical pause witness.';$refs+=('pause:'+$pause.Groups[1].Value)
 $clean=[regex]::Match($Text,('SMOKE_ORDINARY7_CLEAN role='+$Role+' group='+$Group+' fixtureOwnedRetirement=1\b'));Assert-Ordinary7 $clean.Success 'Cleanup marker missing.'
 $complete=[regex]::Match($Text,('SMOKE_ORDINARY7_COMPLETE role='+$Role+' group='+$Group+' paidIncoming=1 results='+$spec[5]+' upgrade='+[int]($Group-ne 1)+' HPWrites=0 timerWrites=0 speedWrites=0 RNGWrites=0 cleanup=fixtureOwnedRetirement Night=NotExecuted Exhaustion=NotExecuted OptionalTravel=NotExecuted\b'));Assert-Ordinary7 ($complete.Success-and $complete.Index-gt $clean.Index) 'No honest complete marker after cleanup.'
 return @{refs=$refs;shots=$shots;travel=$travel;clean=$clean.Index}
}
function Assert-Ordinary7Pair([string]$HostText,[string]$ClientText,[int]$Group){$h=Get-Ordinary7Peer $HostText host $Group;$c=Get-Ordinary7Peer $ClientText client $Group;Assert-Ordinary7 (($h.refs-join ',')-eq ($c.refs-join ',')) 'Canonical acquisition/item/pause fields differ.';foreach($k in $h.shots.Keys){Assert-Ordinary7 (@($h.travel[$k]|Where-Object{$c.travel[$k]-contains $_}).Count-gt 0) ('No common actual payload trajectory'+$k)};return @{host=$h;client=$c}}
function Get-Ordinary7CommonSnapshots([string]$HostText,[string]$ClientText){
 # A paused world legitimately sends identical states. Match real TX/APPLIED
 # events with distinct local indices, bounding each payload by its TX count.
 $payloads=@{};$txIndices=@{};$rxIndices=@{};$common=@()
 foreach($m in [regex]::Matches($HostText,'SMOKE_SNAPSHOT_TX index=(\d+) bytes=(\d+) hash=([0-9a-fA-F]+)\b')){
  $index=$m.Groups[1].Value;if($txIndices.ContainsKey($index)){continue};$txIndices[$index]=$true
  $key=$m.Groups[2].Value+':'+$m.Groups[3].Value.ToUpperInvariant();$payloads[$key]=1+[int]$payloads[$key]
 }
 foreach($m in [regex]::Matches($ClientText,'SMOKE_SNAPSHOT_APPLIED index=(\d+) bytes=(\d+) hash=([0-9a-fA-F]+)\b')){
  $index=$m.Groups[1].Value;if($rxIndices.ContainsKey($index)){continue};$rxIndices[$index]=$true
  $key=$m.Groups[2].Value+':'+$m.Groups[3].Value.ToUpperInvariant()
  if([int]$payloads[$key]-gt 0){$payloads[$key]--; $common+=($index+':'+$key)}
 }
 return $common
}
function Get-ThrowerReuseSpec([int]$Group){
 Assert-Ordinary7 ($Group-ge 0-and $Group-le 3) 'ThrowerReuse group must be0..3.'
 $plans=@(@(@(65535,26,26,100,750,0),@(26,1,1111,50,750,2),@(65535,32,32,300,750,4)),@(@(32,10,1116,75,5000,0),@(29,28,1117,100,750,2),@(29,26,1118,100,750,4)),@(@(32,29,1119,50,750,0),@(32,28,1121,100,750,2),@(32,16,1149,125,5000,4),@(3,17,1048,100,750,1)),@(@(65535,28,28,100,750,0),@(28,10,1376,75,5000,2),@(65535,26,26,100,750,4)))
 return @{plans=$plans[$Group];kinds=@(@(52,53,59),@(60,61,62,63),@(64,66,67,86),@(54,55,201,202,52))[$Group];effects=@(@(0,84,55),@(56,57),@(58,60,61,74),@(0,44,24))[$Group]}
}
function Get-ThrowerReusePeer([string]$Text,[string]$Role,[int]$Group){
 Assert-Ordinary7 ($Text-notmatch 'TRACE_EVIDENCE_INCOMPLETE|TRACE_QUEUE_OVERFLOW|TRACE_LOG_OVERFLOW|evidenceIncomplete=1|SMOKE_FAIL|snapshot[^\r\n]*reject|Access Violation|Fatal:|unhandled exception') 'Rejected/incomplete ThrowerReuse evidence.'
 $spec=Get-ThrowerReuseSpec $Group;$f='[-+\d.eE]+';$refs=@();$shots=@{};$travel=@{};$sun=500
 $acq=@([regex]::Matches($Text,('SMOKE_THROWER_REUSE_ACQUIRE role='+$Role+' group='+$Group+' index=(\d+) base=(\d+) incoming=(\d+) result=(\d+) id=([1-9]\d*) token=([1-9]\d*) owner=1 packet=([1-9]\d*) cost=(\d+) sunBefore=(\d+) sunAfter=(\d+) cooldown=(\d+) hp=([1-9]\d*) row=(\d+) nativeSDL=1\b')))
 Assert-Ordinary7 ($acq.Count-eq $spec.plans.Count) 'All exact paid ThrowerReuse actors required.'
 for($i=0;$i-lt $spec.plans.Count;++$i){$p=$spec.plans[$i];$m=$acq[$i];Assert-Ordinary7 ([int]$m.Groups[1].Value-eq $i-and [int]$m.Groups[2].Value-eq $p[0]-and [int]$m.Groups[3].Value-eq $p[1]-and [int]$m.Groups[4].Value-eq $p[2]-and [int]$m.Groups[8].Value-eq $p[3]-and [int]$m.Groups[9].Value-eq $sun-and [int]$m.Groups[10].Value-eq $sun-$p[3]-and [int]$m.Groups[11].Value-eq $p[4]-and [int]$m.Groups[13].Value-eq $p[5]) 'Paid ThrowerReuse recipe/cost/CD/SUN/cell mismatch.';$sun-=$p[3];$refs+=('paid:'+((1..13|ForEach-Object{$m.Groups[$_].Value})-join ':'))
  if($p[0]-ne 65535){$parent=[regex]::Match($Text,('SMOKE_THROWER_REUSE_PREREQ role='+$Role+' group='+$Group+' index='+$i+' kind='+$p[0]+' id=([1-9]\d*) token=([1-9]\d*) freeFactory=1 naturalStats=1'));Assert-Ordinary7 ($parent.Success-and $parent.Groups[1].Value-ne $m.Groups[5].Value-and $parent.Groups[2].Value-ne $m.Groups[6].Value) 'Real prerequisite/full-generation replacement missing.';$refs+=('parent:'+$parent.Groups[1].Value+':'+$parent.Groups[2].Value)}
  if($Role-eq 'client'){Assert-Ordinary7 ($Text-match ('SMOKE_THROWER_REUSE_HELD role=client group='+$Group+' index='+$i+' packet='+$m.Groups[7].Value+' incoming='+$p[1]+' authoritativeEcho=1')) 'Client held-card authoritative echo missing.'}
  $draw=[regex]::Match($Text,('SMOKE_ORDINARY7_DRAW role='+$Role+' index='+$i+' kind='+$p[2]+' id='+$m.Groups[5].Value+' token='+$m.Groups[6].Value+' stage=0 alpha=(\d+)'));Assert-Ordinary7 ($draw.Success-and [int]$draw.Groups[1].Value-ge 16) 'Actual paid actor native draw missing/blank.'
 }
 foreach($kind in $spec.kinds){$birth=@([regex]::Matches($Text,('SMOKE_THROWER_REUSE_SHOT role='+$Role+' group='+$Group+' id=([1-9]\d*) kind='+$kind+' from=([1-9]\d*) damage=([1-9]\d*) motion=1 ghost='+[int]($Role-eq 'client')+' sourceRevision=41 way=8\b')));$parents=@{52=26;53=1111;59=32;60=1116;61=1117;62=1117;63=1118;64=1119;66=1121;67=1121;86=1149;54=28;55=28;201=1376;202=1376};Assert-Ordinary7 ($birth.Count-gt 0-and @($birth|Where-Object {[int]$_.Groups[2].Value-ne $parents[$kind]}).Count-eq 0) ('Natural exact source payload/fromType missing: '+$kind);$shots[$kind]=@($birth|ForEach-Object {$_.Groups[1].Value})
  $moves=@([regex]::Matches($Text,('SMOKE_THROWER_REUSE_TRAVEL role='+$Role+' group='+$Group+' id=([1-9]\d*) kind='+$kind+' dx=('+ $f +') canonicalPosition=1\b')));$valid=@($moves|Where-Object {[Math]::Abs((Get-Ordinary7Number $_.Groups[2].Value))-gt 4-and $shots[$kind]-contains $_.Groups[1].Value});Assert-Ordinary7 ($valid.Count-gt 0) ('Genuine payload trajectory missing: '+$kind);$travel[$kind]=@($valid|ForEach-Object {$_.Groups[1].Value})
  $draw=@([regex]::Matches($Text,('SMOKE_THROWER_REUSE_PROJECTILE_DRAW role='+$Role+' group='+$Group+' id=([1-9]\d*) kind='+$kind+' alpha=(\d+) actualNativeDraw=1')));Assert-Ordinary7 (@($draw|Where-Object {$shots[$kind]-contains $_.Groups[1].Value-and [int]$_.Groups[2].Value-ge 8}).Count-gt 0) 'Actual projectile draw missing/blank.'
  if($Role-eq 'host'){$flags=if($kind-in @(59,60,64,201,202)){2}else{1};$damage=@([regex]::Matches($Text,('SMOKE_THROWER_REUSE_DAMAGE role=host group='+$Group+' kind='+$kind+' projectile=([1-9]\d*) target=[1-9]\d* targetToken=[1-9]\d* damage=[1-9]\d* nativeFlags='+$flags+' before=('+ $f +') after=('+ $f +') actualCall=1\b')));Assert-Ordinary7 (@($damage|Where-Object {$shots[$kind]-contains $_.Groups[1].Value-and (Get-Ordinary7Number $_.Groups[2].Value)-gt (Get-Ordinary7Number $_.Groups[3].Value)}).Count-gt 0) ('Actual primary damage/type witness missing: '+$kind)}
 }
 $resources=@{0=7300;55=8955;56=8956;57=57;58=8958;60=8960;61=8961;74=8974;84=8984}
 foreach($source in $spec.effects){if($Group-eq 3-and $source-in @(24,44)){Assert-Ordinary7 ($Text-match ('SMOKE_KERNEL_G3_FX role='+$Role+' source='+$source+' resource='+$source+' system=[1-9]\d* order=-?\d+ realAllocation=1\b')) 'Actual source24/44 kernel allocation receipt missing.';continue};Assert-Ordinary7 ($Text-match ('SMOKE_LOBBER41_FX role='+$Role+' source='+$source+' resource='+$resources[$source]+' system=[1-9]\d* x='+$f+' y='+$f+' order=-?\d+ realAllocation=1\b')) ('Real source/cache-scoped FX allocation missing: '+$source)}
 if($Group-eq 2){$nut=$acq[3];$id=$nut.Groups[5].Value;$token=$nut.Groups[6].Value
  foreach($stage in 0..2){$m=[regex]::Match($Text,('SMOKE_THROWER_REUSE_NUT_STAGE role='+$Role+' group=2 id='+$id+' token='+$token+' stage='+$stage+' hp=([1-9]\d*) max=([1-9]\d*) naturalDamage=1'));Assert-Ordinary7 $m.Success 'Actual CaltropNut source damage-stage/node witness missing.';$hp=[int]$m.Groups[1].Value;$max=[int]$m.Groups[2].Value;Assert-Ordinary7 ($hp-le $max-and $(if($stage-eq 0){$hp-eq $max}elseif($stage-eq 1){$hp-lt 2*$max/3-and $hp-gt $max/3}else{$hp-lt $max/3})) 'CaltropNut stage lacks actual strict-third natural HP.'}
  foreach($stage in @(1,2)){$resource=7633+$stage;$path='Wallnut_cracked'+$stage+'/NutDust';Assert-Ordinary7 ($Text-match ('SMOKE_BITE41_PS role='+$Role+' kind=1048 id='+$id+' token='+$token+' stage='+$stage+' resource='+$resource+' system=[1-9]\d* node='+[regex]::Escape($path)+' component=[1-9]\d* generation=[1-9]\d*\b')) 'CaltropNut actual stage-bound PS allocation missing.'}
  $bite=[regex]::Match($Text,('SMOKE_THROWER_REUSE_NUT_BITE role='+$Role+' group=2 id='+$id+' token='+$token+' before=(\d+) after=(\d+) source50=1'));Assert-Ordinary7 ($bite.Success-and [int]$bite.Groups[1].Value-gt [int]$bite.Groups[2].Value-and ([int]$bite.Groups[1].Value-[int]$bite.Groups[2].Value)%50-eq 0) 'Natural positive50-multiple bite damage missing.'
  if($Role-eq 'host'){$biters=@([regex]::Matches($Text,('SMOKE_THROWER_REUSE_BITER role=host id=([1-9]\d*) token=([1-9]\d*) kind=0 initialX='+$f+' contactGap=8 initialPositionOnly=1 naturalStats=1')));Assert-Ordinary7 ($biters.Count-ge 2) 'Actual natural-stat biter factories missing.';$actual=@($biters|Where-Object {$Text-match ('Fusion source Zombie bite id='+$_.Groups[1].Value+' kind=0 entity=1 target='+$id+' generation='+$token+' ')});Assert-Ordinary7 ($actual.Count-gt 0) 'No real source0 attack callback targeting this Nut full generation.'}
 }
 $pause=[regex]::Match($Text,('SMOKE_THROWER_REUSE_PAUSE role='+$Role+' group='+$Group+' hash=([1-9]\d*) localRawFrozen=1 canonicalShared=1\b'));Assert-Ordinary7 $pause.Success 'Actual local/canonical paused state missing.';$refs+=('pause:'+$pause.Groups[1].Value)
 $resume=[regex]::Match($Text,('SMOKE_THROWER_REUSE_RESUMED role='+$Role+' group='+$Group+' nativeTickProgress=1'));Assert-Ordinary7 ($resume.Success-and $resume.Index-gt $pause.Index) 'Native clocks did not resume after pause.'
 $clean=[regex]::Match($Text,('SMOKE_THROWER_REUSE_CLEAN role='+$Role+' group='+$Group+' fixtureOwnedRetirement=1'));$complete=[regex]::Match($Text,('SMOKE_THROWER_REUSE_COMPLETE role='+$Role+' group='+$Group+' paid='+$spec.plans.Count+' initialSUN=500 paidSUN='+$sun+' HPWrites=0 timerWrites=0 speedWrites=0 RNGWrites=0 initialBiterPositions=\d+ naturalAlternativesRequired=1 pauseResume=1'))
 Assert-Ordinary7 ($clean.Success-and $clean.Index-gt $resume.Index-and $complete.Success-and $complete.Index-gt $clean.Index) 'Actual completed cleanup/full lifecycle missing.'
 return @{refs=$refs;shots=$shots;travel=$travel;clean=$clean.Index;paid=$spec.plans.Count;sun=$sun;payloads=$spec.kinds}
}
function Assert-ThrowerReusePair([string]$HostText,[string]$ClientText,[int]$Group){$h=Get-ThrowerReusePeer $HostText host $Group;$c=Get-ThrowerReusePeer $ClientText client $Group;Assert-Ordinary7 (($h.refs-join ',')-eq ($c.refs-join ',')) 'Paired paid/source/full-generation/pause fields differ.';foreach($k in $h.shots.Keys){Assert-Ordinary7 (@($h.travel[$k]|Where-Object {$c.travel[$k]-contains $_}).Count-gt 0) ('No common live source payload trajectory: '+$k)};return @{host=$h;client=$c}}

function Get-Fume5Peer([string]$Text,[string]$Role,[int]$Group){
 Assert-Ordinary7 ($Text-notmatch 'TRACE_EVIDENCE_INCOMPLETE|TRACE_QUEUE_OVERFLOW|TRACE_LOG_OVERFLOW|evidenceIncomplete=1|SMOKE_FAIL|snapshot[^\r\n]*reject|Access Violation|Fatal:|unhandled exception') 'Rejected/incomplete Fume5 evidence.'
 $plans=@();if($Group-eq 0){$plans=@(@(1153,0,1065,100),@(7,25,1158,100))}else{$plans=,@(7,29,1172,50)};$refs=@();$sun=500;$f='[-+\d.eE]+';$paid=@{}
 $acq=@([regex]::Matches($Text,('SMOKE_FUME5_ACQUIRE role='+$Role+' group='+$Group+' index=(\d+) base=(\d+) incoming=(\d+) result=(\d+) id=([1-9]\d*) token=([1-9]\d*) owner=1 packet=([1-9]\d*) cost=(\d+) sunBefore=(\d+) sunAfter=(\d+) cooldown=(\d+)')))
 Assert-Ordinary7 ($acq.Count-eq $plans.Count) 'Fume5 exact paid recipe count missing.'
 for($i=0;$i-lt $plans.Count;++$i){$m=$acq[$i];$p=$plans[$i];Assert-Ordinary7 ([int]$m.Groups[1].Value-eq $i-and [int]$m.Groups[2].Value-eq $p[0]-and [int]$m.Groups[3].Value-eq $p[1]-and [int]$m.Groups[4].Value-eq $p[2]-and [int]$m.Groups[8].Value-eq $p[3]-and [int]$m.Groups[9].Value-eq $sun-and [int]$m.Groups[10].Value-eq $sun-$p[3]-and [int]$m.Groups[11].Value-eq 750) 'Fume5 paid lineage/cost/CD/SUN differs.';$sun-=$p[3];$paid[$p[2]]=$m;$refs+=('paid:'+((1..11|ForEach-Object{$m.Groups[$_].Value})-join ':'))
  $parent=[regex]::Match($Text,('SMOKE_FUME5_PREREQ role='+$Role+' group='+$Group+' index='+$i+' kind='+$p[0]+' id=([1-9]\d*) token=([1-9]\d*) freeFactory=1'));Assert-Ordinary7 ($parent.Success-and $parent.Groups[1].Value-ne $m.Groups[5].Value-and $parent.Groups[2].Value-ne $m.Groups[6].Value) 'Fume5 genuine prerequisite generation missing.'
  if($Role-eq 'client'){Assert-Ordinary7 ($Text-match ('SMOKE_FUME5_HELD role=client group='+$Group+' index='+$i+' packet='+$m.Groups[7].Value+' incoming='+$p[1]+' authoritativeEcho=1')) 'Fume5 client held-card echo missing.'}
  Assert-Ordinary7 ($Text-match ('SMOKE_ORDINARY7_DRAW role='+$Role+' index='+$i+' kind='+$p[2]+' id='+$m.Groups[5].Value+' token='+$m.Groups[6].Value+' stage=0 alpha=([1-9]\d*)')) 'Fume5 actual paid native draw missing.'
 }
 if($Group-eq 0){$oldId=$paid[1158].Groups[5].Value;$oldToken=$paid[1158].Groups[6].Value
  foreach($phase in 0..1){$from=1158+$phase;$to=$from+1;$m=[regex]::Match($Text,('SMOKE_FUME5_UPGRADE role='+$Role+' phase='+$phase+' from='+$from+' to='+$to+' old=([1-9]\d*) oldToken=([1-9]\d*) id=([1-9]\d*) token=([1-9]\d*) owner=255 packet=0 first=65535 second=65535 item=([1-9]\d*) itemToken=([1-9]\d*) type='+$phase+' consumed=1 sun='+$sun+' money=3000'))
   Assert-Ordinary7 ($m.Success-and $m.Groups[1].Value-eq $oldId-and $m.Groups[2].Value-eq $oldToken-and $m.Groups[3].Value-ne $oldId-and $m.Groups[4].Value-ne $oldToken) 'Fume5 genuine Bucket/Helmet replacement/ancestry/consume missing.';$oldId=$m.Groups[3].Value;$oldToken=$m.Groups[4].Value;$refs+=('item:'+((1..6|ForEach-Object{$m.Groups[$_].Value})-join ':'))
   if($Role-eq 'client'){Assert-Ordinary7 ($Text-match ('SMOKE_FUME5_ITEM_HELD role=client phase='+$phase+' id='+$m.Groups[5].Value+' token='+$m.Groups[6].Value+' type='+$phase+' claimSlot=1 authoritativeEcho=1')) 'Real client held item phase missing.'}
   Assert-Ordinary7 ($Text-match ('SMOKE_ORDINARY7_DRAW role='+$Role+' index=1 kind='+$to+' id='+$oldId+' token='+$oldToken+' stage='+($phase+1)+' alpha=[1-9]\d*')) 'Actual upgraded source model draw missing.'
  }
  Assert-Ordinary7 ($Text-match ('SMOKE_FUME5_PROFILE role='+$Role+' kind=1065 payload=10 callbacks=4 baseInterval=2.25 state=shoot_g ')) 'Actual1065 default profile missing.'
 }else{foreach($kind in @(7,1037,1023,6)){Assert-Ordinary7 ($Text-match ('SMOKE_FUME5_PROBE role='+$Role+' kind='+$kind+' id=[1-9]\d* token=[1-9]\d* row=\d freeFactory=1')) 'Disclosed old Fume policy probe missing.'}
  Assert-Ordinary7 ($Text-match ('SMOKE_FUME5_COLD role='+$Role+' target=[1-9]\d* token=[1-9]\d* level=[1-9]\d* natural=1')) 'Natural IceFume cold adoption missing.'
  Assert-Ordinary7 ($Text-match ('SMOKE_FUME5_POISON role='+$Role+' target=[1-9]\d* token=[1-9]\d* level=[1-9]\d* natural=1')) 'Natural GarlicFume poison adoption missing.'
 }
 $damageKinds=if($Group-eq 0){@(1065,1158,1159,1160)}else{@(6,7,1037,1172)}
 foreach($kind in $damageKinds){$m=@([regex]::Matches($Text,('SMOKE_FUME5_DAMAGE role='+$Role+' group='+$Group+' phase=\d plantKind='+$kind+' target=[1-9]\d* targetToken=[1-9]\d* sourceKind=(?:0|4) before=('+ $f +') after=('+ $f +') firstArmorPresentBefore=[01] naturalSnapshotDelta=1')));Assert-Ordinary7 (@($m|Where-Object {(Get-Ordinary7Number $_.Groups[1].Value)-gt (Get-Ordinary7Number $_.Groups[2].Value)}).Count-gt 0) ('Actual natural health delta missing: '+$kind)}
 if($Group-eq 1){Assert-Ordinary7 ($Text-match ('SMOKE_FUME5_DAMAGE role='+$Role+' group=1 phase=0 plantKind=1023 ') -or $Text-match ('SMOKE_FUME5_HYPNO role='+$Role+' target=[1-9]\d* token=[1-9]\d* naturalRandomSuccess=1 RNGWrites=0')) 'HypnoFume natural damage or random-success observation missing.'}
 $fx=if($Group-eq 0){@(91,92,93)}else{@(17,19,21,30,94)};foreach($kind in $fx){$resource=if($kind-eq 17){8917}elseif($kind-ge 91){8900+$kind}else{$kind};Assert-Ordinary7 ($Text-match ('SMOKE_FUME5_FX role='+$Role+' group='+$Group+' source='+$kind+' resource='+$resource+' system=[1-9]\d* order=-?\d+ realAllocation=1')) ('Real Fume allocation/reliable receipt missing: '+$kind)}
 $puff6Shots=@();if($Group-eq 1){$probe=[regex]::Match($Text,('SMOKE_FUME5_PROBE role='+$Role+' kind=6 id=([1-9]\d*) token=([1-9]\d*) row=3 freeFactory=1'));Assert-Ordinary7 $probe.Success 'Puff6 real source probe identity missing.'
  $born=@([regex]::Matches($Text,('SMOKE_FUME5_PUFF6 role='+$Role+' plant='+$probe.Groups[1].Value+' token='+$probe.Groups[2].Value+' projectile=([1-9]\d*) fullUID=[1-9]\d* kind=9 from=6 damage=20 motion=5 way=1 ghost='+[int]($Role-eq 'client')+' alpha=(\d+) validMetadata=1 actualNativeDraw=1')));Assert-Ordinary7 (@($born|Where-Object {[int]$_.Groups[2].Value-ge 8}).Count-gt 0) 'Actual source9 fromPuff6 valid Puff motion/nonblank draw missing.';$puff6Shots=@($born|Where-Object {[int]$_.Groups[2].Value-ge 8}|ForEach-Object {$_.Groups[1].Value});$refs+=('puff6:'+$probe.Groups[1].Value+':'+$probe.Groups[2].Value)
 }
 $shots=@();if($Group-eq 0){$m=@([regex]::Matches($Text,('SMOKE_FUME5_PUFF role='+$Role+' plant='+$paid[1065].Groups[5].Value+' token='+$paid[1065].Groups[6].Value+' projectile=([1-9]\d*) fullUID=[1-9]\d* kind=10 from=1065 damage=20 ghost='+[int]($Role-eq 'client')+' tick=(\d+) counter=(-?\d+) cycle=(\d+)')));$shots=@($m|ForEach-Object {$_.Groups[1].Value});Assert-Ordinary7 ($shots.Count-ge 8-and @($shots|Select-Object -Unique).Count-eq $shots.Count) 'Fewer than8 distinct actual1065 births.'
  if($Role-eq 'host'){
   $cycles=@($m|Group-Object {$_.Groups[4].Value}|Where-Object Count -eq 4)
   Assert-Ordinary7 ($cycles.Count-ge 2) 'Two complete natural4-callback cycles missing.'
   foreach($c in $cycles){
    $counters=@()
    foreach($q in $c.Group){
     # Non-split1065 uses the timed dispatcher without a SplitEmissionSpec.
     $birth=[regex]::Match($Text,('Fusion native CherryShooter projectile plant='+$paid[1065].Groups[5].Value+' id='+$q.Groups[1].Value+' kind=10 damage=20 [^\r\n]*shootCounter=(\d+) special=0 event=-1\b'))
     Assert-Ordinary7 ($birth.Success-and [int]$birth.Groups[1].Value-eq [int]$q.Groups[3].Value) 'No matching actual generic callback producer/counter trace.'
     $counters += [int]$birth.Groups[1].Value
    }
    # Source markers are .2s apart at stateSpeed1.3, Awake speed .9..1.1.
    # Quantization at100Hz gives13..18ticks, constant within a burst to1tick.
    $gaps=@(for($i=1;$i-lt 4;++$i){$counters[$i-1]-$counters[$i]})
    Assert-Ordinary7 (@($gaps|Where-Object{$_-lt 13-or $_-gt 18}).Count-eq 0-and (($gaps|Measure-Object -Maximum).Maximum-($gaps|Measure-Object -Minimum).Minimum)-le 1) '1065 source callback counter spacing differs.'
   }
  }
 }
 $pause=[regex]::Match($Text,('SMOKE_FUME5_PAUSE role='+$Role+' group='+$Group+' hash=([1-9]\d*) localRawFrozen=1 canonicalShared=1'));Assert-Ordinary7 $pause.Success 'Fume5 local/canonical pause proof missing.';$refs+=('pause:'+$pause.Groups[1].Value)
 $clean=[regex]::Match($Text,('SMOKE_FUME5_CLEAN role='+$Role+' group='+$Group+' fixtureOwnedRetirement=1'));Assert-Ordinary7 $clean.Success 'Fume5 owned cleanup missing.'
 $complete=[regex]::Match($Text,('SMOKE_FUME5_COMPLETE role='+$Role+' group='+$Group+' paid='+$plans.Count+' itemUses='+$(if($Group-eq 0){2}else{0})+' sun='+$sun+' HPWrites=0 timerWrites=0 speedWrites=0 RNGWrites=0 naturalHypnoSuccess=[01] pauseResume=1'));Assert-Ordinary7 ($complete.Success-and $complete.Index-gt $clean.Index) 'Fume5 honest completion missing.'
 return @{refs=$refs;shots=$shots;puff6Shots=$puff6Shots;clean=$clean.Index}
}
function Assert-Fume5Pair([string]$HostText,[string]$ClientText,[int]$Group){$h=Get-Fume5Peer $HostText host $Group;$c=Get-Fume5Peer $ClientText client $Group;Assert-Ordinary7 (($h.refs-join ',')-eq ($c.refs-join ',')) 'Fume5 paid/item/fullgeneration/pause fields differ.';if($Group-eq 0){Assert-Ordinary7 (@($h.shots|Where-Object {$c.shots-contains $_}).Count-ge 8) 'Fume5 fewer than8 actual shared1065 births.'}else{Assert-Ordinary7 (@($h.puff6Shots|Where-Object {$c.puff6Shots-contains $_}).Count-gt 0) 'No shared actualsource9 projectile ID fromPuff6.'};return @{host=$h;client=$c}}

if($FunctionsOnly){return}
if(!$RepoPath){$RepoPath=(Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '../..')).Path};$RepoPath=[IO.Path]::GetFullPath($RepoPath)
if(!$GameExe){$GameExe=Join-Path $RepoPath 'build/ReleaseGOTY_Win32/bin/PlantsVsZombies.exe'}
if(!$ArtifactsRoot){$ArtifactsRoot=Join-Path $RepoPath 'work/fusion/v41/native-ordinary7'}
Assert-Ordinary7 (![string]::IsNullOrWhiteSpace($BuildGuardPath)) 'Fresh Root build guard required.'
$savedSeed=$Seed;$savedArtifacts=$ArtifactsRoot
$protocol=[int]([regex]::Match((Get-Content -LiteralPath (Join-Path $RepoPath 'Lawn/Net/NetCommon.cpp') -Raw),'NET_PROTOCOL_VERSION\s*=\s*(\d+)').Groups[1].Value)
$fns=[int]([regex]::Match((Get-Content -LiteralPath (Join-Path $RepoPath 'Lawn/Fusion/FusionNativeWire.h') -Raw),'kNativeFusionSnapshotVersion\s*=\s*(\d+)').Groups[1].Value)
. (Join-Path $RepoPath 'tests/CoopSmoke/RunCoopSmoke.ps1') -FunctionsOnly -Background -GameExe $GameExe -ArtifactsRoot $ArtifactsRoot -TimeoutSeconds $TimeoutSeconds -Seed $Seed -HostWindowWidth 1066 -ClientWindowWidth 800
$Seed=$savedSeed;$ArtifactsRoot=$savedArtifacts;$GameExe=Get-NormalizedPath $GameExe;$gameDir=Split-Path -Parent $GameExe
$exeHash=(Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash;$guard=Get-Content -LiteralPath $BuildGuardPath -Raw|ConvertFrom-Json
Assert-Ordinary7 ($guard.observedBuildExitCode-eq 0-and $guard.sha256-eq $exeHash-and $guard.protocol-eq $protocol-and $guard.fns-eq $fns) 'Build/executable/protocol/FNS guard mismatch.'
$runId=[guid]::NewGuid().ToString('N');$runDir=Join-Path (Get-NormalizedPath $ArtifactsRoot) ('group'+$Group+'_'+$runId)
$hostDir=Join-Path $runDir 'host';$clientDir=Join-Path $runDir 'client';$hostLogs=Join-Path $hostDir 'logs';$clientLogs=Join-Path $clientDir 'logs'
$hostProcess=$null;$clientProcess=$null;$failure='';$frames=@();$common=@();$environment=@{};$hostText='';$clientText=''
foreach($entry in @(Get-ChildItem Env:|Where-Object Name -like 'PVZ_COOP_SMOKE_*')){$environment[$entry.Name]=$entry.Value}
foreach($name in @('PVZ_COOP_SMOKE_FUSION_NATIVE','PVZ_COOP_SMOKE_FUSION_ORDINARY7','PVZ_COOP_SMOKE_FUSION_ORDINARY7_GROUP','PVZ_COOP_SMOKE_HIDE_CONTROL_CHAT','PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY','PVZ_COOP_SMOKE_FUSION_ORDINARY7_SUITE','PVZ_COOP_SMOKE_FUSION_LOBBER41','PVZ_COOP_SMOKE_FUSION_BITE41')){if(!$environment.ContainsKey($name)){$environment[$name]=$null}}
try{
 if(@(Get-CimInstance Win32_Process -Filter "Name='PlantsVsZombies.exe'").Count){throw 'Existing game running; refusing to touch it.'}
 $port=Get-FreeLoopbackPort;foreach($name in $environment.Keys){[Environment]::SetEnvironmentVariable($name,$null,'Process')}
 $env:PVZ_COOP_SMOKE_FUSION_NATIVE='1';$env:PVZ_COOP_SMOKE_FUSION_ORDINARY7='1';$env:PVZ_COOP_SMOKE_FUSION_ORDINARY7_GROUP=[string]$Group;$env:PVZ_COOP_SMOKE_HIDE_CONTROL_CHAT='1';$env:PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY='1';if($Suite-eq 'Fume5'){$env:PVZ_COOP_SMOKE_FUSION_ORDINARY7_SUITE='fume5'};if($Suite-eq 'ThrowerReuse'){$env:PVZ_COOP_SMOKE_FUSION_ORDINARY7_SUITE='thrower_reuse';$env:PVZ_COOP_SMOKE_FUSION_LOBBER41='1';$env:PVZ_COOP_SMOKE_FUSION_BITE41='1'}
 foreach($role in @('host','client')){
  $root=if($role-eq 'host'){$hostDir}else{$clientDir};$width=if($role-eq 'host'){1066}else{800};$logs=Join-Path $root 'logs';$appData=Join-Path $root 'appdata';Ensure-Directory $logs;Ensure-Directory $appData
  Write-CoopConfig -Path (Join-Path $root 'coop.ini') -Nickname ('ORDINARY7'+$role) -WindowWidth $width -WindowHeight 600
  Write-SmokeManifest -Path (Join-Path $root 'smoke.ini') -Role $role -Nickname ('ORDINARY7'+$role) -AppDataDirectory $appData -ConfigPath (Join-Path $root 'coop.ini') -LogDirectory $logs -ResultPath (Join-Path $root 'result.json') -SelectedPort $port -SelectedMode fusion_validation -SelectedLevel 1 -SelectedSeed $Seed -SelectedTimeoutMs ($TimeoutSeconds*1000) -RequiredSnapshots 8 -SelectedSkipIntro 0
 }
 Write-SmokeStatus ('Ordinary7 owned pair protocol='+$protocol+' FNS='+$fns+' artifacts='+$runDir)
 $hostProcess=Start-SmokeProcess -Executable $GameExe -WorkingDirectory $gameDir -ManifestPath (Join-Path $hostDir 'smoke.ini') -Role host -RunId $runId -EnableUnicodeChat $false
 Save-PidLedger -Path (Join-Path $runDir 'pids.json') -Executable $GameExe -HostProcess $hostProcess -ClientProcess $null
 Wait-ForLogPattern -LogDirectory $hostLogs -Pattern ('(?im)host listening port='+$port+'\b') -Process $hostProcess -Role host -TimeoutSeconds 90
 $clientProcess=Start-SmokeProcess -Executable $GameExe -WorkingDirectory $gameDir -ManifestPath (Join-Path $clientDir 'smoke.ini') -Role client -RunId $runId -EnableUnicodeChat $false
 Save-PidLedger -Path (Join-Path $runDir 'pids.json') -Executable $GameExe -HostProcess $hostProcess -ClientProcess $clientProcess
 $results=@(Wait-ForResults -HostResultPath (Join-Path $hostDir 'result.json') -ClientResultPath (Join-Path $clientDir 'result.json') -HostProcess $hostProcess -ClientProcess $clientProcess -HostLogDirectory $hostLogs -ClientLogDirectory $clientLogs -TimeoutSeconds $TimeoutSeconds)
 Assert-Ordinary7 ($results.Count-eq 2) 'Expected two actual peer results.'
 foreach($result in $results){$samples=if($result.role-eq 'host'){[int]$result.snapshotsSent}else{[int]$result.snapshotsApplied};Assert-Ordinary7 ($result.status-eq 'pass'-and $result.protocol-eq $protocol-and $result.mode-eq 'fusion_validation'-and $samples-ge 8) 'Actual native result/protocol/mode/snapshots failed.'}
 $settle=[Diagnostics.Stopwatch]::StartNew();do{$ht=Get-CombinedLogText -LogDirectory $hostLogs;$ct=Get-CombinedLogText -LogDirectory $clientLogs;if($ht-match ($completeMarker+' role=host')-and $ct-match ($completeMarker+' role=client')){break};Start-Sleep -Milliseconds 50}while($settle.ElapsedMilliseconds-lt 5000)
 Assert-Ordinary7 ($ht-match ($completeMarker+' role=host')-and $ct-match ($completeMarker+' role=client')) 'Result written before trace settled; terminal evidence missing.'
}catch{$failure=$_.Exception.Message}
finally{
 foreach($name in $environment.Keys){[Environment]::SetEnvironmentVariable($name,$environment[$name],'Process')}
 $clientStopped=Stop-OwnedProcess -Process $clientProcess -Role client;$hostStopped=Stop-OwnedProcess -Process $hostProcess -Role host
 if(!$clientStopped-or !$hostStopped){$failure+=' Owned process cleanup failed.'}
}
if(!$failure){try{
 Add-Type -AssemblyName System.Drawing
 $hostText=Get-CombinedLogText -LogDirectory $hostLogs;$clientText=Get-CombinedLogText -LogDirectory $clientLogs;$evidence=if($Suite-eq 'Fume5'){Assert-Fume5Pair $hostText $clientText $Group}elseif($Suite-eq 'ThrowerReuse'){Assert-ThrowerReusePair $hostText $clientText $Group}else{Assert-Ordinary7Pair $hostText $clientText $Group}
 foreach($role in @('host','client')){
  $root=if($role-eq 'host'){$hostDir}else{$clientDir};$width=if($role-eq 'host'){1066}else{800};$text=if($role-eq 'host'){$hostText}else{$clientText};$lastDraw=0
  $frameTags=if($Suite-eq 'Fume5'){@('fume5_acquired','fume5_combat0')+$(if($Group-eq 0){@('fume5_combat1','fume5_combat2')}else{@()})+@('fume5_pause','fume5_resumed','fume5_complete')}elseif($Suite-eq 'ThrowerReuse'){@('reuse_acquired')+$(if($Group-eq 2){@('reuse_crack1','reuse_crack2')}else{@()})+@('reuse_combat','reuse_pause','reuse_resumed','reuse_complete')}else{@('acquired')+$(if($Group-eq 1){@()}else{@('upgraded')})+@('combat','pause','complete')}
  foreach($tag in $frameTags){
   $marks=@([regex]::Matches($text,('SMOKE_ORDINARY7_FRAME role='+$role+' tag='+$tag+' draw=([1-9]\d*)\b')));Assert-Ordinary7 ($marks.Count-eq 1-and [int]$marks[0].Groups[1].Value-gt $lastDraw) 'Missing/duplicate/nonfresh native frame marker.';$lastDraw=[int]$marks[0].Groups[1].Value
   $path=Join-Path $root ('fusion_ordinary7_'+$tag+'.bmp');Assert-Ordinary7 (Test-Path -LiteralPath $path -PathType Leaf) ('Missing actual frame '+$tag)
   $image=[Drawing.Bitmap]::new($path);try{Assert-Ordinary7 ($image.Width-eq $width-and $image.Height-eq 600) 'Wrong viewport.';$colors=[Collections.Generic.HashSet[int]]::new();for($y=16;$y-lt 600;$y+=31){for($x=16;$x-lt $width;$x+=37){[void]$colors.Add($image.GetPixel($x,$y).ToArgb())}};Assert-Ordinary7 ($colors.Count-ge 8) 'Blank actual frame.'}finally{$image.Dispose()}
   $frames+=@{role=$role;tag=$tag;path=$path;sha256=(Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash}
  }
 }
 $common=@(Get-Ordinary7CommonSnapshots $hostText.Substring($evidence.host.clean) $clientText.Substring($evidence.client.clean))
 Assert-Ordinary7 ($common.Count-ge 5) 'Fewer than five actual common snapshots after fixture-owned cleanup.'
 Assert-Ordinary7 ((Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash-eq $exeHash) 'Executable changed during run.'
}catch{$failure=$_.Exception.Message}}
Ensure-Directory $runDir
[ordered]@{status=$(if($failure){'Failed'}else{'Passed'});error=$failure;fixture=$Suite;group=$Group;protocol=$protocol;fns=$fns;seed=$Seed;executable_sha256=$exeHash;commonSnapshots=$common.Count;frames=$frames;owned_cleanup=[bool]($clientStopped-and $hostStopped);paidIncoming=$(if($Suite-eq 'Fume5'){if($Group-eq 0){2}else{1}}elseif($Suite-eq 'ThrowerReuse'){(Get-ThrowerReuseSpec $Group).plans.Count}else{1});freePrerequisiteCount=$(if($Suite-eq 'Fume5'){if($Group-eq 0){2}else{1}}elseif($Suite-eq 'ThrowerReuse'){@((Get-ThrowerReuseSpec $Group).plans|Where-Object {$_[0]-ne 65535}).Count}elseif($Group-eq 1){3}else{1});itemUpgrade=$(if($Suite-eq 'Fume5'){'Group0: real client Bucket224 then Helmet225; Group1:none'}elseif($Suite-eq 'ThrowerReuse'-or $Group-eq 1){'NotApplicable'}else{'real client SDL Bucket0, fresh sharedowner/noancestry'});sourcePayloads=$(if($Suite-eq 'Fume5'){if($Group-eq 0){@(10)}else{@(9)}}elseif($Suite-eq 'ThrowerReuse'){(Get-ThrowerReuseSpec $Group).kinds}else{@()});naturalAlternativesRequired=($Suite-eq 'ThrowerReuse');kernelPrefrozen4x=$(if($Suite-eq 'ThrowerReuse'-and $Group-eq 3){if($hostText-match 'SMOKE_KERNEL_G3_FROZEN kind=(201|202) projectile=[1-9]\d* target=[1-9]\d* token=[1-9]\d* base=[1-9]\d* raw=[1-9]\d* prefrozen=1 multiplier=4 actualCall=1'){'ObservedNatural'}else{'NotExecuted, no frozen state forced'}}else{'NotApplicable'});Night='NotExecuted, actual validation scene isDay';PoolExhaustion='NotExecuted';actualSmallDoubleDamage='NotExecuted, no artificialsmallfact';optionalTravel='NotExecuted';effectScope='actualallocationreceipt, no pixel/cause parity claim';setup=$(if($Suite-eq 'Fume5'){'Free prerequisites and WallNut defenses, actual0/4 targets; Group1free7/1037/1023 policy probes plusPuff6row3;actualSource9/17/health required; real paidclientrecipes; free real equipment consumed through nativeSDL; no actor stat/timer/RNG writes; posttick HPdelta is not callback-order proof'}elseif($Suite-eq 'ThrowerReuse'){'Disclosed free prerequisites,3genuine WallNut defenses, natural-stat Bucket4 targets; group2natural-stat source0biters initial positions only; group3validationpaid28/1376/26 cost275; normal10base75/CD50 (not authoredAdventureDay150) andnatural54/55/201/202/52, pre-frozen4x optional; all tested actors paid through clientSDL and sourcecardcosts within initial500SUN'}else{'Existing Ordinary7 setup'});visualReview='PendingRootinspection'}|ConvertTo-Json -Depth 7|Set-Content -LiteralPath (Join-Path $runDir 'summary.json') -Encoding utf8
if($failure){Write-SmokeStatus ('FAIL Ordinary7: '+$failure+'; '+$runDir);exit 1}
Write-SmokeStatus ('PASS Ordinary7 commonSnapshots='+$common.Count+' frames='+$frames.Count+'; '+$runDir);exit 0
