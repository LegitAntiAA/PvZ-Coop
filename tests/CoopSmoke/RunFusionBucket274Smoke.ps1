#requires -Version 5.1
[CmdletBinding()]
param([string]$GameExe='', [string]$ArtifactsRoot='', [ValidateRange(180,600)][int]$TimeoutSeconds=240,[switch]$OwnershipP0,[switch]$FunctionsOnly)

function Assert-OwnershipP0Peer([string]$Text,[string]$Role){
 if($Text-match 'SMOKE_FAIL|TRACE_EVIDENCE_INCOMPLETE|TRACE_QUEUE_OVERFLOW|seq-gap|snapshot[^\r\n]*reject'){throw 'OwnershipP0 incomplete/rejected evidence.'}
 $refs=@();$kinds=@(1043,1043,1136,3);$owners=@(0,1,0,1)
 for($i=0;$i-lt 4;$i++){
  $b=[regex]::Match($Text,('SMOKE_OWNERSHIP_BASELINE role='+$Role+' index='+$i+' kind='+$kinds[$i]+' id=([1-9]\d*) token=([1-9]\d*) owner='+$owners[$i]+' hp=([1-9]\d*) packet=0 first=65535 second=65535 freeFactory=1 postBirthWrites=0'))
  if(!$b.Success){throw "OwnershipP0 full-owned baseline missing index$i"};$refs+=@{id=$b.Groups[1].Value;token=$b.Groups[2].Value;hp=$b.Groups[3].Value}
  $d=[regex]::Match($Text,('SMOKE_OWNERSHIP_DRAW role='+$Role+' kind='+$kinds[$i]+' id='+$refs[$i].id+' token='+$refs[$i].token+' owner='+$owners[$i]+' alpha=(\d+) actualNativeDraw=1'));if(!$d.Success-or [int]$d.Groups[1].Value-lt 16){throw 'OwnershipP0 actual owned draw missing.'}
 }
 $final=@()
 for($i=0;$i-lt 4;$i++){
  $kind=if($i-lt 2){1043}elseif($i-eq 2){1137}else{1029};$owner=if($i-eq 3){255}else{$owners[$i]};$parent=if($i-eq 2){1136}else{65535};$money=if($i-lt 2){3000}else{1000}
  $m=[regex]::Match($Text,('SMOKE_OWNERSHIP_OPERATION role='+$Role+' op='+$i+' id=([1-9]\d*) token=([1-9]\d*) kind='+$kind+' owner='+$owner+' first='+$parent+' second=65535 packet=0 hp=([1-9]\d*) maxHP=([1-9]\d*) ledger='+$money+' sameOrFreshAsContract=1'))
  if(!$m.Success-or $m.Groups[3].Value-ne $m.Groups[4].Value){throw 'OwnershipP0 operation source HP/provenance/economy differs.'}
  if($i-lt 2){if($m.Groups[1].Value-ne $refs[$i].id-or $m.Groups[2].Value-ne $refs[$i].token-or $m.Groups[3].Value-ne $refs[$i].hp){throw 'Doom operation changed generation/HP.'}
   if($Text-notmatch ('SMOKE_OWNERSHIP_PHASE role='+$Role+' op='+$i+' id='+$refs[$i].id+' token='+$refs[$i].token+' owner='+$owners[$i]+' shoot=[0-9.eE+-]+ ghost='+$(if($Role-eq 'client'){1}else{0})+' canonicalPhaseObserved=1')){throw 'Actual canonical shooting phase/hydration missing.'}
   if($Text-notmatch ('SMOKE_OWNERSHIP_FX role='+$Role+' op='+$i+' actor='+$refs[$i].id+' token='+$refs[$i].token+' effect=\d+ system=[1-9]\d* realAllocation=1')){throw 'Doom real FX receipt missing.'}
   if($Role-eq 'host'-and $Text-notmatch ('Fusion native DoomFume activate id='+$refs[$i].id+' cooldown=6000 tick=\d+')){throw 'Real DoomFume activation callback missing.'}
  }elseif($m.Groups[1].Value-eq $refs[$i].id-or $m.Groups[2].Value-eq $refs[$i].token){throw 'Replacement must have new UID and generation.'}
  $final+=($m.Groups[1].Value+':'+$m.Groups[2].Value)
 }
 $held=[regex]::Match($Text,('SMOKE_OWNERSHIP_BUCKET_HELD role='+$Role+' id=([1-9]\d*) token=([1-9]\d*) claimSlot=0 targetOwner=1 actualClaim=1'));if(!$held.Success){throw 'Actual Bucket claim/hydration missing.'}
 if($Role-eq 'host'){
  foreach($entry in @(@{slot=1;action=11;count=1},@{slot=0;action=11;count=1},@{slot=1;action=12;count=1},@{slot=0;action=13;count=1},@{slot=0;action=14;count=1})){
   if([regex]::Matches($Text,('Fusion native command slot='+$entry.slot+' action='+$entry.action+' sequence=\d+ applied=1\b')).Count-ne $entry.count){throw 'Expected real host command application count differs.'}
  }
  if([regex]::Matches($Text,'Fusion native command slot=1 action=11 sequence=\d+ applied=0\b').Count-ne 1){throw 'One real invalid-token rejection required.'}
  if($Text-notmatch ('Fusion native Money action old=1136 result=1137 plant='+($final[2]-split ':')[0]+' fee=2000 before=3000 after=1000 sunItems=4 upgrade=1 slot=1 tick=\d+')){throw 'Actual shared-money upgrade/debit missing.'}
  if($Text-notmatch ('Fusion equipment receiver plant='+$refs[3].id+' type=0 replacement=1029 recover=0 sun=0 tick=\d+')){throw 'Actual cross-owner Bucket receiver missing.'}
  if([regex]::Matches($Text,('Fusion equipment retire coin='+$held.Groups[1].Value+' token='+$held.Groups[2].Value+' sourceDie=0 tick=\d+')).Count-ne 1){throw 'Bucket was not consumed exactly once.'}
 }else{
  foreach($op in @(0,2)){if($Text-notmatch ('SMOKE_OWNERSHIP_CLICK role=client op='+$op+' kind=\d+ id='+$refs[$op].id+' token='+$refs[$op].token+' targetOwner=0 actingSlot=1 SDL=1')){throw 'Real client cross-owner SDL input missing.'}}
  if($Text-notmatch ('SMOKE_OWNERSHIP_NEGATIVE role=client reason=badtoken id='+$refs[0].id+' wrongToken=[1-9]\d* realSubmit=1')){throw 'Real invalid token submission missing.'}
 }
 if($Role-eq 'host'){foreach($op in @(1,3)){if($Text-notmatch ('SMOKE_OWNERSHIP_CLICK role=host op='+$op+' kind=\d+ id='+$refs[$op].id+' token='+$refs[$op].token+' targetOwner=1 actingSlot=0 SDL=1')){throw 'Real host cross-owner SDL input missing.'}}}
 $pause=[regex]::Match($Text,('SMOKE_OWNERSHIP_PAUSE role='+$Role+' state=([0-9a-f]{8}) canonicalShared=1 frozen=1'));if(!$pause.Success){throw 'Actual final pause state missing.'}
 if($Text-notmatch ('SMOKE_OWNERSHIP_COMPLETE role='+$Role+' crossDoom=2 crossMoney=1 crossBucket=1 badTokenRejected=1 statWrites=0 clockWrites=0 RNGWrites=0 ownerWritesAfterBirth=0 acquisition=NotExecuted')){throw 'Ownership completion missing.'}
 return ((($refs|ForEach-Object {$_.id+':'+$_.token})-join ',')+';'+($final-join ',')+';'+$held.Groups[1].Value+':'+$held.Groups[2].Value+';'+$pause.Groups[1].Value)
}

if($FunctionsOnly){return}
$ErrorActionPreference='Stop'
$repoPath=[IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..\..'))
$protocolMatch=[regex]::Match((Get-Content -LiteralPath (Join-Path $repoPath 'Lawn/Net/NetCommon.cpp') -Raw),'NET_PROTOCOL_VERSION\s*=\s*(\d+)');if(!$protocolMatch.Success){throw 'Cannot read current protocol.'};$currentProtocol=[int]$protocolMatch.Groups[1].Value
if(!$GameExe){$GameExe=Join-Path $repoPath 'build\ReleaseGOTY_Win32\bin\PlantsVsZombies.exe'}
if(!$ArtifactsRoot){$ArtifactsRoot=Join-Path $repoPath $(if($OwnershipP0){'work\fusion\v41\ownership-p0'}else{'work\fusion\stage274\bucket'})}
. (Join-Path $PSScriptRoot 'RunCoopSmoke.ps1') -FunctionsOnly -Background -GameExe $GameExe -ArtifactsRoot $ArtifactsRoot -TimeoutSeconds $TimeoutSeconds -HostWindowWidth 1066 -ClientWindowWidth 800
$GameExe=Get-NormalizedPath $GameExe
$gameDir=Split-Path -Parent $GameExe
$exeSha=(Get-FileHash -LiteralPath $GameExe).Hash
$runId=[Guid]::NewGuid().ToString('N')
$runDir=Join-Path (Get-NormalizedPath $ArtifactsRoot) ('run_'+$runId)
$hostDir=Join-Path $runDir 'host';$clientDir=Join-Path $runDir 'client'
$hostLogs=Join-Path $hostDir 'logs';$clientLogs=Join-Path $clientDir 'logs'
$hostProcess=$null;$clientProcess=$null;$failure='';$frames=@();$common=@();$environment=@{}
foreach($entry in @(Get-ChildItem Env: | Where-Object Name -like 'PVZ_COOP_SMOKE_FUSION_*')){$environment[$entry.Name]=$entry.Value}
foreach($name in @('PVZ_COOP_SMOKE_FUSION_NATIVE','PVZ_COOP_SMOKE_FUSION_EQUIPMENT268','PVZ_COOP_SMOKE_FUSION_BUCKET274','PVZ_COOP_SMOKE_HIDE_CONTROL_CHAT','PVZ_COOP_SMOKE_FUSION_OWNERSHIP_P0','PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY')){
    $environment[$name]=[Environment]::GetEnvironmentVariable($name,'Process')
}
try{
    if(@(Get-CimInstance Win32_Process -Filter "Name='PlantsVsZombies.exe'").Count){throw 'An existing game is running; it will not be touched.'}
    $port=Get-FreeLoopbackPort
    $soundCache=Join-Path $repoPath 'work\fusion\batch40-269\smoke-cached-sounds'
    $stamp=Join-Path $soundCache 'main-pak.sha256'
    $cacheValid=(Test-Path -LiteralPath $stamp) -and ([IO.File]::ReadAllText($stamp).Trim() -eq (Get-FileHash -LiteralPath (Join-Path $gameDir 'main.pak')).Hash)
    foreach($role in @('host','client')){
        $root=if($role -eq 'host'){$hostDir}else{$clientDir}
        $width=if($role -eq 'host'){1066}else{800}
        $appDir=Join-Path $root 'appdata';$logDir=Join-Path $root 'logs'
        Ensure-Directory $appDir;Ensure-Directory $logDir
        if($cacheValid){$destination=Join-Path $appDir 'cached';Ensure-Directory $destination;Copy-Item -LiteralPath (Join-Path $soundCache 'sounds') -Destination $destination -Recurse}
        Write-CoopConfig -Path (Join-Path $root 'coop.ini') -Nickname ('Bucket274'+$role) -WindowWidth $width -WindowHeight 600
        Write-SmokeManifest -Path (Join-Path $root 'smoke.ini') -Role $role -Nickname ('Bucket274'+$role) -AppDataDirectory $appDir -ConfigPath (Join-Path $root 'coop.ini') -LogDirectory $logDir -ResultPath (Join-Path $root 'result.json') -SelectedPort $port -SelectedMode fusion_validation -SelectedLevel 1 -SelectedSeed 424242 -SelectedTimeoutMs ($TimeoutSeconds*1000) -RequiredSnapshots 8 -SelectedSkipIntro 0
    }
    foreach($name in $environment.Keys){[Environment]::SetEnvironmentVariable($name,$null,'Process')}
    $env:PVZ_COOP_SMOKE_FUSION_NATIVE='1';$env:PVZ_COOP_SMOKE_FUSION_EQUIPMENT268='1';if($OwnershipP0){$env:PVZ_COOP_SMOKE_FUSION_OWNERSHIP_P0='1';$env:PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY='1'}else{$env:PVZ_COOP_SMOKE_FUSION_BUCKET274='1'};$env:PVZ_COOP_SMOKE_HIDE_CONTROL_CHAT='1'
    Write-SmokeStatus ('Bucket274 owned hidden pair: '+$runDir)
    $hostProcess=Start-SmokeProcess -Executable $GameExe -WorkingDirectory $gameDir -ManifestPath (Join-Path $hostDir 'smoke.ini') -Role host -RunId $runId -EnableUnicodeChat $false
    Save-PidLedger -Path (Join-Path $runDir 'pids.json') -Executable $GameExe -HostProcess $hostProcess -ClientProcess $null
    Wait-ForLogPattern -LogDirectory $hostLogs -Pattern ('(?im)host listening port='+$port+'\b') -Process $hostProcess -Role host -TimeoutSeconds 120
    $clientProcess=Start-SmokeProcess -Executable $GameExe -WorkingDirectory $gameDir -ManifestPath (Join-Path $clientDir 'smoke.ini') -Role client -RunId $runId -EnableUnicodeChat $false
    Save-PidLedger -Path (Join-Path $runDir 'pids.json') -Executable $GameExe -HostProcess $hostProcess -ClientProcess $clientProcess
    $results=@(Wait-ForResults -HostResultPath (Join-Path $hostDir 'result.json') -ClientResultPath (Join-Path $clientDir 'result.json') -HostProcess $hostProcess -ClientProcess $clientProcess -HostLogDirectory $hostLogs -ClientLogDirectory $clientLogs -TimeoutSeconds $TimeoutSeconds)
    if($results.Count -ne 2 -or @($results | Where-Object {$_.status -ne 'pass' -or $_.protocol -ne $currentProtocol}).Count){throw 'Both native peers must pass using current source protocol.'}
    foreach($role in @('host','client')){ $logs=if($role-eq 'host'){$hostLogs}else{$clientLogs};$process=if($role-eq 'host'){$hostProcess}else{$clientProcess};Wait-ForLogPattern -LogDirectory $logs -Pattern ($(if($OwnershipP0){'SMOKE_OWNERSHIP_COMPLETE role='}else{'SMOKE_BUCKET274_COMPLETE role='})+$role+'\b') -Process $process -Role $role -TimeoutSeconds 10 }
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
            if($log -match 'SMOKE_FAIL|native Fusion snapshot (encode|preflight) rejected|seq-gap'){throw ('Bucket rejection or failed input on '+$role)}
            if($OwnershipP0){[void](Assert-OwnershipP0Peer $log $role)}elseif($log -notmatch ('SMOKE_BUCKET274_COMPLETE role='+$role+'\b')){throw ('Missing Bucket274 proof: '+$role)}
            $suffixes=if($OwnershipP0){@('ownership_chooser','ownership_before','ownership_paused','ownership_op0','ownership_op1','ownership_op2','ownership_op3','ownership_final','ownership_complete')}else{@('chooser','before','flight','complete')}
            foreach($suffix in $suffixes){
                $frame=Join-Path $root ('fusion_equipment268_'+$(if($OwnershipP0){0}else{3})+'_'+$suffix+'.bmp')
                if(!(Test-Path -LiteralPath $frame -PathType Leaf)){throw ('Missing native frame '+$frame)}
                $frames+=$frame
            }
        }
        if($OwnershipP0-and (Assert-OwnershipP0Peer $hostText host)-ne (Assert-OwnershipP0Peer $clientText client)){throw 'Ownership peer generations/provenance/claim/pause differ.'}
        $tx=@(Get-SnapshotHashes -Text $hostText -Marker SMOKE_SNAPSHOT_TX)
        $rx=@(Get-SnapshotHashes -Text $clientText -Marker SMOKE_SNAPSHOT_APPLIED)
        $common=@($rx | Where-Object {$tx -contains $_} | Select-Object -Unique)
        if($common.Count -lt 16){throw 'Insufficient common Bucket snapshots.'}
        if((Get-FileHash -LiteralPath $GameExe).Hash -ne $exeSha){throw 'Executable changed during Bucket smoke.'}
    }catch{$failure=$_.Exception.Message}
}
Ensure-Directory $runDir
[ordered]@{status=$(if($failure){'fail'}else{'pass'});error=$failure;fixture=$(if($OwnershipP0){'OwnershipP0'}else{'Bucket274'});sha256=$exeSha;common=$common.Count;frames=$frames;owned_cleanup=[bool]($clientStopped -and $hostStopped)} | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $runDir 'summary.json') -Encoding utf8
if($failure){Write-SmokeStatus ('FAIL Bucket274: '+$failure);exit 1}
Write-SmokeStatus ('PASS Bucket274, common='+$common.Count+' frames='+$frames.Count)
exit 0
