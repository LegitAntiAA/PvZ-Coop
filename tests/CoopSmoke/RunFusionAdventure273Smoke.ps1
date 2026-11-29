#requires -Version 5.1
[CmdletBinding()]
param([string]$GameExe='', [string]$ArtifactsRoot='', [int]$TimeoutSeconds=240,[switch]$Victory,[switch]$DayResources,[switch]$SolarShots,[switch]$DayActors,[switch]$DayCombat,[switch]$GrassFamilies284,[switch]$Jackson291,[switch]$PoleActors,[switch]$Lesson4,[switch]$Lesson4Victory,[switch]$Lesson78,[switch]$Lesson1315,[switch]$Puff280,[switch]$Night10,[switch]$DayLimbs,[switch]$Adventure56,[switch]$FieldBiomes,[switch]$Eat41,[switch]$Three1055,[switch]$Spruce36,[switch]$Mutable1425,[switch]$Furnace41,[switch]$Source110,[switch]$Shulk112,[switch]$Npc4,[ValidateSet(0,1)][int]$Npc4Group=0,[ValidateSet(1024,8,1021)][int]$Eat41Plant=1024,[switch]$FunctionsOnly,[ValidateSet(800,1066)][int]$ClientWindowWidth=800)
function Assert-Npc4Peer([string]$Text,[string]$Role,[int]$Group){
 if($Group-notin @(0,1)-or $Role-notin @('host','client')){throw 'Npc4 bounded group/role invalid.'}
 if($Text-match 'SMOKE_FAIL|TRACE_EVIDENCE_INCOMPLETE|TRACE_QUEUE_OVERFLOW|snapshot[^\r\n]*reject'){throw 'Npc4 failed/incomplete evidence.'}
 $kinds=if($Group-eq 0){@(41,42)}else{@(38,39)};$identity=@();$allCoins=@()
 foreach($kind in $kinds){
  $setup=[regex]::Match($Text,('SMOKE_NPC4_SETUP role='+$Role+' group='+$Group+' kind='+$kind+' id=([1-9]\d*) token=([1-9]\d*) hp=([0-9.eE+-]+) max=(\d+) armorMax=0 mode=0 level=1 validation=0 freeFactory=1 paidAcquisition=0 HPWrites=0 clockWrites=0 RNGWrites=0'))
  if(!$setup.Success){throw ('Npc4 authored full-generation normal factory missing '+$kind)};$id=$setup.Groups[1].Value;$token=$setup.Groups[2].Value;$identity+=($id+':'+$token)
  $expected=@{41=200;42=300;38=3000;39=6000}[$kind];if([int]$setup.Groups[4].Value-ne $expected-or [single]$setup.Groups[3].Value-gt $expected){throw 'Npc4 exact source normal HP differs.'}
  $draw=[regex]::Match($Text,('SMOKE_NPC4_DRAW role='+$Role+' group='+$Group+' kind='+$kind+' id='+$id+' token='+$token+' alpha=(\d+) actualNativeDraw=1'));if(!$draw.Success-or [int]$draw.Groups[1].Value-le 8){throw 'Npc4 actual source actor Draw blank/missing.'}
  if($Group-eq 0){
   $coins=@([regex]::Matches($Text,('SMOKE_NPC4_REWARD role='+$Role+' kind='+$kind+' parent='+$id+' token='+$token+' coin=([1-9]\d*) value=1000 sourceItem=36 realCoin=1'))|ForEach-Object {$_.Groups[1].Value}|Select-Object -Unique)
   if($coins.Count-ne $(if($kind-eq 41){1}else{3})){throw 'Npc4 exact source diamond reward1/3 missing.'};$allCoins+=$coins
   if($kind-eq 41){$damage=[regex]::Match($Text,('SMOKE_NPC4_MONEY_DAMAGE role='+$Role+' kind=41 id='+$id+' token='+$token+' before=([0-9.eE+-]+) after=([0-9.eE+-]+) beforeDying=0 naturalSourcePea=1'));if(!$damage.Success-or [single]$damage.Groups[1].Value-le [single]$damage.Groups[2].Value){throw 'Npc4 Money actual incoming damage missing.'}}
   else{$age=[regex]::Match($Text,('SMOKE_NPC4_AGE role='+$Role+' kind=42 id='+$id+' token='+$token+' hp=([0-9.eE+-]+) age=(\d+) beforeDying=1 naturalClock=1'));if(!$age.Success-or [single]$age.Groups[1].Value-gt 300-or ($Role-eq 'host'-and [int]$age.Groups[2].Value-le 1500)){throw 'Npc4 Money natural15s latch missing.'}}
  }else{
   if($Text-notmatch ('SMOKE_NPC4_SHOT role='+$Role+' kind='+$kind+' target='+$id+' token='+$token+' projectile=[1-9]\d* source=175 from=1319 ghost='+$(if($Role-eq 'client'){1}else{0})+' naturalTimedShot=1')){throw 'Npc4 actual source175 live/ghost birth missing.'}
   $damage=[regex]::Match($Text,('SMOKE_NPC4_JALA_IMMUNE role='+$Role+' kind='+$kind+' id='+$id+' token='+$token+' before=([0-9.eE+-]+) after=([0-9.eE+-]+) source175Seen=1 isolatedEmitter=1319 jala=0'));if(!$damage.Success-or [single]$damage.Groups[1].Value-le [single]$damage.Groups[2].Value){throw 'Npc4 genuine isolated175 debit/Jala immunity missing.'}
   if($Text-notmatch ('SMOKE_NPC4_HEAD role='+$Role+' kind='+$kind+' id='+$id+' token='+$token+' hp=[0-9.eE+-]+ uniqueType=0 bodyStage=\d+ naturalDamage=1')){throw 'Npc4 real Iron head mutation missing.'}
   $contact=[regex]::Match($Text,('SMOKE_NPC4_CONTACT role='+$Role+' kind='+$kind+' target='+$id+' token='+$token+' plant=[1-9]\d* plantToken=[1-9]\d* hp=(\d+) max=(\d+) naturalContact=1'));if(!$contact.Success-or [int]$contact.Groups[1].Value-ge [int]$contact.Groups[2].Value){throw 'Npc4 actual contact plant health debit missing.'}
   $resource=if($kind-eq 38){8120}else{8121};if($Text-notmatch ('Fusion Day limb276 started epoch=\d+ kind='+$kind+' id='+$id+' token='+$token+' part=[^\r\n]*resource='+$resource+' system=[1-9]\d*[^\r\n]*role='+$Role+'\b')){throw 'Npc4 real reliable Iron head PS missing.'}
   if($Role-eq 'host'-and $Text-notmatch ('SMOKE_NPC4_CLEANUP role=host kind='+$kind+' id='+$id+' token='+$token+' sourceReason=2 DieNoLoot=1 naturalDeath=0 lifecycleOnly=1')){throw 'Npc4 explicit cleanup death scope missing.'}
  }
 }
 if(@($identity|Select-Object -Unique).Count-ne 2){throw 'Npc4 target generations overlap.'}
 if($Group-eq 0-and @($allCoins|Select-Object -Unique).Count-ne 4){throw 'Npc4 reward coin identities overlap.'}
 $source=if($Group-eq 0){11}else{54};$resource=if($Group-eq 0){9011}else{9014};$wire=if($Group-eq 0){24587}else{24630}
 $fx=@([regex]::Matches($Text,('SMOKE_NPC4_FX role='+$Role+' source='+$source+' resource='+$resource+' wire='+$wire+' system=([1-9]\d*) x=[0-9.eE+-]+ y=[0-9.eE+-]+ order=-?\d+ realAllocation=1'))|ForEach-Object {$_.Groups[1].Value}|Select-Object -Unique)
 if($fx.Count-ne 2){throw 'Npc4 exactly two real scoped reliable death FX allocations missing.'}
 $pause=[regex]::Match($Text,('SMOKE_NPC4_PAUSE role='+$Role+' group='+$Group+' hash=([0-9a-f]{8}) frozen=1 canonicalShared=1 snapshots=10 localTick=\d+'));if(!$pause.Success){throw 'Npc4 real canonical pause missing.'}
 if($Text-notmatch ('SMOKE_NPC4_COMPLETE role='+$Role+' group='+$Group+' mode=0 level=1 actualAdventureBoot=1 naturalMoneyAge='+$(if($Group-eq 0){1}else{0})+' ironHeadContact='+$Group+' iron54CleanupOnly='+$Group+' freeFactory=1 paidAcquisition=0 pauseResume=1 postCleanupSnapshots=8 HPWrites=0 clockWrites=0 RNGWrites=0')){throw 'Npc4 scoped retirement/resume completion missing.'}
 return (($identity-join ';')+';'+$pause.Groups[1].Value+';'+(($allCoins|Sort-Object)-join ','))
}

function Assert-Eat41Peer([string]$Text,[string]$Role){
 if($Text-match 'SMOKE_FAIL|TRACE_EVIDENCE_INCOMPLETE|TRACE_QUEUE_OVERFLOW|Fusion native Batch hypnotize kind=1024|snapshot[^\r\n]*reject'){throw 'Eat41 rejected/incomplete evidence.'}
 $setup=[regex]::Match($Text,('SMOKE_EAT41_SETUP role='+$Role+' mode=0 level=1 validation=0 plant=([1-9]\d*) token=([1-9]\d*) biter=([1-9]\d*) biterToken=([1-9]\d*) hp=([1-9]\d*) freeFactory=1 progressionUnearned=1 statWrites=0 clockWrites=0 RNGWrites=0'))
 if(!$setup.Success){throw 'Real authored Adventure boot and owned full-generation setup missing.'}
 $identity='plant='+$setup.Groups[1].Value+' token='+$setup.Groups[2].Value+' biter='+$setup.Groups[3].Value+' biterToken='+$setup.Groups[4].Value
 $debits=@([regex]::Matches($Text,('SMOKE_EAT41_DEBIT role='+$Role+' '+$identity+' before=(\d+) after=(\d+) sameGeneration=1 MC=0 alive=1')))
 if(@($debits|Where-Object {[int]$_.Groups[1].Value-gt [int]$_.Groups[2].Value-and [int]$_.Groups[2].Value-gt 0}).Count-lt 2){throw 'Two real positive plant health debits missing.'}
 $combat=[regex]::Match($Text,('SMOKE_EAT41_COMBAT role='+$Role+' '+$identity+' initialHP=(\d+) hp=(\d+) loss=(\d+) deltas=(\d+) NoEffect=1 MC=0 sameGeneration=1'))
 if(!$combat.Success-or [int]$combat.Groups[1].Value-ne [int]$setup.Groups[5].Value-or [int]$combat.Groups[2].Value-le 0-or [int]$combat.Groups[3].Value-ne ([int]$combat.Groups[1].Value-[int]$combat.Groups[2].Value)-or [int]$combat.Groups[4].Value-lt 2){throw 'Live same-generation NoEffect combat/debit total differs.'}
 if($Role-eq 'host'){$apply=@([regex]::Matches($Text,('SMOKE_EAT41_APPLY role=host '+$identity+' reaction=NoEffect result=ContinueBite damage=([1-9]\d*) mode=0 validation=0')));if($apply.Count-lt 3-or [int]$combat.Groups[3].Value-lt 3*[int]$apply[0].Groups[1].Value){throw 'Actual ApplyNoEffect three-bite production markers missing.'}}
 $pause=[regex]::Match($Text,('SMOKE_EAT41_PAUSE role='+$Role+' state=([^\s]+) tick=\d+ frozen=1 canonicalShared=1'));if(!$pause.Success){throw 'Real pause freeze missing.'}
 if($Text-notmatch ('SMOKE_EAT41_COMPLETE role='+$Role+' mode=0 level=1 actualAdventureBoot=1 freeProbe=1024 naturalBite=1 pauseResume=1 statWrites=0 clockWrites=0 RNGWrites=0')){throw 'Eat41 completion missing.'}
 return (($setup.Groups[1..4].Value-join ':')+';'+$pause.Groups[1].Value)
}


function Assert-Passive3Peer([string]$Text,[string]$Role,[int]$Kind){
 if($Kind-notin @(8,1021)){throw 'Unsupported explicit Passive3 kind.'}
 if($Text-match 'SMOKE_FAIL|TRACE_EVIDENCE_INCOMPLETE|TRACE_QUEUE_OVERFLOW|snapshot[^\r\n]*reject'){throw 'Passive3 rejected/incomplete evidence.'}
 $setup=[regex]::Match($Text,('SMOKE_PASSIVE3_SETUP role='+$Role+' kind='+$Kind+' mode=0 level=1 validation=0 plant=([1-9]\d*) token=([1-9]\d*) biter=([1-9]\d*) biterToken=([1-9]\d*) hp=([1-9]\d*) freeFactory=1 progressionUnearned=1 paidAcquisition=0 statWrites=0 clockWrites=0 RNGWrites=0 biterHP=([1-9]\d*)'))
 if(!$setup.Success){throw 'Passive3 actual mode0 free setup missing.'}
 $expectedHP=if($Kind-eq 1021){2000}else{300};if([int]$setup.Groups[5].Value-ne $expectedHP){throw 'Passive3 normal source HP differs.'}
 $identity='plant='+$setup.Groups[1].Value+' token='+$setup.Groups[2].Value+' biter='+$setup.Groups[3].Value+' biterToken='+$setup.Groups[4].Value
 $draw=[regex]::Match($Text,('SMOKE_PASSIVE3_DRAW role='+$Role+' kind='+$Kind+' plant='+$setup.Groups[1].Value+' token='+$setup.Groups[2].Value+' alpha=(\d+) actualNativeDraw=1'))
 if(!$draw.Success-or [int]$draw.Groups[1].Value-lt 16){throw 'Passive3 actual same-generation source draw missing/blank.'}
 $pause=[regex]::Match($Text,('SMOKE_PASSIVE3_PAUSE role='+$Role+' kind='+$Kind+' state=([^\s]+) tick=\d+ frozen=1 canonicalShared=1'));if(!$pause.Success){throw 'Passive3 actual precontact pause missing.'}
 $combat=[regex]::Match($Text,('SMOKE_PASSIVE3_COMBAT role='+$Role+' kind='+$Kind+' '+$identity+' initialHP=(\d+) hp=(\d+) loss=(\d+) deltas=(\d+) MC=(0|1) plantRetired=(0|1) biterHP=([1-9]\d*) sameGeneration=1 state=([^\s]+)'))
 if(!$combat.Success-or [int]$combat.Groups[1].Value-ne $expectedHP-or $combat.Groups[7].Value-ne $setup.Groups[6].Value){throw 'Passive3 actual same-generation combat missing.'}
 $pauseExpected=($setup.Groups[1..2].Value-join ':')+':'+$expectedHP+':'+($setup.Groups[3..4].Value-join ':')+':'+$setup.Groups[6].Value+':0'
 $combatExpected=($setup.Groups[1..2].Value-join ':')+':'+$combat.Groups[2].Value+':'+($setup.Groups[3..4].Value-join ':')+':'+$setup.Groups[6].Value+':'+$combat.Groups[5].Value
 if($pause.Groups[1].Value-ne $pauseExpected-or $combat.Groups[8].Value-ne $combatExpected){throw 'Passive3 pause/combat canonical fields differ from owned generations.'}
 if($Kind-eq 8){
  if([int]$combat.Groups[2].Value-ne 0-or $combat.Groups[5].Value-ne '1'-or $combat.Groups[6].Value-ne '1'){throw 'Passive3 Hypno must retire plant and retain live friendly biter.'}
  if($Role-eq 'host'-and $Text-notmatch ('SMOKE_EAT41_APPLY role=host '+$identity+' reaction=MindControlDie result=ActorsRetired control=0 plantDieReason=0 MC=1 mode=0 validation=0')){throw 'Actual ordered MC/PlantDie reason0 marker missing.'}
 }else{
  $debits=@([regex]::Matches($Text,('SMOKE_PASSIVE3_DEBIT role='+$Role+' kind='+$Kind+' '+$identity+' before=(\d+) after=(\d+) sameGeneration=1 MC=0 alive=1')))
  if(@($debits|Where-Object {[int]$_.Groups[1].Value-gt [int]$_.Groups[2].Value-and [int]$_.Groups[2].Value-gt 0}).Count-lt 2){throw 'Passive3 two natural positive health debits missing.'}
  $last=$expectedHP;$sum=0;foreach($debit in $debits){$before=[int]$debit.Groups[1].Value;$after=[int]$debit.Groups[2].Value;if($before-ne $last-or $after-ge $before-or $after-le 0){throw 'Passive3 health debits are not a continuous positive chain.'};$sum+=$before-$after;$last=$after}
  if($last-ne [int]$combat.Groups[2].Value-or $sum-ne [int]$combat.Groups[3].Value){throw 'Passive3 debit sum differs from actual combat.'}
  if([int]$combat.Groups[2].Value-le 0-or [int]$combat.Groups[3].Value-ne ($expectedHP-[int]$combat.Groups[2].Value)-or [int]$combat.Groups[4].Value-lt 2-or $combat.Groups[5].Value-ne '0'-or $combat.Groups[6].Value-ne '0'){throw 'Passive3 NoEffect health/generation/MC differs.'}
  if($Role-eq 'host'){$apply=@([regex]::Matches($Text,('SMOKE_EAT41_APPLY role=host '+$identity+' reaction=NoEffect result=ContinueBite damage=([1-9]\d*) mode=0 validation=0')));if($apply.Count-lt 2-or [int]$combat.Groups[3].Value-lt 2*[int]$apply[0].Groups[1].Value){throw 'Passive3 actual NoEffect damage markers missing.'}}
 }
 if($Text-notmatch ('SMOKE_PASSIVE3_COMPLETE role='+$Role+' kind='+$Kind+' mode=0 level=1 actualAdventureBoot=1 freeFactory=1 paidAcquisition=0 naturalBite=1 pauseResume=1 statWrites=0 clockWrites=0 RNGWrites=0')){throw 'Passive3 completion missing.'}
 return (($setup.Groups[1..4].Value-join ':')+';'+$pause.Groups[1].Value+';'+$combat.Groups[8].Value)
}

function Assert-Three1055Peer([string]$Text,[string]$Role){
 if($Text-match 'SMOKE_FAIL|TRACE_EVIDENCE_INCOMPLETE|TRACE_QUEUE_OVERFLOW|snapshot[^\r\n]*reject'){throw 'Three1055 failed or incomplete native evidence.'}
 $setup=[regex]::Match($Text,('SMOKE_THREE1055_SETUP role='+$Role+' pea=([1-9]\d*) peaToken=([1-9]\d*) torch=([1-9]\d*) torchToken=([1-9]\d*) enemy=([1-9]\d*) enemyToken=([1-9]\d*) mode=0 level=1 validation=0 freeFactory=1 paidAcquisition=0 statWrites=0 clockWrites=0 RNGWrites=0'))
 if(!$setup.Success){throw 'Three1055 genuine authored boot/free-factory generation proof missing.'}
 if($Role-eq 'host'-and $Text-notmatch 'SMOKE_THREE1055_INCOMING role=host id=[1-9]\d* kind=0 damage=20 source=1 from=0 way=0 naturalTimedShot=1'){throw 'Three1055 actual natural source pea missing.'}
 $children=@([regex]::Matches($Text,('SMOKE_THREE1055_CHILD role='+$Role+' phase=(0|3|4) id=([1-9]\d*) localUID=([1-9]\d*) torch=([1-9]\d*) torchToken=([1-9]\d*) source=1 from=-1 way=(0|2) base=0 anchor=0 damage=40 fire=1 age=(\d+) alpha=(\d+) row=([1-3]) actualNativeDraw=1')))
 if($children.Count-ne 3){throw 'Three1055 requires exactly three real rendered source children.'}
 $ids=@();$local=@();foreach($phase in @(0,3,4)){
  $row=@($children|Where-Object {[int]$_.Groups[1].Value-eq $phase});if($row.Count-ne 1){throw 'Three1055 phase missing or duplicated.'};$row=$row[0]
  if($row.Groups[4].Value-ne $setup.Groups[3].Value-or $row.Groups[5].Value-ne $setup.Groups[4].Value-or [int]$row.Groups[6].Value-ne $(if($phase-eq 0){0}else{2})-or [int]$row.Groups[8].Value-le 8-or [int]$row.Groups[9].Value-ne $(if($phase-eq 0){2}elseif($phase-eq 3){1}else{3})){throw 'Three1055 source way/stamp/native draw differs.'}
  $ids+=$row.Groups[2].Value;$local+=$row.Groups[3].Value
 }
 if(@($ids|Select-Object -Unique).Count-ne 3-or @($local|Select-Object -Unique).Count-ne 3){throw 'Three1055 child generation identity duplicated.'}
 $identity=$ids-join '_';$pause=[regex]::Match($Text,('SMOKE_THREE1055_PAUSE role='+$Role+' ids='+$identity+' state=('+ $identity +':\d+:\d+:\d+) tick=\d+ frozen=1 hydrated=1'))
 if(!$pause.Success){throw 'Three1055 real shared pause/hydration/clock proof missing.'}
 if($Text-notmatch ('SMOKE_THREE1055_COMPLETE role='+$Role+' ids='+$identity+' sourceChildren=3 naturalTimedShot=1 realTorchCollision=1 actualAdventureBoot=1 freeFactory=1 paidAcquisition=0 pauseResume=1 postCleanupSnapshots=8 statWrites=0 clockWrites=0 RNGWrites=0')){throw 'Three1055 owned cleanup/resume completion missing.'}
 return (($setup.Groups[1..6].Value-join ':')+';'+$identity+';'+$pause.Groups[1].Value)
}

function Assert-Spruce36Peer([string]$Text,[string]$Role){
 if($Role-notin @('host','client')){throw 'Spruce36 unknown role.'}
 if($Text-match 'SMOKE_FAIL|TRACE_EVIDENCE_INCOMPLETE|TRACE_QUEUE_OVERFLOW|snapshot[^\r\n]*reject'){throw 'Spruce36 failed or incomplete native evidence.'}
 $setup=[regex]::Match($Text,('SMOKE_SPRUCE36_SETUP role='+$Role+' plant=([1-9]\d*) token=([1-9]\d*) first=([1-9]\d*) firstToken=([1-9]\d*) second=([1-9]\d*) secondToken=([1-9]\d*) third=([1-9]\d*) thirdToken=([1-9]\d*) mode=0 level=1 validation=0 maxHP=270 freeFactory=1 paidAcquisition=0 statWrites=0 clockWrites=0 RNGWrites=0'))
 if(!$setup.Success){throw 'Spruce36 authored mode0/full-generation normal setup missing.'}
 $plant=$setup.Groups[1].Value;$token=$setup.Groups[2].Value
 $targetIDs=@($setup.Groups[3].Value,$setup.Groups[5].Value,$setup.Groups[7].Value)
 $tokens=@($setup.Groups[4].Value,$setup.Groups[6].Value,$setup.Groups[8].Value)
 if(@($targetIDs|Select-Object -Unique).Count-ne 3){throw 'Spruce36 target references are not distinct.'}
 $draw=[regex]::Match($Text,('SMOKE_SPRUCE36_PLANT_DRAW role='+$Role+' plant='+$plant+' token='+$token+' alpha=(\d+) actualNativeDraw=1'))
 if(!$draw.Success-or [int]$draw.Groups[1].Value-le 8){throw 'Spruce36 actual plant Draw missing/blank.'}
 $shots=@([regex]::Matches($Text,('SMOKE_SPRUCE36_SHOT role='+$Role+' projectile=([1-9]\d*) localUID=([1-9]\d*) kind=127 source=1 from=36 way=0 damage=20 fire=0 row=2 ghost=([01]) age=(\d+) alpha=(\d+) actualNativeDraw=1 naturalTimedShot=1')))
 if([regex]::Matches($Text,'SMOKE_SPRUCE36_SHOT role='+$Role+'\b').Count-ne 1-or $shots.Count-ne 1-or $shots[0].Groups[3].Value-ne $(if($Role-eq 'host'){'0'}else{'1'})-or [int]$shots[0].Groups[5].Value-le 8){throw 'Spruce36 first natural source127 live/ghost Draw or metadata missing.'}
 $shot=$shots[0].Groups[1].Value;$localUID=$shots[0].Groups[2].Value
 $identity='projectile='+$shot+' first='+$targetIDs[0]+' firstToken='+$tokens[0]+' hp1=250 second='+$targetIDs[1]+' secondToken='+$tokens[1]+' hp2=250 third='+$targetIDs[2]+' thirdToken='+$tokens[2]+' hp3=270'
 if($Text-notmatch ('SMOKE_SPRUCE36_COMBAT role='+$Role+' '+$identity+' sameGenerations=1 sourceKind=0 shotGone=1')){throw 'Spruce36 exact same-generation HP250/250/270 or retirement missing.'}
 $state=$shot+':'+$targetIDs[0]+':'+$tokens[0]+':250:'+ $targetIDs[1]+':'+$tokens[1]+':250:'+ $targetIDs[2]+':'+$tokens[2]+':270'
 if($Text-notmatch ('SMOKE_SPRUCE36_PAUSE role='+$Role+' state='+$state+' clock=\S+ tick=\d+ frozen=1 snapshots=10')){throw 'Spruce36 real pause/hydration/clock freeze missing.'}
 if($Role-eq 'host'){
  $hits=@([regex]::Matches($Text,'SMOKE_SPRUCE36_IMPACT role=host projectile=([1-9]\d*) projectileUID=([1-9]\d*) target=([1-9]\d*) token=([1-9]\d*) type=(\d+) raw=(\d+) report=(\d+) accepted=(\d+) before=([0-9.]+) after=([0-9.]+) sameGeneration=1 actualDamageCall=1'))
  if([regex]::Matches($Text,'SMOKE_SPRUCE36_IMPACT role=host\b').Count-ne 2-or $hits.Count-ne 2){throw 'Spruce36 must have exactly two genuine accepted damage calls.'}
  for($i=0;$i-lt 2;$i++){$h=$hits[$i];if($h.Groups[1].Value-ne $shot-or $h.Groups[2].Value-ne $localUID-or $h.Groups[3].Value-ne $targetIDs[$i]-or $h.Groups[4].Value-ne $tokens[$i]-or [int]$h.Groups[5].Value-ne 4-or [int]$h.Groups[6].Value-ne 20-or [int]$h.Groups[7].Value-ne 36-or [int]$h.Groups[8].Value-ne ($i+1)-or [double]$h.Groups[9].Value-ne 270-or [double]$h.Groups[10].Value-ne 250){throw 'Spruce36 accepted hit order/type/raw/HP/generation differs.'}}
  $retire=@([regex]::Matches($Text,('SMOKE_SPRUCE36_RETIRE role=host projectile='+$shot+' projectileUID='+$localUID+' accepted=2 cap=2 actualDie=1 gone=1')))
  if($retire.Count-ne 1-or $retire[0].Index-le $hits[1].Index){throw 'Spruce36 actual cap2 Die/retirement missing or before second hit.'}
 }
 if($Text-notmatch ('SMOKE_SPRUCE36_COMPLETE role='+$Role+' projectile='+$shot+' mode=0 level=1 naturalTimedShot=1 liveDrawBoth=1 pauseResume=1 ownedCleanup=1 postCleanupSnapshots=8 freeFactory=1 paidAcquisition=0 statWrites=0 clockWrites=0 RNGWrites=0')){throw 'Spruce36 owned cleanup/resume completion missing.'}
 return (($setup.Groups[1..8].Value-join ':')+';'+$state)
}

function Assert-Mutable1425Peer([string]$Text,[string]$Role){
 if($Text-match 'SMOKE_FAIL|TRACE_EVIDENCE_INCOMPLETE|TRACE_QUEUE_OVERFLOW|snapshot[^\r\n]*reject'){throw 'Mutable1425 rejected or incomplete native evidence.'}
 $setup=[regex]::Match($Text,('SMOKE_MUTABLE1425_SETUP role='+$Role+' plant=([1-9]\d*) token=([1-9]\d*) far=([1-9]\d*) farToken=([1-9]\d*) owner=255 parents=0,9 mode=0 level=1 validation=0 actualRecipe=0\+9 freeWorld=1 paidAcquisition=0 statWrites=0 clockWrites=0 RNGWrites=0'))
 if(!$setup.Success){throw 'Mutable1425 authored-world genuine0+9 provenance missing.'}
 $id=$setup.Groups[1].Value;$token=$setup.Groups[2].Value;$hashes=@();$states=@()
 foreach($phase in @('mutable1425_growing','mutable1425_fear')){
  $st=[regex]::Match($Text,('SMOKE_MUTABLE1425_STATE role='+$Role+' phase='+$phase+' plant='+$id+' token='+$token+' damage=(\d+) self4=([0-9.eE+-]+) adder=([0-9.eE+-]+) attributeSpeed=([0-9.eE+-]+) damage54=([0-9.eE+-]+) shootSpeed=([0-9.eE+-]+) hash=([0-9a-f]{8}) localClock=[0-9a-f]{8} canonicalShared=1 paused=1'))
  if(!$st.Success){throw ('Mutable1425 paused canonical state missing: '+$phase)};$hashes+=$st.Groups[7].Value;$states+=$st
  $draw=[regex]::Match($Text,('SMOKE_MUTABLE1425_DRAW role='+$Role+' plant='+$id+' token='+$token+' phase='+$phase+' alpha=(\d+) actualNativeDraw=1'));if(!$draw.Success-or [int]$draw.Groups[1].Value-le 8){throw 'Mutable1425 source native Draw missing/blank.'}
 }
 if([int]$states[0].Groups[1].Value-lt 23-or [single]$states[0].Groups[2].Value-le 0-or [single]$states[0].Groups[5].Value-le 0){throw 'Mutable1425 actualSelf4/Self54 natural growth missing.'}
 if([single]$states[1].Groups[2].Value-ne 0-or [single]$states[1].Groups[3].Value-ne 0-or [single]$states[1].Groups[4].Value-ge 1-or [single]$states[1].Groups[5].Value-lt [single]$states[0].Groups[5].Value-or [int]$states[1].Groups[1].Value-lt [int]$states[0].Groups[1].Value){throw 'Mutable1425 fear did not clear ONLYSelf4/retainSelf54.'}
 $shots=@([regex]::Matches($Text,('SMOKE_MUTABLE1425_SHOT role='+$Role+' plant='+$id+' token='+$token+' projectile=([1-9]\d*) damage=(\d+) self4=[0-9.eE+-]+ damage54=[0-9.eE+-]+ ghost=([01]) natural=1 capturedAtBirth=1')))
 if($shots.Count-lt $(if($Role-eq 'host'){3}else{1})){throw 'Mutable1425 actual natural live/ghost projectile receipts missing.'}
 if(@($shots|Where-Object {[int]$_.Groups[2].Value-le 20-or [int]$_.Groups[3].Value-ne $(if($Role-eq 'host'){0}else{1})}).Count){throw 'Mutable1425 captured damage/origin ghost metadata differs.'}
 if($Role-eq 'host'-and @($shots|ForEach-Object {$_.Groups[2].Value}|Select-Object -Unique).Count-lt 3){throw 'Mutable1425 three increasing captured damage values missing.'}
 if($Text-notmatch ('SMOKE_MUTABLE1425_RESUME_OBSERVED role='+$Role+' samples=[1-9]\d* actualUnpaused=1')){throw 'Mutable1425 this peer never actually observed resume before near/re-pause.'}
 if($Text-notmatch ('SMOKE_MUTABLE1425_COMPLETE role='+$Role+' plant='+$id+' token='+$token+' naturalShots=[1-9]\d* maxCapturedDamage=\d+ actualRecipe=0\+9 freeWorld=1 paidAcquisition=0 fearSelf4Reset=1 damage54Retained=1 actualDrawBoth=1 pauseResume=1 cleanupSnapshots=8 statWrites=0 clockWrites=0 RNGWrites=0')){throw 'Mutable1425 cleanup/resume completion missing.'}
 return (($setup.Groups[1..4].Value-join ':')+';'+($hashes-join ':'))
}

function Assert-Furnace41Peer([string]$Text,[string]$Role){
 if($Text-match 'SMOKE_FAIL|TRACE_EVIDENCE_INCOMPLETE|TRACE_QUEUE_OVERFLOW|snapshot[^\r\n]*reject|Fusion Furnace41 refused'){throw 'Furnace41 refused or incomplete native evidence.'}
 $setup=[regex]::Match($Text,('SMOKE_FURNACE41_SETUP role='+$Role+' base=([1-9]\d*) baseToken=([1-9]\d*) ingredient=([1-9]\d*) ingredientToken=([1-9]\d*) raw=([1-9]\d*) rawToken=([1-9]\d*) sameCell=2,2 factoryWorld=1 ownerWrites=0 HPWrites=0 clockWrites=0 RNGWrites=0'));if(!$setup.Success){throw 'Furnace41 actual two samecell generations missing.'}
 $hashes=@();foreach($phase in @('furnace41_matrix','furnace41_setup')){$pause=[regex]::Match($Text,('SMOKE_FURNACE41_PAUSE role='+$Role+' phase='+$phase+' hash=([0-9a-f]{8}) localTick=\d+ canonicalShared=1 frozen=1'));if(!$pause.Success){throw 'Furnace41 actual paused canonical clocks missing.'};$hashes+=$pause.Groups[1].Value}
 $matrixIds=@();foreach($kind in @(35,1223,1224,1225,1226,1265,1480,1481,1482,1483)){$draw=[regex]::Match($Text,('SMOKE_FURNACE41_DRAW role='+$Role+' kind='+$kind+' id=([1-9]\d*) token=([1-9]\d*) alpha=(\d+) actualNativeDraw=1'));if(!$draw.Success-or [int]$draw.Groups[3].Value-le 8){throw ('Furnace41 actual model missing/blank kind='+$kind)};$matrixIds+=$draw.Groups[1].Value}
 if(@($matrixIds|Select-Object -Unique).Count-ne 10){throw 'Furnace41 model matrix did not contain10 distinct real actors.'}
 $mix=[regex]::Match($Text,('SMOKE_FURNACE41_MIX role='+$Role+' base='+$setup.Groups[1].Value+' baseToken='+$setup.Groups[2].Value+' ingredient='+$setup.Groups[3].Value+' ingredientToken='+$setup.Groups[4].Value+' child=([1-9]\d*) token=([1-9]\d*) owner=255 parents=none fuel=42 consumed=36 awardActive=1 nativeElapsed=(\d+) birthNativeTick=(\d+) actualAutoAttribute=1 freeWorld=1 paidAcquisition=0'));if(!$mix.Success){throw 'Furnace41 genuine automatic1223/fuel42/noancestry proof missing.'}
 $id=$mix.Groups[1].Value;$token=$mix.Groups[2].Value
 if($Role-eq 'client'-and [regex]::Matches($Text,('SMOKE_FURNACE41_PICK role=client child='+$id+' token='+$token+' x=-?\d+ y=-?\d+ exactHit=1 SDL=1')).Count-lt 2){throw 'Furnace41 two exact-generation tool hit-tests and real SDL pickup clicks missing.'}
 if($Role-eq 'host'-and ([int]$mix.Groups[3].Value-lt 298-or [int]$mix.Groups[3].Value-gt 303)){throw 'Furnace41 source3seconds timing differs.'}
 $sun=@([regex]::Matches($Text,('SMOKE_FURNACE41_SUN role='+$Role+' child='+$id+' token='+$token+' coin=([1-9]\d*) value=5 sourceItem=13 isolatedProducer=1 canonicalCoin=1 localTick=\d+')));if(@($sun|ForEach-Object {$_.Groups[1].Value}|Select-Object -Unique).Count-lt 2){throw 'Furnace41 two real canonical sourceSun coins missing.'}
 if($Role-eq 'host'){
  $receipts=@([regex]::Matches($Text,('Fusion native Producer sourceSun plant='+$id+' kind=1223 coin=([1-9]\d*) item=13 value=5 tick=(\d+)')))
  if($receipts.Count-lt 2){throw 'Furnace41 actual immediate+timed factory receipts missing.'};$birthDelta=[int]$mix.Groups[4].Value-[int]$receipts[0].Groups[2].Value;if($birthDelta-lt 0-or $birthDelta-gt 1){throw 'Furnace41 firstSun was not emitted immediately at genuine mix birth.'};$spacing=[int]$receipts[1].Groups[2].Value-[int]$receipts[0].Groups[2].Value;if($spacing-lt 99-or $spacing-gt 102){throw 'Furnace41 actual1second award spacing differs.'}
  $observed=@($sun|ForEach-Object {$_.Groups[1].Value});if($receipts[0].Groups[1].Value-notin $observed-or $receipts[1].Groups[1].Value-notin $observed){throw 'Furnace41 factory receipts did not become genuine canonical coins.'}
 }
 if($Text-notmatch ('SMOKE_FURNACE41_RAW role='+$Role+' id='+$setup.Groups[5].Value+' token='+$setup.Groups[6].Value+' fuel=59 initial=60 consumed=-1 awardActive=0 naturalAttribute=1 fullRevert=NotExecuted')){throw 'Furnace41 raw60to59 natural fuel callback missing.'}
 if($Text-notmatch ('SMOKE_FURNACE41_HELD role='+$Role+' child='+$id+' token='+$token+' fuel=\d+ coinCount=\d+ sameGeneration=1 SDL=1')){throw 'Furnace41 genuine native glove hold missing.'}
 $held=[regex]::Match($Text,('SMOKE_FURNACE41_HELD_ADVANCE role='+$Role+' child='+$id+' token='+$token+' fuelBefore=(\d+) fuelAfter=(\d+) newCoins=(\d+) actualClockContinues=1'));if(!$held.Success-or [int]$held.Groups[1].Value-le [int]$held.Groups[2].Value-or [int]$held.Groups[3].Value-lt 2){throw 'Furnace41 actual held callback/award continuation missing.'}
 if($Text-notmatch ('SMOKE_FURNACE41_MOVE role='+$Role+' child='+$id+' token='+$token+' col=4 row=2 sameGeneration=1 owner=255 parents=none awardActive=1 SDL=1')){throw 'Furnace41 genuine same-instance drop missing.'}
 if($Text-notmatch ('SMOKE_FURNACE41_HELD_RETIRED role='+$Role+' child='+$id+' token='+$token+' explicitFixtureDie255=1 staleHold=0 staleGeneration=0')){throw 'Furnace41 held removal/lease retirement missing.'}
 if($Text-notmatch ('SMOKE_FURNACE41_COMPLETE role='+$Role+' child='+$id+' token='+$token+' models=10 actualMix=35\+36 auto1223=1 fuel42=1 immediateSun13=1 timedSun13=1 realGloveHoldDrop=1 heldClockContinues=1 heldDestruction=fixtureDie255 raw60to59=1 fullFuelRevert=NotExecuted staleFNS=0 postCleanupSnapshots=8 paidAcquisition=0 HPWrites=0 clockWrites=0 RNGWrites=0')){throw 'Furnace41 bounded cleanup completion missing.'}
 return (($setup.Groups[1..6].Value-join ':')+';'+($mix.Groups[1..2].Value-join ':')+';'+($hashes-join ':'))
}

function Assert-Source110Peer([string]$Text,[string]$Role){
 if($Text-match 'SMOKE_FAIL|TRACE_EVIDENCE_INCOMPLETE|TRACE_QUEUE_OVERFLOW|snapshot[^\r\n]*reject'){throw 'Source110 failed or incomplete evidence.'}
 $kinds=@(1001,1030,1090,1106,1008,1108,1320,1321);$payload=@(1,0,0,15,1,1,175,175);$parents=@('0,2','0,0','1030,0','1032,10','1001,0','1008,0','1319,0','1320,0');$minimum=@(1,2,3,4,2,3,2,3);$setups=@();$ids=@();$replacements=@{}
 for($i=0;$i-lt 8;$i++){
  $kind=$kinds[$i];$split=$i-in @(2,5,7);$tap=$i-ge 4
  $setup=[regex]::Match($Text,('SMOKE_SOURCE110_SETUP role='+$Role+' index='+$i+' kind='+$kind+' id=([1-9]\d*) token=([1-9]\d*) front=([1-9]\d*) frontToken=([1-9]\d*) rear=(\d+) rearToken=(\d+) owner=0 parents='+$parents[$i]+' payload='+$payload[$i]+' damage=([1-9]\d*) tap='+[int]$tap+' actualRecipe=1 paidAcquisition=0 freeWorld=1 sameLocalUID=[1-9]\d*'))
  if(!$setup.Success){throw ('Source110 real recipe/gen/provenance setup missing index='+$i)};$setups+=$setup;$id=$setup.Groups[1].Value;$token=$setup.Groups[2].Value;$ids+=($setup.Groups[1..6].Value-join ':')
  if($split-and ([int]$setup.Groups[5].Value-le 0-or [int]$setup.Groups[6].Value-le 0)){throw 'Source110 split rear target identity missing.'}
  $draw=[regex]::Match($Text,('SMOKE_SOURCE110_DRAW role='+$Role+' index='+$i+' kind='+$kind+' id='+$id+' token='+$token+' alpha=(\d+) actualNativeDraw=1'));if(!$draw.Success-or [int]$draw.Groups[1].Value-le 8){throw 'Source110 real plant Draw missing.'}
  $draw=[regex]::Match($Text,('SMOKE_SOURCE110_PROJECTILE_DRAW role='+$Role+' index='+$i+' kind='+$kind+' projectile=[1-9]\d* alpha=(\d+) actualNativeDraw=1'));if(!$draw.Success-or [int]$draw.Groups[1].Value-le 2){throw 'Source110 real live/ghost projectile Draw missing.'}
  $shots=@([regex]::Matches($Text,('SMOKE_SOURCE110_SHOT role='+$Role+' index='+$i+' kind='+$kind+' actor='+$id+' token='+$token+' projectile=([1-9]\d*) payload='+$payload[$i]+' damage='+$setup.Groups[7].Value+' report=(-?\d+) way=(\d+) phase=(\d+) ghost='+$(if($Role-eq 'host'){0}else{1})+' natural=1')))
  if(@($shots|ForEach-Object {$_.Groups[1].Value}|Select-Object -Unique).Count-lt $(if($Role-eq 'host'){$minimum[$i]}else{1})){throw ('Source110 actual emitted projectile coverage missing kind='+$kind)}
  $front=$false;$rear=$false;foreach($q in $shots){$phase=[int]$q.Groups[4].Value;$back=$phase-in @(1,2);$report=if($kind-eq 1090-and $back){-1}elseif($kind-eq 1321-and !$back){-1}else{$kind};if([int]$q.Groups[2].Value-ne $report-or [int]$q.Groups[3].Value-ne $(if($phase-eq 1){7}else{0})){throw 'Source110 captured report/way tuple differs.'};if($back){$rear=$true}else{$front=$true}}
  if(!$front-or ($split-and !$rear)){throw 'Source110 genuine front/rear emission missing.'}
  foreach($side in $(if($split){@('front','rear')}else{@('front')})){$target=if($side-eq 'front'){$setup.Groups[3].Value}else{$setup.Groups[5].Value};$tok=if($side-eq 'front'){$setup.Groups[4].Value}else{$setup.Groups[6].Value};$debits=@([regex]::Matches($Text,('SMOKE_SOURCE110_DEBIT role='+$Role+' index='+$i+' kind='+$kind+' target='+$target+' token='+$tok+' side='+$side+' before=(\d+) after=(\d+) natural=1 isolatedEmitter=1')));if(@($debits|Where-Object {[int]$_.Groups[1].Value-gt [int]$_.Groups[2].Value}).Count-lt 1){throw 'Source110 actual isolated natural health debit missing.'}}
  if($Text-notmatch ('SMOKE_SOURCE110_CASE_COMPLETE role='+$Role+' index='+$i+' kind='+$kind+' actualRecipe=1 naturalDamage=1 paidAcquisition=0')){throw 'Source110 case cleanup completion missing.'}
  if($tap){
   foreach($purpose in @('early','ready')){if($Role-eq 'client'){$act=[regex]::Match($Text,('SMOKE_SOURCE110_ACTIVATE role=client index='+$i+' kind='+$kind+' id='+$id+' token='+$token+' purpose='+$purpose+' remaining=([0-9.eE+-]+) owner=0 sender=1 exactNativeHit=1 SDL=1'));if(!$act.Success-or ($purpose-eq 'early'-and [single]$act.Groups[1].Value-le 1)-or ($purpose-eq 'ready'-and [single]$act.Groups[1].Value-ne 0)){throw 'Source110 real early/ready cross-owner SDL activation missing.'}}}
   if($Role-eq 'client'-and $Text-notmatch ('SMOKE_SOURCE110_BADTOKEN role=client index='+$i+' id='+$id+' wrong=[1-9]\d* actual='+$token+' realSubmit=1')){throw 'Source110 actual invalid generation submission missing.'}
   $clockStart=[regex]::Match($Text,('SMOKE_SOURCE110_CLOCK_START role='+$Role+' index='+$i+' id='+$id+' token='+$token+' remaining=([0-9.eE+-]+) last=([0-9.eE+-]+) maximum=-1 nativeTick=\d+'));if(!$clockStart.Success-or [single]$clockStart.Groups[1].Value-le 1-or [single]$clockStart.Groups[1].Value-gt 15-or [single]$clockStart.Groups[2].Value-lt 0-or [single]$clockStart.Groups[2].Value-gt 15-or [single]::IsNaN([single]$clockStart.Groups[2].Value)-or [single]::IsInfinity([single]$clockStart.Groups[2].Value)){throw 'Source110 actual initialized floatclock observation missing.'}
   $clock=[regex]::Match($Text,('SMOKE_SOURCE110_CLOCK_READY role='+$Role+' index='+$i+' id='+$id+' token='+$token+' remaining=0 elapsedNative=(\d+) start=([0-9.eE+-]+) source15=1'));if(!$clock.Success-or [single]$clock.Groups[2].Value-ne [single]$clockStart.Groups[1].Value){throw 'Source110 natural15s clock readiness missing.'};if($Role-eq 'host'-and [Math]::Abs([single]$clock.Groups[1].Value-[single]$clock.Groups[2].Value*100)-gt 4){throw 'Source110 actual native-clock cadence differs.'}
   $next=@{4=1108;5=1017;6=1321;7=1322}[$i];$repl=[regex]::Match($Text,('SMOKE_SOURCE110_REPLACED role='+$Role+' index='+$i+' oldKind='+$kind+' old='+$id+' oldToken='+$token+' childKind='+$next+' child=([1-9]\d*) token=([1-9]\d*) owner=0 actorSlot=1 parents='+$kind+',0 freshUID=1 sunUnspent=1 packetUsesUnchanged=1 moneyUnspent=1'));if(!$repl.Success-or $repl.Groups[1].Value-eq $id-or $repl.Groups[2].Value-eq $token){throw 'Source110 successful freePea replacement/owner/provenance differs.'};$replacements[$i]=$repl
   if($Role-eq 'host'){$actual=@([regex]::Matches($Text,('Fusion FreePea41 tap old='+$id+' token='+$token+' child='+$repl.Groups[1].Value+' token='+$repl.Groups[2].Value+' kind='+$next+' attributeRemaining=[-0-9.eE+]+ nativeCooldown=\d+ sun=\d+ coins=\d+ slot=1')));if($actual.Count-ne 1){throw 'Source110 unique actual source virtualPea transaction receipt missing.'}}
  }
 }
 $door=$setups[7].Groups[5].Value;$doorToken=$setups[7].Groups[6].Value
 $birth=[regex]::Match($Text,('SMOKE_SOURCE110_DOOR_SETUP role='+$Role+' index=7 target='+$door+' token='+$doorToken+' kind=8 body=([1-9]\d*) shield=([1-9]\d*) physicalDoor=1 firstType=0 secondType=1 firstPresent=0 secondPresent=1 typedPreflight='+$(if($Role-eq 'host'){1}else{0})+' genuineFactory=1 armorWrites=0'));if(!$birth.Success){throw 'Source110 genuine Door8 factory/canonical facts missing.'}
 $debits=@([regex]::Matches($Text,('SMOKE_SOURCE110_DOOR_DEBIT role='+$Role+' index=7 target='+$door+' token='+$doorToken+' beforeBody=([0-9]+) afterBody=([0-9]+) beforeShield=([1-9]\d*) afterShield=([1-9]\d*) sameGeneration=1 canonicalDoor=1 natural=1')))
 if(@($debits|Where-Object {[int]$_.Groups[1].Value-gt [int]$_.Groups[2].Value-and $_.Groups[3].Value-eq $_.Groups[4].Value-and $_.Groups[3].Value-eq $birth.Groups[2].Value}).Count-lt 1){throw 'Source110 actual Door8 body-only debit missing.'}
 if($Role-eq 'host'){
  if($Text-notmatch ('SMOKE_SOURCE110_DOOR_PREFLIGHT role=host index=7 projectile=[1-9]\d* target='+$door+' token='+$doorToken+' type=4 report=1321 actualProjectile=1')){throw 'Source110 real projectile Door8 preflight missing.'}
  $hits=@([regex]::Matches($Text,('SMOKE_SOURCE110_175 projectile=([1-9]\d*) target='+$door+' targetToken='+$doorToken+' phase=1 way=7 report=1321 raw='+$setups[7].Groups[7].Value+' type=4 applied=1 jalaBeforeDamage=1 beforeBody=([0-9.eE+-]+) afterBody=([0-9.eE+-]+) beforeShield=([1-9]\d*) afterShield=([1-9]\d*) targetRetained=1')))
  $valid=@($hits|Where-Object {[single]$_.Groups[2].Value-gt [single]$_.Groups[3].Value-and $_.Groups[4].Value-eq $_.Groups[5].Value-and $_.Groups[4].Value-eq $birth.Groups[2].Value-and $Text-match ('SMOKE_SOURCE110_SHOT role=host index=7 kind=1321 actor='+$setups[7].Groups[1].Value+' token='+$setups[7].Groups[2].Value+' projectile='+$_.Groups[1].Value+' payload=175 damage='+$setups[7].Groups[7].Value+' report=1321 way=7 phase=1 ghost=0 natural=1')})
  if($valid.Count-lt 1){throw 'Source110 real type4/Jala/report Door8 impact missing.'}
 }
 foreach($index in @(4,6)){if($replacements[$index].Groups[1].Value-ne $setups[$index+1].Groups[1].Value-or $replacements[$index].Groups[2].Value-ne $setups[$index+1].Groups[2].Value){throw 'Source110 next Split actor was not the actual previous tap generation.'}}
 if($Role-eq 'host'){$start=$setups[2].Index;$end=[regex]::Match($Text,'SMOKE_SOURCE110_CASE_COMPLETE role=host index=2\b').Index;$body=$Text.Substring($start,$end-$start);if($body-notmatch ('(?s)Fusion source sound284 produced source=(3|4) native=\d+ volume=0.5 role=host.*?Fusion native CherryShooter projectile plant='+$setups[2].Groups[1].Value+' id=\d+ kind=0 damage=20[^\r\n]*special=1 event=(0|1)')){throw 'Source110 real isolated rear1090 source-sound/birth receipts missing.'}}
 $pause=[regex]::Match($Text,('SMOKE_SOURCE110_TAP_PAUSE role='+$Role+' kind=1008 id='+$setups[4].Groups[1].Value+' token='+$setups[4].Groups[2].Value+' hash=([0-9a-f]{8}) canonicalShared=1 localFreeze=1'));if(!$pause.Success){throw 'Source110 livefloat cooldown pause/adopt proof missing.'}
 if($Text-notmatch ('SMOKE_SOURCE110_COMPLETE role='+$Role+' actors=8 realRecipeWitnesses=6 virtualUpgrades=4 earlyRejects=4 wrongTokenRejects=4 crossOwner=1 source15s=1 nativeDrawBoth=1 pauseResume=1 postCleanupSnapshots=8 paidAcquisition=NotExecuted stateWrites=0 HPWrites=0 clockWrites=0 RNGWrites=0')){throw 'Source110 final cleanup/resume proof missing.'}
 return (($ids-join ';')+';'+$pause.Groups[1].Value+';'+(@($replacements.Keys|Sort-Object|ForEach-Object {$replacements[$_].Groups[1..2].Value-join ':'})-join ';'))
}

function Assert-Shulk112Peer([string]$Text,[string]$Role){
 if($Role-notin @('host','client')-or $Text-match 'SMOKE_FAIL|TRACE_EVIDENCE_INCOMPLETE|TRACE_QUEUE_OVERFLOW|snapshot[^\r\n]*reject'){throw 'Shulk112 failed/incomplete evidence or role.'}
 $identity=@();$leaf=$null
 foreach($index in @(0,1)){
  $kind=if($index){1177}else{33};$victim=if($index){1}else{41};$hp=if($index){270}else{200}
  $setup=[regex]::Match($Text,('SMOKE_SHULK112_SETUP role='+$Role+' index='+$index+' kind='+$kind+' plant=([1-9]\d*) token=([1-9]\d*) hp=300 shield=\d+ remaining=[0-9.eE+-]+ maximum=-1 mode=0 level=1 validation=0 freeFactory=1 paidAcquisition=0 HPWrites=0 clockWrites=0 RNGWrites=0'));if(!$setup.Success){throw 'Shulk112 actual free factory/source-world generation missing.'}
  $plant=$setup.Groups[1].Value;$token=$setup.Groups[2].Value
  $draw=[regex]::Match($Text,('SMOKE_SHULK112_DRAW role='+$Role+' index='+$index+' kind='+$kind+' plant='+$plant+' token='+$token+' projectile=0 phase=plant alpha=(\d+) actualNativeDraw=1'));if(!$draw.Success-or [int]$draw.Groups[1].Value-le 8){throw 'Shulk112 actual plant Draw missing/blank.'}
  $steps=@([regex]::Matches($Text,('SMOKE_SHULK112_SHIELD role='+$Role+' index='+$index+' plant='+$plant+' token='+$token+' before=(\d+) after=(\d+) remaining=([0-9.eE+-]+) elapsedNative=(-?\d+) naturalAttribute=1')));if($steps.Count-lt 2){throw 'Shulk112 two genuine shield5 increments missing.'}
  $previous=-1;foreach($step in $steps){$before=[int]$step.Groups[1].Value;$after=[int]$step.Groups[2].Value;$elapsed=[int]$step.Groups[4].Value;if($after-$before-ne 5-or ($previous-ge 0-and $before-ne $previous)-or [single]$step.Groups[3].Value-lt 0-or [single]$step.Groups[3].Value-gt .5-or ($Role-eq 'host'-and $previous-ge 0-and $elapsed-notin @(50,51))){throw 'Shulk112 shield delta/continuity/natural half-second cadence differs.'};$previous=$after}
  $target=[regex]::Match($Text,('SMOKE_SHULK112_VICTIM role='+$Role+' index='+$index+' kind='+$victim+' id=([1-9]\d*) token=([1-9]\d*) initial='+$hp+' observed=([0-9.eE+-]+) genuineFactory=1 positionedFactory=1 HPWrites=0'));if(!$target.Success-or [single]$target.Groups[3].Value-gt $hp){throw 'Shulk112 genuine source victim missing.'}
  $id=$target.Groups[1].Value;$tt=$target.Groups[2].Value;$debits=@([regex]::Matches($Text,('SMOKE_SHULK112_DEBIT role='+$Role+' index='+$index+' target='+$id+' token='+$tt+' before=([0-9.eE+-]+) after=([0-9.eE+-]+) natural=1 isolatedEmitter='+$kind+' sameGeneration=1')));if(!$debits.Count){throw 'Shulk112 actual same-generation debit missing.'}
  $last=[single]$hp;foreach($debit in $debits){$before=[single]$debit.Groups[1].Value;$after=[single]$debit.Groups[2].Value;$unit=if($index){16}else{8};if($before-ne $last-or $after-ge $before-or $after-le 0-or ($before-$after)%$unit-ne 0){throw 'Shulk112 actual HP chain/source damage differs.'};$last=$after};if($hp-$last-lt 16){throw 'Shulk112 insufficient real source HP debit.'}
  $pause=[regex]::Match($Text,('SMOKE_SHULK112_PAUSE role='+$Role+' index='+$index+' hash=([0-9a-f]{8}) canonicalShared=1 localFreeze=1 snapshots=10'));if(!$pause.Success){throw 'Shulk112 real paused clock/HP/shield proof missing.'}
  if($Text-notmatch ('SMOKE_SHULK112_CASE_COMPLETE role='+$Role+' index='+$index+' kind='+$kind+' plant='+$plant+' token='+$token+' target='+$id+' targetToken='+$tt+' shieldSteps=[2-9]\d* naturalMelee='+$(if($index){0}else{1})+' sourceLeaf='+$index+' pauseResume=1 postCleanupSnapshots=8 paidAcquisition=0 HPWrites=0 clockWrites=0 RNGWrites=0')){throw 'Shulk112 case cleanup/resume proof missing.'}
  $identity+=($plant+':'+$token+':'+$id+':'+$tt+':'+$pause.Groups[1].Value)
  if($index){
   $leaves=@();foreach($way in @(12,5)){$tail=if($way-eq 12){'naturalTimedShot=1'}else{'sameGeneration=1'};$q=[regex]::Match($Text,('SMOKE_SHULK112_LEAF role='+$Role+' projectile=([1-9]\d*) localUID=([1-9]\d*) source=94 from=1177 damage=16 way='+$way+' ghost='+$(if($Role-eq 'host'){0}else{1})+' '+$tail));if(!$q.Success){throw 'Shulk112 actual source94/16/from1177 way12 or5 missing.'};$leaves+=$q
    $draw=[regex]::Match($Text,('SMOKE_SHULK112_DRAW role='+$Role+' index=1 kind=1177 plant='+$plant+' token='+$token+' projectile='+$q.Groups[1].Value+' phase=way'+$way+' alpha=(\d+) actualNativeDraw=1'));if(!$draw.Success-or [int]$draw.Groups[1].Value-le 8){throw 'Shulk112 actual leaf Draw missing/blank.'}}
   if($leaves[0].Groups[1].Value-ne $leaves[1].Groups[1].Value-or $leaves[0].Groups[2].Value-ne $leaves[1].Groups[2].Value){throw 'Shulk112 way12-to5 changed actual projectile generation.'};$leaf=$leaves[0].Groups[1].Value
   $hit=[regex]::Match($Text,('SMOKE_SHULK112_HIT role='+$Role+' projectile='+$leaf+' localUID='+$leaves[0].Groups[2].Value+' target='+$id+' token='+$tt+' before=270 after=([0-9.eE+-]+) source94=1 from1177=1 damage16=1 way12to5=1 hostFullUIDPair='+$(if($Role-eq 'host'){1}else{0})));if(!$hit.Success-or 270-[single]$hit.Groups[1].Value-lt 16){throw 'Shulk112 actual source leaf impact/full-UID pair missing.'}
  }
 }
 if($Text-notmatch ('SMOKE_SHULK112_COMPLETE role='+$Role+' plants=2 shieldHalfSecond5=1 naturalMelee8=1 actualLeaf94=1 damage16=1 from1177=1 way12to5=1 actualDrawBoth=1 actualAdventureBoot=1 freeFactory=1 paidAcquisition=0 pauseResume=1 postCleanupSnapshots=8 HPWrites=0 clockWrites=0 RNGWrites=0')){throw 'Shulk112 bounded completion missing.'}
 return (($identity-join ';')+';'+$leaf)
}

if($FunctionsOnly){return}
if($Shulk112 -and ($Npc4 -or $Source110 -or $Mutable1425 -or $Furnace41 -or $Spruce36 -or $Three1055 -or $Eat41 -or $Jackson291 -or $Lesson1315 -or $Night10 -or $Puff280 -or $Lesson78 -or $Lesson4Victory -or $Lesson4 -or $FieldBiomes -or $Adventure56 -or $DayLimbs -or $PoleActors -or $DayCombat -or $DayActors -or $GrassFamilies284 -or $Victory -or $SolarShots -or $DayResources)){throw 'Shulk112 is one separate actual source family batch.'}
if($Npc4 -and ($Source110 -or $Mutable1425 -or $Furnace41 -or $Spruce36 -or $Three1055 -or $Eat41 -or $Jackson291 -or $Lesson1315 -or $Night10 -or $Puff280 -or $Lesson78 -or $Lesson4Victory -or $Lesson4 -or $FieldBiomes -or $Adventure56 -or $DayLimbs -or $PoleActors -or $DayCombat -or $DayActors -or $GrassFamilies284 -or $Victory -or $SolarShots -or $DayResources)){throw 'Npc4 is one separate authored source batch.'}

if($Source110 -and ($Mutable1425 -or $Furnace41 -or $Spruce36 -or $Three1055 -or $Eat41 -or $Jackson291 -or $Lesson1315 -or $Night10 -or $Puff280 -or $Lesson78 -or $Lesson4Victory -or $Lesson4 -or $FieldBiomes -or $Adventure56 -or $DayLimbs -or $PoleActors -or $DayCombat -or $DayActors -or $GrassFamilies284 -or $Victory -or $SolarShots -or $DayResources)){throw 'Source110 is one separate ordinary source batch.'}

if($Furnace41 -and ($Mutable1425 -or $Spruce36 -or $Three1055 -or $Eat41 -or $Jackson291 -or $Lesson1315 -or $Night10 -or $Puff280 -or $Lesson78 -or $Lesson4Victory -or $Lesson4 -or $FieldBiomes -or $Adventure56 -or $DayLimbs -or $PoleActors -or $DayCombat -or $DayActors -or $GrassFamilies284 -or $Victory -or $SolarShots -or $DayResources)){throw 'Furnace41 is a separate native source scenario.'}

if($Mutable1425 -and ($Spruce36 -or $Three1055 -or $Eat41 -or $Jackson291 -or $Lesson1315 -or $Night10 -or $Puff280 -or $Lesson78 -or $Lesson4Victory -or $Lesson4 -or $FieldBiomes -or $Adventure56 -or $DayLimbs -or $PoleActors -or $DayCombat -or $DayActors -or $GrassFamilies284 -or $Victory -or $SolarShots -or $DayResources)){throw 'Mutable1425 is a separate actual source scenario.'}

if($Spruce36 -and ($Three1055 -or $Eat41 -or $Jackson291 -or $Lesson1315 -or $Night10 -or $Puff280 -or $Lesson78 -or $Lesson4Victory -or $Lesson4 -or $FieldBiomes -or $Adventure56 -or $DayLimbs -or $PoleActors -or $DayCombat -or $DayActors -or $GrassFamilies284 -or $Victory -or $SolarShots -or $DayResources)){throw 'Spruce36 is a separate natural source pierce scenario.'}
if($Three1055 -and ($Eat41 -or $Jackson291 -or $Lesson1315 -or $Night10 -or $Puff280 -or $Lesson78 -or $Lesson4Victory -or $Lesson4 -or $FieldBiomes -or $Adventure56 -or $DayLimbs -or $PoleActors -or $DayCombat -or $DayActors -or $GrassFamilies284 -or $Victory -or $SolarShots -or $DayResources)){throw 'Three1055 is a separate natural source conversion scenario.'}
if($Eat41Plant-ne 1024-and !$Eat41){throw "Eat41Plant requires the separate Eat41 scenario."}
if($Eat41 -and ($Jackson291 -or $Lesson1315 -or $Night10 -or $Puff280 -or $Lesson78 -or $Lesson4Victory -or $Lesson4 -or $FieldBiomes -or $Adventure56 -or $DayLimbs -or $PoleActors -or $DayCombat -or $DayActors -or $GrassFamilies284 -or $Victory -or $SolarShots -or $DayResources)){throw "Eat41 is a separate actual mode0 Adventure case."}

if($Jackson291){if($GrassFamilies284 -or $DayCombat -or $DayActors -or $Night10){throw 'Jackson291 is a separate source Night cohort.'};$DayActors=$true;if($TimeoutSeconds -lt 540){$TimeoutSeconds=540}}
if($Lesson1315){if($Lesson78){throw 'Lesson1315 and Lesson78 are separate source cohorts.'};$Lesson78=$true}
if($GrassFamilies284){if($DayCombat){throw 'GrassFamilies284 and DayCombat are separate native cohorts.'};$DayActors=$true;if($TimeoutSeconds -lt 540){$TimeoutSeconds=540}}
if($Night10){$Puff280=$true}
if($Puff280 -and ($Lesson78 -or $Lesson4Victory -or $Lesson4 -or $FieldBiomes -or $Adventure56 -or $DayLimbs -or $PoleActors -or $DayCombat -or $DayActors -or $Victory -or $SolarShots -or $DayResources)){throw 'Puff280/Night10 is a separate native mechanism scenario.'}
if($DayCombat){$DayActors=$true}
if($Lesson78 -and ($Lesson4Victory -or $Lesson4 -or $FieldBiomes -or $Adventure56 -or $DayLimbs -or $PoleActors -or $DayActors -or $Victory -or $SolarShots -or $DayResources)){throw 'Lesson78 is a separate native source tutorial scenario.'}
if($Lesson78 -and $TimeoutSeconds -lt 540){$TimeoutSeconds=540}
if($Lesson4Victory){$Lesson4=$true;if($TimeoutSeconds -lt 1800){$TimeoutSeconds=1800}}
if($Adventure56 -and $TimeoutSeconds -lt 360){$TimeoutSeconds=360}
if($Adventure56 -and ($FieldBiomes -or $DayLimbs -or $Lesson4 -or $PoleActors -or $DayActors -or $Victory -or $SolarShots -or $DayResources)){throw 'Adventure56 is a separate source opening scenario.'}
if($FieldBiomes -and ($DayLimbs -or $Lesson4 -or $PoleActors -or $DayActors -or $Victory -or $SolarShots -or $DayResources)){throw 'FieldBiomes is a separate native presentation scenario.'}
if($DayLimbs -and ($Lesson4 -or $PoleActors -or $DayActors -or $Victory -or $SolarShots -or $DayResources)){throw 'DayLimbs is a separate native loss-event scenario.'}
if($DayLimbs -and $TimeoutSeconds -lt 720){$TimeoutSeconds=720}
if($Lesson4 -and ($PoleActors -or $DayActors -or $Victory -or $SolarShots -or $DayResources)){throw 'Lesson4 is a separate native tutorial scenario.'}
if($PoleActors -and ($DayActors -or $Victory -or $SolarShots -or $DayResources)){throw 'PoleActors is a separate native NPC scenario.'}
if($DayActors -and ($Victory -or $SolarShots -or $DayResources)){throw 'DayActors is a separate native NPC scenario.'}
if(($Victory -or $DayCombat) -and $TimeoutSeconds -lt 660){$TimeoutSeconds=660}
$sourceClientWidth273=$ClientWindowWidth
$sourceScenario273=if($Shulk112){'SourceShulk112_41'}elseif($Npc4){'SourceNpc4-'+$Npc4Group}elseif($Source110){'Source110_SharedShootersTap'}elseif($Furnace41){'SourceFurnace41'}elseif($Mutable1425){'SourceMutable1425_41'}elseif($Spruce36){'SourceSpruce36_41'}elseif($Three1055){'SourceThree1055_41'}elseif($Eat41){'SourceEat41-'+$Eat41Plant}elseif($Jackson291){'SourceJackson291'}elseif($Lesson1315){'SourceLesson1315_288'}elseif($Night10){'SourceNight10_282'}elseif($Puff280){'SourcePuff280'}elseif($Lesson78){'SourceLesson78_278'}elseif($Lesson4Victory){'SourceLesson4Victory278'}elseif($FieldBiomes){'NativeField277'}elseif($Adventure56){'SourceAdventure56_277'}elseif($DayLimbs){'SourceDayLimbs276'}elseif($Lesson4){'SourceLesson4_275'}elseif($PoleActors){'SourcePole275'}elseif($GrassFamilies284){'SourceGrassFamilies284'}elseif($DayCombat){'SourceDay275-Combat'}elseif($DayActors){'SourceDay274-NPC'}elseif($Victory){'SourceAdventure273-Victory'}elseif($SolarShots){'SourceAdventure273-Solar'}else{'SourceAdventure273-Opening'}
$ErrorActionPreference='Stop'
$repoPath=[IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..\..'))
$sourceProtocolMatch273=[regex]::Match((Get-Content -LiteralPath (Join-Path $repoPath 'Lawn/Net/NetCommon.cpp') -Raw),'NET_PROTOCOL_VERSION\s*=\s*(\d+)')
if(!$sourceProtocolMatch273.Success){throw 'Cannot read current protocol from NetCommon.cpp.'}
$sourceProtocol273=[int]$sourceProtocolMatch273.Groups[1].Value
if(!$GameExe){$GameExe=Join-Path $repoPath 'build\ReleaseGOTY_Win32\bin\PlantsVsZombies.exe'}
if(!$ArtifactsRoot){$ArtifactsRoot=Join-Path $repoPath 'work\fusion\stage273\opening'}
. (Join-Path $PSScriptRoot 'RunCoopSmoke.ps1') -FunctionsOnly -Background -GameExe $GameExe -ArtifactsRoot $ArtifactsRoot -TimeoutSeconds $TimeoutSeconds -HostWindowWidth 1066 -ClientWindowWidth $sourceClientWidth273
$GameExe=Get-NormalizedPath $GameExe
$gameDir=Split-Path -Parent $GameExe
$exeSha=(Get-FileHash -LiteralPath $GameExe).Hash
$runId=[Guid]::NewGuid().ToString('N')
$runDir=Join-Path (Get-NormalizedPath $ArtifactsRoot) ('run_'+$runId)
$hostDir=Join-Path $runDir 'host';$clientDir=Join-Path $runDir 'client'
$hostLogs=Join-Path $hostDir 'logs';$clientLogs=Join-Path $clientDir 'logs'
$hostProcess=$null;$clientProcess=$null;$failure='';$frames=@();$common=@();$environment=@{}
foreach($entry in @(Get-ChildItem Env: | Where-Object Name -like 'PVZ_COOP_SMOKE_FUSION_*')){$environment[$entry.Name]=$entry.Value}
foreach($name in @('PVZ_COOP_SMOKE_FUSION_NATIVE','PVZ_COOP_SMOKE_FUSION_SOURCE273','PVZ_COOP_SMOKE_FUSION_SOURCE273_VICTORY','PVZ_COOP_SMOKE_FUSION_SOURCE273_SOLAR','PVZ_COOP_SMOKE_FUSION_DAY273_RESOURCES','PVZ_COOP_SMOKE_FUSION_DAY274','PVZ_COOP_SMOKE_FUSION_DAY274_COMBAT','PVZ_COOP_SMOKE_FUSION_GRASS284','PVZ_COOP_SMOKE_FUSION_JACKSON291','PVZ_COOP_SMOKE_FUSION_POLE275','PVZ_COOP_SMOKE_FUSION_LESSON4_275','PVZ_COOP_SMOKE_FUSION_LESSON4_VICTORY278','PVZ_COOP_SMOKE_FUSION_LESSON78_278','PVZ_COOP_SMOKE_FUSION_LESSON1315_288','PVZ_COOP_SMOKE_FUSION_LIMBS276','PVZ_COOP_SMOKE_FUSION_ADVENTURE56_277','PVZ_COOP_SMOKE_FUSION_FIELD277','PVZ_COOP_SMOKE_HIDE_CONTROL_CHAT')){
    $environment[$name]=[Environment]::GetEnvironmentVariable($name,'Process')
}
$environment['PVZ_COOP_SMOKE_FUSION_SPRUCE36']=[Environment]::GetEnvironmentVariable('PVZ_COOP_SMOKE_FUSION_SPRUCE36','Process')
$environment['PVZ_COOP_SMOKE_FUSION_THREE1055']=[Environment]::GetEnvironmentVariable('PVZ_COOP_SMOKE_FUSION_THREE1055','Process')
$environment['PVZ_COOP_SMOKE_FUSION_EAT41']=[Environment]::GetEnvironmentVariable('PVZ_COOP_SMOKE_FUSION_EAT41','Process')
$environment['PVZ_COOP_SMOKE_FUSION_EAT41_PLANT']=[Environment]::GetEnvironmentVariable('PVZ_COOP_SMOKE_FUSION_EAT41_PLANT','Process')
$environment['PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY']=[Environment]::GetEnvironmentVariable('PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY','Process')
$environment['PVZ_COOP_SMOKE_FUSION_SHULK112']=[Environment]::GetEnvironmentVariable('PVZ_COOP_SMOKE_FUSION_SHULK112','Process')
$environment['PVZ_COOP_SMOKE_FUSION_NPC4']=[Environment]::GetEnvironmentVariable('PVZ_COOP_SMOKE_FUSION_NPC4','Process')
$environment['PVZ_COOP_SMOKE_FUSION_NPC4_GROUP']=[Environment]::GetEnvironmentVariable('PVZ_COOP_SMOKE_FUSION_NPC4_GROUP','Process')
$environment['PVZ_COOP_SMOKE_FUSION_SOURCE110']=[Environment]::GetEnvironmentVariable('PVZ_COOP_SMOKE_FUSION_SOURCE110','Process')
$environment['PVZ_COOP_SMOKE_FUSION_FURNACE41']=[Environment]::GetEnvironmentVariable('PVZ_COOP_SMOKE_FUSION_FURNACE41','Process')
$environment['PVZ_COOP_SMOKE_FUSION_MUTABLE1425']=[Environment]::GetEnvironmentVariable('PVZ_COOP_SMOKE_FUSION_MUTABLE1425','Process')
$environment['PVZ_COOP_SMOKE_FUSION_PUFF280']=[Environment]::GetEnvironmentVariable('PVZ_COOP_SMOKE_FUSION_PUFF280','Process')
$environment['PVZ_COOP_SMOKE_FUSION_PUFF280_NIGHT281']=[Environment]::GetEnvironmentVariable('PVZ_COOP_SMOKE_FUSION_PUFF280_NIGHT281','Process')
try{
    if(@(Get-CimInstance Win32_Process -Filter "Name='PlantsVsZombies.exe'").Count){throw 'An existing game is running; it will not be touched.'}
    $port=Get-FreeLoopbackPort
    $soundCache=Join-Path $repoPath 'work\fusion\batch40-269\smoke-cached-sounds'
    $stamp=Join-Path $soundCache 'main-pak.sha256'
    $cacheValid=(Test-Path -LiteralPath $stamp) -and ([IO.File]::ReadAllText($stamp).Trim() -eq (Get-FileHash -LiteralPath (Join-Path $gameDir 'main.pak')).Hash)
    foreach($role in @('host','client')){
        $root=if($role -eq 'host'){$hostDir}else{$clientDir}
        $width=if($role -eq 'host'){1066}else{$sourceClientWidth273}
        $appDir=Join-Path $root 'appdata';$logDir=Join-Path $root 'logs'
        Ensure-Directory $appDir;Ensure-Directory $logDir
        if($cacheValid){$destination=Join-Path $appDir 'cached';Ensure-Directory $destination;Copy-Item -LiteralPath (Join-Path $soundCache 'sounds') -Destination $destination -Recurse}
        Write-CoopConfig -Path (Join-Path $root 'coop.ini') -Nickname ('Source273'+$role) -WindowWidth $width -WindowHeight 600
        if($FieldBiomes){Add-Content -LiteralPath (Join-Path $root 'coop.ini') -Value ('fusion_classic_field='+$(if($role -eq 'host'){0}else{1})) -Encoding utf8}
        if($Adventure56){Add-Content -LiteralPath (Join-Path $root 'coop.ini') -Value @('fusion_source_completed=15','fusion_source_cycle=1','fusion_source_frontier=5') -Encoding utf8}
        if($Lesson1315){Add-Content -LiteralPath (Join-Path $root 'coop.ini') -Value @('fusion_source_completed=4095','fusion_source_cycle=1','fusion_source_frontier=13') -Encoding utf8}
        elseif($Lesson78){Add-Content -LiteralPath (Join-Path $root 'coop.ini') -Value @('fusion_source_completed=63','fusion_source_cycle=1','fusion_source_frontier=7') -Encoding utf8}
        if($Jackson291){Add-Content -LiteralPath (Join-Path $root 'coop.ini') -Value @('fusion_source_completed=511','fusion_source_cycle=1','fusion_source_frontier=10') -Encoding utf8}
        if($Puff280){Add-Content -LiteralPath (Join-Path $root 'coop.ini') -Value @('fusion_source_completed=511','fusion_source_cycle=1','fusion_source_frontier=10') -Encoding utf8}
        if($Lesson4){Add-Content -LiteralPath (Join-Path $root 'coop.ini') -Value @('fusion_source_completed=7','fusion_source_cycle=1','fusion_source_frontier=4') -Encoding utf8}
        Write-SmokeManifest -Path (Join-Path $root 'smoke.ini') -Role $role -Nickname ('Source273'+$role) -AppDataDirectory $appDir -ConfigPath (Join-Path $root 'coop.ini') -LogDirectory $logDir -ResultPath (Join-Path $root 'result.json') -SelectedPort $port -SelectedMode fusion_validation -SelectedLevel 1 -SelectedSeed 424242 -SelectedTimeoutMs ($TimeoutSeconds*1000) -RequiredSnapshots 8 -SelectedSkipIntro 0
    }
    foreach($name in $environment.Keys){[Environment]::SetEnvironmentVariable($name,$null,'Process')}
    if($Shulk112){$env:PVZ_COOP_SMOKE_FUSION_SHULK112='1';$env:PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY='1'}
    if($Npc4){$env:PVZ_COOP_SMOKE_FUSION_NPC4='1';$env:PVZ_COOP_SMOKE_FUSION_NPC4_GROUP=[string]$Npc4Group;$env:PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY='1'}
    if($Source110){$env:PVZ_COOP_SMOKE_FUSION_SOURCE110='1';$env:PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY='1'}
    if($Furnace41){$env:PVZ_COOP_SMOKE_FUSION_FURNACE41='1';$env:PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY='1'}
    if($Mutable1425){$env:PVZ_COOP_SMOKE_FUSION_MUTABLE1425='1';$env:PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY='1'}
    if($Spruce36){$env:PVZ_COOP_SMOKE_FUSION_SPRUCE36='1';$env:PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY='1'}
    if($Three1055){$env:PVZ_COOP_SMOKE_FUSION_THREE1055='1';$env:PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY='1'}
    if($Eat41){$env:PVZ_COOP_SMOKE_FUSION_EAT41='1';$env:PVZ_COOP_SMOKE_FUSION_EAT41_PLANT=[string]$Eat41Plant;$env:PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY='1'}
    $env:PVZ_COOP_SMOKE_FUSION_NATIVE='1';$env:PVZ_COOP_SMOKE_HIDE_CONTROL_CHAT='1'
    if(!$FieldBiomes){$env:PVZ_COOP_SMOKE_FUSION_SOURCE273='1'}
    if($DayActors){$env:PVZ_COOP_SMOKE_FUSION_DAY274='1'}
    if($DayCombat){$env:PVZ_COOP_SMOKE_FUSION_DAY274_COMBAT='1'}
    if($GrassFamilies284){$env:PVZ_COOP_SMOKE_FUSION_GRASS284='1'}
    if($Jackson291){$env:PVZ_COOP_SMOKE_FUSION_JACKSON291='1'}
    if($PoleActors){$env:PVZ_COOP_SMOKE_FUSION_POLE275='1'}
    if($Lesson4){$env:PVZ_COOP_SMOKE_FUSION_LESSON4_275='1'}
    if($Lesson4Victory){$env:PVZ_COOP_SMOKE_FUSION_LESSON4_VICTORY278='1'}
    if($Lesson78){$env:PVZ_COOP_SMOKE_FUSION_LESSON78_278='1'}
    if($Lesson1315){$env:PVZ_COOP_SMOKE_FUSION_LESSON1315_288='1'}
    if($Puff280){$env:PVZ_COOP_SMOKE_FUSION_PUFF280='1'}
    if($Night10){$env:PVZ_COOP_SMOKE_FUSION_PUFF280_NIGHT281='1'}
    if($DayLimbs){$env:PVZ_COOP_SMOKE_FUSION_LIMBS276='1'}
    if($Adventure56){$env:PVZ_COOP_SMOKE_FUSION_ADVENTURE56_277='1'}
    if($FieldBiomes){$env:PVZ_COOP_SMOKE_FUSION_FIELD277='1'}
    if($Victory){$env:PVZ_COOP_SMOKE_FUSION_SOURCE273_VICTORY='1'}
    if($DayResources){$env:PVZ_COOP_SMOKE_FUSION_DAY273_RESOURCES='1'}
    if($SolarShots -and !$Victory){$env:PVZ_COOP_SMOKE_FUSION_SOURCE273_SOLAR='1'}
    Write-SmokeStatus ('SourceAdventure273 owned hidden pair: '+$runDir)
    $hostProcess=Start-SmokeProcess -Executable $GameExe -WorkingDirectory $gameDir -ManifestPath (Join-Path $hostDir 'smoke.ini') -Role host -RunId $runId -EnableUnicodeChat $false
    Save-PidLedger -Path (Join-Path $runDir 'pids.json') -Executable $GameExe -HostProcess $hostProcess -ClientProcess $null
    Wait-ForLogPattern -LogDirectory $hostLogs -Pattern ('(?im)host listening port='+$port+'\b') -Process $hostProcess -Role host -TimeoutSeconds 120
    $clientProcess=Start-SmokeProcess -Executable $GameExe -WorkingDirectory $gameDir -ManifestPath (Join-Path $clientDir 'smoke.ini') -Role client -RunId $runId -EnableUnicodeChat $false
    Save-PidLedger -Path (Join-Path $runDir 'pids.json') -Executable $GameExe -HostProcess $hostProcess -ClientProcess $clientProcess
    $results=@(Wait-ForResults -HostResultPath (Join-Path $hostDir 'result.json') -ClientResultPath (Join-Path $clientDir 'result.json') -HostProcess $hostProcess -ClientProcess $clientProcess -HostLogDirectory $hostLogs -ClientLogDirectory $clientLogs -TimeoutSeconds $TimeoutSeconds)
    if($results.Count -ne 2 -or @($results | Where-Object {$_.status -ne 'pass' -or $_.protocol -ne $sourceProtocol273}).Count){throw ('Both source peers must pass using current protocol'+$sourceProtocol273+'.')}
    if($FieldBiomes -or $Eat41 -or $Three1055 -or $Spruce36 -or $Mutable1425 -or $Furnace41 -or $Source110 -or $Npc4 -or $Shulk112){
        foreach($role in @('host','client')){
            $logs=if($role -eq 'host'){$hostLogs}else{$clientLogs}
            $process=if($role -eq 'host'){$hostProcess}else{$clientProcess}
            Wait-ForLogPattern -LogDirectory $logs -Pattern ($(if($Shulk112){'SMOKE_SHULK112_COMPLETE role='}elseif($Npc4){'SMOKE_NPC4_COMPLETE role='}elseif($Source110){'SMOKE_SOURCE110_COMPLETE role='}elseif($Furnace41){'SMOKE_FURNACE41_COMPLETE role='}elseif($Mutable1425){'SMOKE_MUTABLE1425_COMPLETE role='}elseif($Spruce36){'SMOKE_SPRUCE36_COMPLETE role='}elseif($Three1055){'SMOKE_THREE1055_COMPLETE role='}elseif($Eat41){$(if($Eat41Plant-eq 1024){'SMOKE_EAT41_COMPLETE role='}else{'SMOKE_PASSIVE3_COMPLETE role='})}else{'SMOKE_FIELD277_COMPLETE role='})+$role+'\b') -Process $process -Role $role -TimeoutSeconds 10
        }
    }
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
        foreach($role in @('host','client')){
            $log=if($role -eq 'host'){$hostText}else{$clientText};$root=if($role -eq 'host'){$hostDir}else{$clientDir}
            if($log -match 'SMOKE_FAIL|native Fusion snapshot (encode|preflight) rejected|Day274 snapshot allocation rejected|seq-gap|Adventure273 stopped'){throw ('Source rejection or failed input on '+$role)}
            $proof=if($Shulk112){'SMOKE_SHULK112_COMPLETE role='+$role+'\b'}elseif($Npc4){'SMOKE_NPC4_COMPLETE role='+$role+'\b'}elseif($Source110){'SMOKE_SOURCE110_COMPLETE role='+$role+'\b'}elseif($Furnace41){'SMOKE_FURNACE41_COMPLETE role='+$role+'\b'}elseif($Mutable1425){'SMOKE_MUTABLE1425_COMPLETE role='+$role+'\b'}elseif($Spruce36){'SMOKE_SPRUCE36_COMPLETE role='+$role+'\b'}elseif($Three1055){'SMOKE_THREE1055_COMPLETE role='+$role+'\b'}elseif($Eat41){$(if($Eat41Plant-eq 1024){'SMOKE_EAT41_COMPLETE role='}else{'SMOKE_PASSIVE3_COMPLETE role='})+$role+'\b'}elseif($Jackson291){'SMOKE_JACKSON291_COMPLETE role='+$role+'\b'}elseif($Lesson1315){'SMOKE_LESSON1315_288_COMPLETE role='+$role+'\b'}elseif($Lesson78){'SMOKE_LESSON78_278_COMPLETE role='+$role+'\b'}elseif($Lesson4Victory){'SMOKE_LESSON4_VICTORY278_COMPLETE role='+$role+'\b'}elseif($FieldBiomes){'SMOKE_FIELD277_COMPLETE role='+$role+'\b'}elseif($Adventure56){'SMOKE_ADVENTURE56_277_COMPLETE role='+$role+'\b'}elseif($DayLimbs){'SMOKE_LIMBS276_COMPLETE role='+$role+'\b'}elseif($Lesson4){'SMOKE_LESSON4_275_COMPLETE role='+$role+'\b'}elseif($PoleActors){'SMOKE_POLE275_COMPLETE role='+$role+'\b'}elseif($GrassFamilies284){'SMOKE_GRASS284_COMPLETE role='+$role+'\b'}elseif($DayCombat){'SMOKE_DAY275_COMPLETE role='+$role+'\b'}elseif($DayActors){'SMOKE_DAY274_COMPLETE role='+$role+'\b'}elseif($Victory){'SMOKE_SOURCE273_VICTORY_COMPLETE role='+$role}elseif($SolarShots){'SMOKE_SOURCE273_SOLAR_COMPLETE role='+$role+'\b[^\r\n]*kind=8 damage=100 sunOnHit=5 naturallyFired=1'}else{'SMOKE_SOURCE273_COMPLETE role='+$role+'\b[^\r\n]*sourceLevel=1 wave=1/10[^\r\n]*sourceFullCampaign=0'}
            if($Night10){$proof='SMOKE_PUFF280_NIGHT_COMPLETE role='+$role+'\b'}elseif($Puff280){$proof='SMOKE_PUFF280_COMPLETE role='+$role+'\b'}
            if($log -notmatch $proof){throw ('Missing source scenario proof: '+$role)}
            if($Shulk112){[void](Assert-Shulk112Peer $log $role)}
            if($Npc4){[void](Assert-Npc4Peer $log $role $Npc4Group)}
            if($Source110){[void](Assert-Source110Peer $log $role)}
            if($Furnace41){[void](Assert-Furnace41Peer $log $role)}
            if($Mutable1425){[void](Assert-Mutable1425Peer $log $role)}
            if($Spruce36){[void](Assert-Spruce36Peer $log $role)}
            if($Three1055){[void](Assert-Three1055Peer $log $role)}
            if($Eat41){if($Eat41Plant-eq 1024){[void](Assert-Eat41Peer $log $role)}else{[void](Assert-Passive3Peer $log $role $Eat41Plant)}}
            if($Night10){
                foreach($part in @('STACK','MIXED')){
                    if([regex]::Matches($log,('SMOKE_PUFF280_NIGHT_'+$part+' role='+$role+'\b')).Count -ne 1){throw ('Missing or duplicate Night '+$part+' proof on '+$role)}
                }
                if([regex]::Matches($log,('SMOKE_PUFF280_NIGHT_MESSAGE role='+$role+'\b')).Count -ne 4){throw ('Missing four source Night Advice messages on '+$role)}
            }
            if($Lesson1315){
                foreach($sourceLevel in @(13,15)){
                    if([regex]::Matches($log,('SMOKE_LESSON1315_288_CASE_COMPLETE role='+$role+' level='+$sourceLevel+'\b')).Count -ne 1){throw ('Missing or duplicate native Night lesson '+$sourceLevel+' on '+$role)}
                }
                foreach($index in @(0,1)){
                    foreach($event in @('FERTILIZE','HELD','USING')){
                        if([regex]::Matches($log,('SMOKE_LESSON1315_288_'+$event+' role='+$role+' index='+$index+'\b')).Count -ne 1){throw ('Missing actual Fertilize '+$event+'/'+$index+' on '+$role)}
                    }
                }
                if([regex]::Matches($log,('SMOKE_LESSON1315_288_RECOVER16 role='+$role+'\b[^\r\n]*actualTodRender=1')).Count -ne 1){throw ('Missing actual source Health16 render on '+$role)}
                if($log -notmatch ('SMOKE_LESSON1315_288_COLD_HIT role='+$role+'\b')){throw ('Missing genuine cold combat on '+$role)}
                $soundPattern=if($role -eq 'host'){'Fusion source sound284 produced source=66 native=\d+ volume=0[.]5 role=host'}else{'Fusion source sound284 received native=\d+ volume=0[.]5 source66=1 role=client'}
                if([regex]::Matches($log,$soundPattern).Count -ne 2){throw ('Expected exactly two source66/prize cue receipts on '+$role)}
            }
            elseif($Lesson78){
                foreach($sourceLevel in @(7,8)){
                    if([regex]::Matches($log,('SMOKE_LESSON78_278_CASE_COMPLETE role='+$role+' level='+$sourceLevel+'\b')).Count -ne 1){throw ('Missing or duplicate native lesson '+$sourceLevel+' on '+$role)}
                }
            }
            if($Adventure56){
                foreach($sourceLevel in @(5,6)){
                    if([regex]::Matches($log,('SMOKE_ADVENTURE56_277_LEVEL_COMPLETE role='+$role+' level='+$sourceLevel+'\b')).Count -ne 1){throw ('Missing or duplicate opening level '+$sourceLevel+' on '+$role)}
                }
            }
            if($FieldBiomes){
                if([regex]::Matches($log,('SMOKE_FIELD277_NODEPATHS role='+$role+' checks=35\b')).Count -ne 1){throw ('Missing actual native loader regression on '+$role)}
                if($log -notmatch ('SMOKE_FIELD277_COMPLETE role='+$role+' epochs=5 biomes=Night,Pool,Fog,Roof,Day freshFrames=17\b')){throw ('Missing five-biome completion/frame proof on '+$role)}
                $fieldEpochs=@()
                foreach($biome in @('night','pool','fog','roof','day')){
                    if([regex]::Matches($log,('SMOKE_FIELD277_CASE role='+$role+' biome='+$biome+'\b')).Count -ne 1){throw ('Missing or duplicate field biome '+$biome+' on '+$role)}
                    $epoch=[regex]::Match($log,('SMOKE_FIELD277_CASE role='+$role+' biome='+$biome+' epoch=(\d+)\b')).Groups[1].Value
                    if(!$epoch -or [uint32]$epoch -eq 0){throw ('Missing actual field epoch '+$biome+' on '+$role)}
                    $fieldEpochs+=$epoch
                }
                if(@($fieldEpochs | Select-Object -Unique).Count -ne 5){throw ('Field cases reused an old native epoch on '+$role)}
                foreach($water in @(@('pool',6000),@('fog',6001))){
                    if([regex]::Matches($log,('SMOKE_FIELD277_WATER role='+$role+' biome='+$water[0]+' resource='+$water[1]+'\b')).Count -ne 1){throw ('Missing actual source water '+$water[1]+' on '+$role)}
                    foreach($phase in @('PAUSED','RESUMED')){
                        if([regex]::Matches($log,('SMOKE_FIELD277_'+$phase+' role='+$role+' biome='+$water[0]+'\b')).Count -ne 1){throw ('Missing source water '+$phase+'/'+$water[0]+' on '+$role)}
                    }
                }
            }
            if($DayLimbs){
                foreach($cohort in 0..3){
                    if([regex]::Matches($log,('SMOKE_LIMBS276_COHORT_COMPLETE role='+$role+' cohort='+$cohort+'\b')).Count -ne 1){throw ('Missing or duplicate limb cohort '+$cohort+' on '+$role)}
                }
            }
            if($DayCombat){
                foreach($cohort in 0..2){
                    if([regex]::Matches($log,('SMOKE_DAY275_COHORT_COMPLETE role='+$role+' cohort='+$cohort+'\b')).Count -ne 1){throw ('Missing or duplicate combat cohort '+$cohort+' on '+$role)}
                }
            }
            if($GrassFamilies284){
                if([regex]::Matches($log,('SMOKE_GRASS284_BACKUPS role='+$role+'\b[^\r\n]*count=4 kind=7 rows=1,2,2,3[^\r\n]*movement=4 animations=4 minimumSnapshots=20 duplicateChildren=0')).Count -ne 1){throw ('Missing genuine four-child Dance proof on '+$role)}
                if([regex]::Matches($log,('SMOKE_GRASS284_CHILD role='+$role+'\b')).Count -ne 4){throw ('Missing or duplicate backup identities on '+$role)}
                foreach($kind in @(5,9)){
                    $binds=[regex]::Matches($log,('SMOKE_GRASS284_BIND role='+$role+' kind='+$kind+' id=(\d+) token=(\d+)\b'))
                    if($binds.Count -ne 1){throw ('Missing canonical '+$kind+' binding on '+$role)}
                    $id=$binds[0].Groups[1].Value;$token=$binds[0].Groups[2].Value
                    foreach($marker in @('CONTACT','ARMOR','RETIRED')){
                        if([regex]::Matches($log,('SMOKE_GRASS284_'+$marker+' role='+$role+' kind='+$kind+' id='+$id+' token='+$token+'\b')).Count -ne 1){throw ('Missing genuine '+$kind+' '+$marker+' proof on '+$role)}
                    }
                    $parts=if($kind -eq 5){@('arm','head','second-armor','glasses')}else{@('head','first-armor')}
                    foreach($part in $parts){
                        $identity='epoch=\d+ kind='+$kind+' id='+$id+' token='+$token+' part='+$part+'\b'
                        if([regex]::Matches($log,('Fusion Day limb276 started '+$identity+'[^\r\n]*resource=\d+ system=[1-9]\d*\b[^\r\n]*role='+$role+'\b')).Count -ne 1){throw ('Missing or duplicate genuine reliable '+$kind+'/'+$part+' PS on '+$role)}
                        if($role -eq 'host' -and [regex]::Matches($log,('Fusion Day limb276 produced '+$identity+'[^\r\n]*broadcastRequested=1')).Count -ne 1){throw ('Missing or duplicate reliable producer '+$kind+'/'+$part)}
                    }
                }
                if([regex]::Matches($log,('SMOKE_GRASS284_RAGE role='+$role+'\b[^\r\n]*status=6')).Count -ne 1){throw ('Missing natural source Paper rage on '+$role)}
                if($log -match 'Fusion Day limb276 (dropped|producer rejected) [^\r\n]*kind=(5|6|7|9)\b'){throw ('Source part effect refusal in Grass cohort on '+$role)}
                foreach($phase in @('INITIAL','PASSIVE','BACKUPS','RAGE','FOOT_SETUP','ARMOR','RETIRED','COMPLETE')){
                    if([regex]::Matches($log,('SMOKE_GRASS284_PROOF role='+$role+' phase='+$phase+' hash=[0-9a-f]{8}\b')).Count -ne 1){throw ('Missing local canonical/set proof '+$phase+' on '+$role)}
                }
            }
            if($Jackson291){
                $parent=[regex]::Match($log,('SMOKE_JACKSON291_BIND role='+$role+' kind=10 id=(\d+) token=(\d+)\b'))
                if(!$parent.Success){throw ('Missing genuine Jackson identity on '+$role)}
                $id=$parent.Groups[1].Value;$token=$parent.Groups[2].Value
                foreach($part in @('arm','head')){
                    $identity='epoch=\d+ kind=10 id='+$id+' token='+$token+' part='+$part+'\b'
                    $resource=if($part -eq 'arm'){5024}else{5023}
                    if([regex]::Matches($log,('Fusion Day limb276 started '+$identity+'[^\r\n]*resource='+$resource+' system=[1-9]\d*\b[^\r\n]*role='+$role+'\b')).Count -ne 1){throw ('Missing or duplicate genuine Jackson part '+$part+' on '+$role)}
                    if($role -eq 'host' -and [regex]::Matches($log,('Fusion Day limb276 produced '+$identity+'[^\r\n]*broadcastRequested=1')).Count -ne 1){throw ('Missing or duplicate reliable Jackson part producer '+$part)}
                }
                foreach($phase in @('INITIAL','BLEND','SUMMON','CLOSURE_READY','CLOSURE','CONTACT_READY','CONTACT','DEATH','RETIRED','COMPLETE')){
                    if([regex]::Matches($log,('SMOKE_JACKSON291_PROOF role='+$role+' phase='+$phase+' hash=[0-9a-f]{8}\b')).Count -ne 1){throw ('Missing local Jackson proof '+$phase+' on '+$role)}
                }
                if($log -notmatch ('SMOKE_JACKSON291_CLOSURE role='+$role+' initial6=4 acceptedDanceBatches=[1-4] source7=(4|8|12|16)\b')){throw ('Missing actual Jackson descendant closure on '+$role)}
                if($role -eq 'host'){
                    $bites=[regex]::Matches($log,('Fusion Jackson291 bite id='+$id+' token='+$token+' entity=1 [^\r\n]*beforeHP=(-?\d+) afterHP=(-?\d+) actualNativeCallback=1'))
                    if(!@($bites | Where-Object {[int]$_.Groups[2].Value -lt [int]$_.Groups[1].Value}).Count){throw 'Missing actual Jackson native bite attribution.'}
                    if($log -notmatch 'Fusion source sound284 produced source=69 native=\d+ volume=0[.]5 role=host'){throw 'Missing genuine Jackson source69 cue.'}
                }
                if($log -match 'Fusion Day limb276 (dropped|producer rejected) [^\r\n]*kind=10\b'){throw ('Jackson part effect refusal on '+$role)}
            }
            if($DayResources -and $log -notmatch ('SMOKE_SOURCE273_DAY_RESOURCES_COMPLETE role='+$role+' bodies=8 factoryFX=4 actorAdmission=0')){throw ('Missing native Day resource proof: '+$role)}
            $frameNames=if($Shulk112){@('chooser','shulk112_0_setup','shulk112_0_combat','shulk112_0_paused','shulk112_0_retired','shulk112_1_setup','shulk112_1_combat','shulk112_1_paused','shulk112_1_retired','shulk112_complete')}elseif($Npc4){@('chooser','npc4_setup','npc4_combat','npc4_paused','npc4_retired','npc4_complete')}elseif($Source110){@('chooser','source110_0','source110_1','source110_2','source110_3','source110_4','source110_5','source110_6','source110_7','source110_tap_paused','source110_paused','source110_complete')}elseif($Furnace41){@('chooser','furnace41_matrix','furnace41_setup','furnace41_mixed','furnace41_held','furnace41_moved','furnace41_held_retired','furnace41_complete')}elseif($Mutable1425){@('chooser','mutable1425_setup','mutable1425_growing','mutable1425_fear','mutable1425_retired','mutable1425_complete')}elseif($Spruce36){@('chooser','spruce36_setup','spruce36_shot','spruce36_combat','spruce36_paused','spruce36_retired','spruce36_complete')}elseif($Three1055){@('chooser','three1055_setup','three1055_children','three1055_paused','three1055_retired','three1055_complete')}elseif($Eat41){if($Eat41Plant-eq 1024){@('chooser','eat41_setup','eat41_bitten','eat41_pause','eat41_resumed','eat41_complete')}else{@('chooser','passive41_setup','passive41_pause','passive41_resumed','passive41_combat','passive41_complete')}}elseif($Jackson291){@('chooser','cohort','blend','summon','dance','contact','death','paused')}elseif($Lesson1315){@('13_chooser','13_nut','13_tallnut','13_damaged','13_recover_fx','13_complete','15_chooser','15_prepared','15_combat','15_hp','15_cleared','15_complete')}elseif($Lesson78){@('7_chooser','7_prepared','7_gift_held','7_gift_used','7_enemy','7_defense','7_complete','8_chooser','8_prepared','8_cards','8_dying','8_bucket_held','8_iron','8_complete')}elseif($Lesson4Victory){@('chooser','opening','prepared','defenses','held','moved','complete','battle','finalwave','trophy','trophy_clicked','next5_chooser')}elseif($FieldBiomes){@('night_chooser','night_source','pool_chooser','pool_water','pool_paused','pool_resumed','fog_chooser','fog_water','fog_paused','fog_resumed','roof_chooser','roof_source','day_chooser','day_initial','day_client_fusion','day_host_native','day_complete')}elseif($Adventure56){@('level5_chooser','level5_initial','level5_purchases','level5_sun','level5_clienttool','level5_firstwaves','level5_paused','level6_chooser','level6_initial','level6_purchases','level6_sun','level6_clienttool','level6_firstwaves','level6_paused')}elseif($DayLimbs){@('case0_chooser','case0_cohort','case0_resource5033','case0_resource5035','case0_resource5037','case0_paused','case1_chooser','case1_cohort','case1_resource5063','case1_resource5064','case1_resource5065','case1_paused','case2_chooser','case2_cohort','case2_resource5059','case2_resource5011','case2_resource5010','case2_paused','case3_chooser','case3_cohort','case3_resource5059','case3_lethal','case3_paused')}elseif($Lesson4){@('chooser','opening','prepared','held','moved','complete')}elseif($PoleActors){@('chooser','cohort','jump','star','landed','paused')}elseif($GrassFamilies284){@('chooser','cohort','jump','backups','armor','paused')}elseif($DayCombat){@('combat0_chooser','combat0_start','combat0_chain21','combat0_chain22','combat0_chain23','combat0_chain2','combat1_chooser','combat1_start','combat1_bucket','combat2_chooser','combat2_start','combat2_armor107','combat2_hit11','combat2_bucket')}elseif($DayActors){@('chooser','cohort','moved','shots','paused')}elseif($Victory){@('chooser','initial','missions','defenses','gatling','battle','trophy','trophy_clicked','next2_chooser')}elseif($SolarShots){@('chooser','initial','missions','gatling','solar')}else{@('chooser','initial','missions','gatling','firstwave','paused')}
            if($Night10){$frameNames=@('chooser','stack','mixed','paused')}elseif($Puff280){$frameNames=@('chooser','day_actor','puffs','paused')}
            foreach($suffix in $frameNames){
                $prefix=if($Jackson291){'fusion_jackson291_'}elseif($Lesson1315){'fusion_lesson1315_288_'}elseif($Lesson78){'fusion_lesson78_278_'}elseif($FieldBiomes){'fusion_field277_'}elseif($Adventure56){'fusion_adventure56_277_'}elseif($DayLimbs){'fusion_limbs276_'}elseif($Lesson4){'fusion_lesson4_275_'}elseif($PoleActors){'fusion_pole275_'}elseif($GrassFamilies284){'fusion_grass284_'}elseif($DayActors){'fusion_day274_'}else{'fusion_source273_'}
                if($Night10){$prefix='fusion_puff280_night_'}elseif($Puff280){$prefix='fusion_puff280_'}
                $frame=Join-Path $root ($prefix+$suffix+'.bmp')
                if(!(Test-Path -LiteralPath $frame -PathType Leaf)){throw ('Missing native frame '+$frame)}
                $frames+=$frame
            }
        }
        if($Shulk112){if((Assert-Shulk112Peer $hostText host)-ne (Assert-Shulk112Peer $clientText client)){throw 'Shulk112 peer canonical generation/paused fields/leaf identity differ.'}}
        if($Npc4){if((Assert-Npc4Peer $hostText host $Npc4Group)-ne (Assert-Npc4Peer $clientText client $Npc4Group)){throw 'Npc4 peer full-generation canonical/reward proof differs.'}}
        if($Source110){if((Assert-Source110Peer $hostText host)-ne (Assert-Source110Peer $clientText client)){throw 'Source110 canonical actor/target/replacement/pause proof differs.'}}
        if($Furnace41){if((Assert-Furnace41Peer $hostText host)-ne (Assert-Furnace41Peer $clientText client)){throw 'Furnace41 canonical generation/matrix/setup pause states differ.'}}
        if($Mutable1425){if((Assert-Mutable1425Peer $hostText host)-ne (Assert-Mutable1425Peer $clientText client)){throw 'Mutable1425 canonical generation/growth/fear pause states differ.'}}
        if($Spruce36){if((Assert-Spruce36Peer $hostText host)-ne (Assert-Spruce36Peer $clientText client)){throw 'Spruce36 peer full-generation/HP/first projectile state differs.'}}
        if($Three1055){if((Assert-Three1055Peer $hostText host)-ne (Assert-Three1055Peer $clientText client)){throw 'Three1055 peer canonical children/source state differs.'}}
        if($Eat41){if($Eat41Plant-eq 1024){if((Assert-Eat41Peer $hostText host)-ne (Assert-Eat41Peer $clientText client)){throw 'Eat41 peer generation/pause state differs.'}}elseif((Assert-Passive3Peer $hostText host $Eat41Plant)-ne (Assert-Passive3Peer $clientText client $Eat41Plant)){throw 'Passive3 peer generation/pause/combat state differs.'}}
        if($GrassFamilies284){
            foreach($phase in @('INITIAL','PASSIVE','BACKUPS','RAGE','FOOT_SETUP','ARMOR','RETIRED','COMPLETE')){
                $pattern='SMOKE_GRASS284_PROOF role=\w+ phase='+$phase+' hash=([0-9a-f]{8})\b'
                $hostHash=[regex]::Match($hostText,$pattern).Groups[1].Value;$clientHash=[regex]::Match($clientText,$pattern).Groups[1].Value
                if(!$hostHash -or $hostHash -ne $clientHash){throw ('Grass canonical/set proof differs for '+$phase)}
            }
        }
        if($Jackson291){
            foreach($phase in @('INITIAL','BLEND','SUMMON','CLOSURE_READY','CLOSURE','CONTACT_READY','CONTACT','DEATH','RETIRED','COMPLETE')){
                $pattern='SMOKE_JACKSON291_PROOF role=\w+ phase='+$phase+' hash=([0-9a-f]{8})\b'
                $hostHash=[regex]::Match($hostText,$pattern).Groups[1].Value;$clientHash=[regex]::Match($clientText,$pattern).Groups[1].Value
                if(!$hostHash -or $hostHash -ne $clientHash){throw ('Jackson canonical/set proof differs for '+$phase)}
            }
            $cue=[regex]::Match($hostText,'Fusion source sound284 produced source=69 native=(\d+) volume=0[.]5 role=host')
            if(!$cue.Success -or $clientText -notmatch ('Fusion source sound284 received native='+$cue.Groups[1].Value+' volume=0[.]5 source66=0 role=client')){throw 'Missing reliable Jackson source69 receipt on client.'}
        }
        $tx=@(Get-SnapshotHashes -Text $hostText -Marker SMOKE_SNAPSHOT_TX)
        $rx=@(Get-SnapshotHashes -Text $clientText -Marker SMOKE_SNAPSHOT_APPLIED)
        $common=@($rx | Where-Object {$tx -contains $_} | Select-Object -Unique)
        if($common.Count -lt 16){throw 'Insufficient common source snapshots.'}
        if((Get-FileHash -LiteralPath $GameExe).Hash -ne $exeSha){throw 'Executable changed during source smoke.'}
    }catch{$failure=$_.Exception.Message}
}
Ensure-Directory $runDir
[ordered]@{status=$(if($failure){'fail'}else{'pass'});error=$failure;fixture=$sourceScenario273;sha256=$exeSha;common=$common.Count;frames=$frames;sourceFullCampaign=$false;owned_cleanup=[bool]($clientStopped -and $hostStopped)} | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $runDir 'summary.json') -Encoding utf8
if($failure){Write-SmokeStatus ('FAIL SourceAdventure273: '+$failure);exit 1}
Write-SmokeStatus ('PASS '+$sourceScenario273+', common='+$common.Count+' frames='+$frames.Count)
exit 0
