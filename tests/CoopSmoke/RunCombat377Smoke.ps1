#requires -Version 5.1
[CmdletBinding()]
param(
    [string]$GameExe='',
    [string]$RepoPath='',
    [string]$ArtifactsRoot='',
    [ValidateSet('Day','Night','Classic','Puff','Crowd','GiftBush')][string]$Case='Day',
    [ValidateSet(50,150,500)][int]$CrowdCount=50,
    [string]$GeometryRoot='',
    [ValidateSet('capture','check')][string]$GeometryMode='check',
    [switch]$MeshReference,
    [switch]$MeshVerify,
    [switch]$FriendlyParity,
    [switch]$PeaSunflower,
    [ValidateRange(90,600)][int]$TimeoutSeconds=300,
    [uint32]$Seed=424242
)
$ErrorActionPreference='Stop'
if(!$RepoPath){$RepoPath=(Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '../..')).Path}
$RepoPath=[IO.Path]::GetFullPath($RepoPath)
if(!$GameExe){$GameExe=Join-Path $RepoPath 'build/ReleaseGOTY_Win32/bin/PlantsVsZombies.exe'}
if(!$ArtifactsRoot){$ArtifactsRoot=Join-Path $RepoPath 'work/fusion/stage377/combat377'}
$combatCase=$Case;$combatSeed=$Seed;$combatArtifacts=$ArtifactsRoot;$combatCrowdCount=$CrowdCount
$combatGeometryRoot=$GeometryRoot;$combatGeometryMode=$GeometryMode
$combatMeshReference=$MeshReference;$combatMeshVerify=$MeshVerify
$combatFriendlyParity=[bool]$FriendlyParity
$protocolMatch=[regex]::Match((Get-Content -LiteralPath (Join-Path $RepoPath 'Lawn/Net/NetCommon.cpp') -Raw),'NET_PROTOCOL_VERSION\s*=\s*(\d+)')
if(!$protocolMatch.Success){throw 'Cannot read current protocol from NetCommon.cpp.'}
$expectedProtocol=[int]$protocolMatch.Groups[1].Value
. (Join-Path $RepoPath 'tests/CoopSmoke/RunCoopSmoke.ps1') -FunctionsOnly -Background -GameExe $GameExe `
    -ArtifactsRoot $ArtifactsRoot -TimeoutSeconds $TimeoutSeconds -Seed $Seed -HostWindowWidth 1066 -ClientWindowWidth 800
$Case=$combatCase;$Seed=$combatSeed;$ArtifactsRoot=$combatArtifacts;$CrowdCount=$combatCrowdCount
$GeometryRoot=$combatGeometryRoot;$GeometryMode=$combatGeometryMode
$MeshReference=$combatMeshReference;$MeshVerify=$combatMeshVerify
$FriendlyParity=$combatFriendlyParity
if($MeshReference -and $MeshVerify){throw 'Use mesh stream verification on the batched path; measure reference mode separately.'}
$GameExe=Get-NormalizedPath $GameExe;$gameDir=Split-Path -Parent $GameExe
$exeHash=(Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash
$runId=[guid]::NewGuid().ToString('N');$runDir=Join-Path (Get-NormalizedPath $ArtifactsRoot) ($Case+'_'+$runId)
$hostDir=Join-Path $runDir 'host';$clientDir=Join-Path $runDir 'client'
$hostLogs=Join-Path $hostDir 'logs';$clientLogs=Join-Path $clientDir 'logs'
$hostProcess=$null;$clientProcess=$null;$failure='';$frames=@();$common=@();$environment=@{};$crowdMetrics=@();$crowdWindowTexts=@{}
foreach($entry in @(Get-ChildItem Env: | Where-Object Name -like 'PVZ_COOP_SMOKE_*')){$environment[$entry.Name]=$entry.Value}
foreach($name in @('PVZ_COOP_SMOKE_FUSION_NATIVE','PVZ_COOP_SMOKE_COMBAT377','PVZ_COOP_SMOKE_COMBAT377_CASE','PVZ_COOP_SMOKE_HIDE_CONTROL_CHAT','PVZ_COOP_SMOKE_COMBAT377_CROWD_COUNT','PVZ_COOP_SMOKE_FUSION_PERF377','PVZ_COOP_SMOKE_POSE377_MODE','PVZ_COOP_SMOKE_POSE377_DIRECTORY')){
    if(!$environment.ContainsKey($name)){$environment[$name]=$null}
}
foreach($name in @('PVZ_COOP_SMOKE_FUSION_MESH_REFERENCE377','PVZ_COOP_SMOKE_FUSION_MESH_VERIFY377','PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY')){if(!$environment.ContainsKey($name)){$environment[$name]=$null}}
if(!$environment.ContainsKey('PVZ_COOP_SMOKE_COMBAT377_PEA_SUNFLOWER')){$environment['PVZ_COOP_SMOKE_COMBAT377_PEA_SUNFLOWER']=$null}
if(!$environment.ContainsKey('PVZ_COOP_SMOKE_FUSION_FRIENDLY_PARITY377')){$environment['PVZ_COOP_SMOKE_FUSION_FRIENDLY_PARITY377']=$null}
try{
    if(@(Get-CimInstance Win32_Process -Filter "Name='PlantsVsZombies.exe'").Count){throw 'An existing game is running; this runner will not touch it.'}
    $port=Get-FreeLoopbackPort
    foreach($name in $environment.Keys){[Environment]::SetEnvironmentVariable($name,$null,'Process')}
    if($GeometryRoot){$env:PVZ_COOP_SMOKE_POSE377_MODE=$GeometryMode;$env:PVZ_COOP_SMOKE_POSE377_DIRECTORY=[IO.Path]::GetFullPath($GeometryRoot)}
    if($MeshReference){$env:PVZ_COOP_SMOKE_FUSION_MESH_REFERENCE377='1'}
    if($MeshVerify){$env:PVZ_COOP_SMOKE_FUSION_MESH_VERIFY377='1'}
    if($FriendlyParity){$env:PVZ_COOP_SMOKE_FUSION_FRIENDLY_PARITY377='1'}
    if($PeaSunflower){if($Case-ne'Crowd'){throw 'PeaSunflower visual extension requires the bounded Crowd fixture.'};$env:PVZ_COOP_SMOKE_COMBAT377_PEA_SUNFLOWER='1'}
    $env:PVZ_COOP_SMOKE_COMBAT377='1';$env:PVZ_COOP_SMOKE_COMBAT377_CASE=$Case;$env:PVZ_COOP_SMOKE_HIDE_CONTROL_CHAT='1'
    if($Case -eq 'Crowd'){$env:PVZ_COOP_SMOKE_COMBAT377_CROWD_COUNT=[string]$CrowdCount;$env:PVZ_COOP_SMOKE_FUSION_PERF377='1';$env:PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY='1'}
    if($Case -ne 'Classic'){$env:PVZ_COOP_SMOKE_FUSION_NATIVE='1'}
    $mode=if($Case -eq 'Classic'){'adventure'}else{'fusion_validation'}
    foreach($role in @('host','client')){
        $root=if($role -eq 'host'){$hostDir}else{$clientDir};$width=if($role -eq 'host'){1066}else{800}
        $logDir=Join-Path $root 'logs';$appData=Join-Path $root 'appdata'
        Ensure-Directory $logDir;Ensure-Directory $appData
        Write-CoopConfig -Path (Join-Path $root 'coop.ini') -Nickname ('C377'+$role) -WindowWidth $width -WindowHeight 600
        Write-SmokeManifest -Path (Join-Path $root 'smoke.ini') -Role $role -Nickname ('C377'+$role) `
            -AppDataDirectory $appData -ConfigPath (Join-Path $root 'coop.ini') -LogDirectory $logDir -ResultPath (Join-Path $root 'result.json') `
            -SelectedPort $port -SelectedMode $mode -SelectedLevel 1 -SelectedSeed $Seed -SelectedTimeoutMs ($TimeoutSeconds*1000) -RequiredSnapshots 8 -SelectedSkipIntro 0
    }
    Write-SmokeStatus ('Combat377 owned pair case='+$Case+' protocol='+$expectedProtocol+' artifacts='+$runDir)
    $hostProcess=Start-SmokeProcess -Executable $GameExe -WorkingDirectory $gameDir -ManifestPath (Join-Path $hostDir 'smoke.ini') -Role host -RunId $runId -EnableUnicodeChat $false
    Save-PidLedger -Path (Join-Path $runDir 'pids.json') -Executable $GameExe -HostProcess $hostProcess -ClientProcess $null
    Wait-ForLogPattern -LogDirectory $hostLogs -Pattern ('(?im)host listening port='+$port+'\b') -Process $hostProcess -Role host -TimeoutSeconds 90
    $clientProcess=Start-SmokeProcess -Executable $GameExe -WorkingDirectory $gameDir -ManifestPath (Join-Path $clientDir 'smoke.ini') -Role client -RunId $runId -EnableUnicodeChat $false
    Save-PidLedger -Path (Join-Path $runDir 'pids.json') -Executable $GameExe -HostProcess $hostProcess -ClientProcess $clientProcess
    $results=@(Wait-ForResults -HostResultPath (Join-Path $hostDir 'result.json') -ClientResultPath (Join-Path $clientDir 'result.json') `
        -HostProcess $hostProcess -ClientProcess $clientProcess -HostLogDirectory $hostLogs -ClientLogDirectory $clientLogs -TimeoutSeconds $TimeoutSeconds)
    if($results.Count -ne 2){throw 'Expected two actual peer results.'}
    foreach($result in $results){
        $samples=if($result.role -eq 'host'){[int]$result.snapshotsSent}else{[int]$result.snapshotsApplied}
        if($result.status -ne 'pass' -or $result.protocol -ne $expectedProtocol -or $result.mode -ne $mode -or $samples -lt 8){throw 'Peer status/protocol/mode/snapshot requirement failed.'}
    }
}catch{$failure=$_.Exception.Message}
finally{
    foreach($name in $environment.Keys){[Environment]::SetEnvironmentVariable($name,$environment[$name],'Process')}
    $clientStopped=Stop-OwnedProcess -Process $clientProcess -Role client
    $hostStopped=Stop-OwnedProcess -Process $hostProcess -Role host
    if(!$clientStopped -or !$hostStopped){$failure+=' Owned process cleanup failed.'}
}
if(!$failure){try{
    Add-Type -AssemblyName System.Drawing
    $hostText=Get-CombinedLogText $hostLogs;$clientText=Get-CombinedLogText $clientLogs;$peerRefs=@()
    foreach($role in @('host','client')){
        $text=if($role -eq 'host'){$hostText}else{$clientText};$root=if($role -eq 'host'){$hostDir}else{$clientDir};$width=if($role -eq 'host'){1066}else{800}
        if($text -match 'SMOKE_FAIL|SMOKE_STOPPED|seq-gap|native Fusion snapshot (encode|preflight) rejected|secondWorld=1'){throw ('Native failure on '+$role)}
        if($MeshVerify -and $Case -ne 'Classic'){
            $meshProofs=@([regex]::Matches($text,'FUSION_MESH377_STREAM checked=(\d+) failed=(\d+) triangles=(\d+) submits=(\d+) expected=(\d+) submitted=(\d+) reference=0'))
            if(!$meshProofs.Count){throw ('No actual mesh verification on '+$role)}
            foreach($proof in $meshProofs){if($proof.Groups[2].Value -ne '0' -or $proof.Groups[5].Value -ne $proof.Groups[6].Value){throw ('Mesh stream mismatch on '+$role)}}
        }
        if($FriendlyParity -and $role -eq 'host' -and $Case -ne 'Classic'){
            $hintProofs=@([regex]::Matches($text,'FUSION_FRIENDLY_HINT377 [^\r\n]*parityChecks=([1-9]\d*) mismatches=(\d+) [^\r\n]*parity=1'))
            if(!$hintProofs.Count){throw 'No actual hostile target parity checks'}
            foreach($proof in $hintProofs){if($proof.Groups[2].Value -ne '0'){throw 'Hostile target parity mismatch'}}
        }
        $complete=[regex]::Match($text,('SMOKE_COMBAT377_COMPLETE role='+$role+' case='+$Case+' [^\r\n]+'))
        if(!$complete.Success -or $complete.Value -notmatch 'postSetupActorWrites=0 RNGWrites=0 clockWrites=0 fullVictory=NotExecuted visualReview=Pending'){throw 'Missing honest bounded completion evidence.'}
        $suffixes=@('complete')
        if($Case -eq 'Day'){
            if($complete.Value -notmatch 'rolling=7 gravity=7 pole=1 eat1011=1 eat1013=1 hpbar=1'){throw 'Day contact/eat/rolling4,5,6/gravity/HP renderer evidence missing.'}
            if($text -notmatch ('SMOKE_COMBAT377_HEALTHBAR role='+$role+' [^\r\n]*actualDrawHealthBar=1 healthPreserved=1 naturalHealing=NotExecuted')){throw 'Actual DrawHealthBar input-preservation proof missing.'}
            $suffixes+=@('before','contact_rolling')
        }elseif($Case -eq 'Night'){
            if($complete.Value -notmatch 'paper1035=1 paper908=1 cold1035=1 cold908=1 armor1=1 armor2=1 armorLost=1'){throw 'Actual Paper5 cold hit or 109 damage stages/armor loss missing.'}
            $suffixes+=@('before','armor109_stage1','armor109_stage2','paper_armor_lost')
        }elseif($Case -eq 'Crowd'){
            if($text -notmatch ('SMOKE_COMBAT377_CROWD_SETUP requested='+$CrowdCount+' npcKind=0 defense1032=5 nut3=5 rows=5 allocator=1024 wireSourceLimit=1024 synthetic=1 authoredCampaign=NotExecuted HPWrites=0 speedWrites=0 clockWrites=0 RNGWrites=0') -and $role-eq 'host'){throw 'Synthetic source factory setup/capacity evidence missing.'}
            $windows=@([regex]::Matches($text,('SMOKE_COMBAT377_CROWD_WINDOW role='+$role+' requested='+$CrowdCount+' wallMs=(\d+) live=(\d+) peak=(\d+) deaths=(\d+) peakShots=(\d+) boardUpdates=(\d+) appUpdates=(\d+) draws=(\d+) snapshots=(\d+) synthetic=1 simulationWrites=0')))
            if(!$windows.Count){throw 'No actual Crowd measurement window.'}
            $last=$windows[-1]
            if([int]$last.Groups[1].Value-lt 20000 -or [int]$last.Groups[6].Value-lt 1 -or [int]$last.Groups[8].Value-lt 1 -or [int]$last.Groups[9].Value-lt 8){throw 'Crowd did not measure twenty wall seconds, live updates/draws and eight snapshots.'}
            if($text -notmatch ('FUSION_PERF377 role='+$role+' [^\r\n]*windowMs=[1-9]\d*')){throw 'Native perf diagnostics were not enabled for both peers.'}
            $windowText=[regex]::Match($text,('(?s)SMOKE_COMBAT377_CROWD_WINDOW_START role='+$role+' requested='+$CrowdCount+'\b.*?SMOKE_COMBAT377_CROWD_WINDOW_END role='+$role+' requested='+$CrowdCount+'\b'))
            if(!$windowText.Success){throw 'Missing bounded actual Crowd measurement markers.'}
            $crowdWindowTexts[$role]=$windowText.Value
            $crowdMetrics+=@{role=$role;wallMs=[int]$last.Groups[1].Value;live=[int]$last.Groups[2].Value;peak=[int]$last.Groups[3].Value;deaths=[int]$last.Groups[4].Value;peakProjectiles=[int]$last.Groups[5].Value;boardUpdates=[int]$last.Groups[6].Value;appUpdates=[int]$last.Groups[7].Value;draws=[int]$last.Groups[8].Value;snapshots=[int]$last.Groups[9].Value}
            $timing=[regex]::Match($text,('SMOKE_COMBAT377_CROWD_FRAME_TIMES role='+$role+' presents=(\d+) gaps=(\d+) p50Ms=([\d.]+) p95Ms=([\d.]+) p99Ms=([\d.]+) maxMs=([\d.]+) over25=(\d+) over50=(\d+) over100=(\d+) source=SDL_after_present'))
            if(!$timing.Success -or [int]$timing.Groups[2].Value-lt 8){throw 'Actual SDL present frame timing evidence missing.'}
            if($MeshVerify -and ($text -notmatch 'FUSION_MESH377_STREAM checked=\d+ failed=0 ' -or $text -match 'FUSION_MESH377_STREAM checked=\d+ failed=[1-9]')){throw 'Mesh primitive stream equivalence failed or was not executed.'}
            $metric=$crowdMetrics[-1]
            $metric.actualPresents=[int]$timing.Groups[1].Value;$metric.frameGaps=[int]$timing.Groups[2].Value
            foreach($pair in @(@('p50Ms',3),@('p95Ms',4),@('p99Ms',5),@('maxMs',6))){$metric[$pair[0]]=[double]::Parse($timing.Groups[$pair[1]].Value,[Globalization.CultureInfo]::InvariantCulture)}
            $metric.over25=[int]$timing.Groups[7].Value;$metric.over50=[int]$timing.Groups[8].Value;$metric.over100=[int]$timing.Groups[9].Value
            $suffixes+=@('before')
        }elseif($Case -eq 'Puff'){
            if($text -notmatch ('SMOKE_COMBAT377_PUFF_COMPLETE role='+$role+' paidClient9=1 paidClient7=1 children=1,6 orderedCols=5,5,5,6,6,7 mainOwnerPacketRandom=Preserved mainAncestry=None childrenShared=1 finalSun=400 CDObserved=2 initialSunWrites=0 HPWrites=0 clockWrites=0 RNGWrites=0 reverse=NotExecuted blocked=NotExecuted otherLayouts=NotExecuted attack=NotExecuted')){throw 'Actual paid Puff spread provenance/economy/order proof missing.'}
            $paid=@([regex]::Matches($text,('SMOKE_COMBAT377_PUFF_PAID role='+$role+' step=(\d) kind=(\d) main=(\d+) token=(\d+) packet=(\d+) owner=1 random=0 ancestry=None sun=(\d+) price=(\d+) CD=750 cooldownObserved=1 hostUsesDelta=(-?\d+) clientUseCounterWire=NotPresent children=(\d+)')))
            if($paid.Count -ne 2){throw 'Expected exactly two paid incoming cards on each peer.'}
            for($i=0;$i -lt 2;++$i){
                if([int]$paid[$i].Groups[1].Value-ne $i -or [int]$paid[$i].Groups[2].Value-ne $(if($i){7}else{9}) -or
                    [int]$paid[$i].Groups[6].Value-ne $(if($i){400}else{475}) -or [int]$paid[$i].Groups[7].Value-ne $(if($i){75}else{25}) -or
                    [int]$paid[$i].Groups[8].Value-ne $(if($role-eq 'host'){1}else{-1}) -or [int]$paid[$i].Groups[9].Value-ne $(if($i){6}else{1})){throw 'Puff canonical paid card/debit/cooldown use differs.'}
            }
            $parents=@([regex]::Matches($text,('SMOKE_COMBAT377_PUFF_PARENT role='+$role+' id=(\d+) token=(\d+) col=(\d+) row=(\d+)')))
            if($parents.Count-ne 4){throw 'Expected exactly four genuine plain6 parent fixtures.'}
            $suffixes+=@('before','spread9','spread7')
        }elseif($Case -eq 'GiftBush'){
            if($complete.Value -notmatch 'source11=1 bush=1 ' -or $complete.Value -notmatch 'bushTrigger=ManualFactorySharedHelper NaturalScheduler=NotExecuted PresentZombie250=NotExecuted economy=NotExecuted'){throw 'GiftBush scope/evidence labels missing.'}
            $bush=@([regex]::Matches($text,('SMOKE_GIFTBUSH377_BUSH role='+$role+' row=0 time=([\d.eE+-]+) loops=0 nativeReanim=1 manualFactoryAndHelper=1 naturalSchedulerBirth=NotExecuted')))
            if($bush.Count-ne 1){throw 'Expected one actual bush animation observation per peer.'}
            $bushTime=[double]::Parse($bush[0].Groups[1].Value,[Globalization.CultureInfo]::InvariantCulture)
            if([double]::IsNaN($bushTime)-or [double]::IsInfinity($bushTime)-or $bushTime-le 0-or $bushTime-ge 1){throw 'Bush was not actively animating between0and1.'}
            $giftVfx=@([regex]::Matches($text,('SMOKE_GIFTBUSH377_VFX role='+$role+' gift=([1-9]\d*) token=([1-9]\d*) retired=1 systems11=1 liveParticles=([1-9]\d*) result=([1-9]\d*) resultToken=([1-9]\d*) resultKind=(\d+) initialFactory=1 acquisition=NotExecuted naturalEvent=1 forcedRNG=0')))
            if($giftVfx.Count-ne 1){throw 'Expected one source11 system with live particles after exact Gift retirement on each peer.'}
            $resultKind=[int]$giftVfx[0].Groups[6].Value
            if($resultKind-gt 32-and $resultKind-ne 256){throw 'Gift result is outside genuine source base roster/free Gift fallback.'}
            if($role-eq 'host'){
                $use=@([regex]::Matches($text,('Fusion More269 Present id='+$giftVfx[0].Groups[1].Value+' selected=(\d+) recipientCount=0 fullSourceRoster=33')))
                if($use.Count-ne 1-or [int]$use[0].Groups[1].Value-gt 32-or ($resultKind-ne 256-and [int]$use[0].Groups[1].Value-ne $resultKind)){throw 'Genuine empty-cell Present event/selection did not match actual output.'}
            }else{
                if([regex]::Matches($text,'board event received type=22 bytes=2\b').Count-ne 1-or $text-match 'BUSH_RUSTLE (rejected|ignored)'){throw 'Client did not apply exactly one valid native bush event22.'}
                if([regex]::Matches($text,'board event received type=25 bytes=15\b').Count-ne 1-or $text-match 'presentation effect rejected|Fusion source effect rejected'){throw 'Client particle event25 delivery/source reconstruction failed or duplicated.'}
            }
            $suffixes+=@('bush','gift_before','gift_burst')
        }else{
            if($complete.Value -notmatch 'classicPolicy=1 actualSpawns=([2-9]|[1-9]\d+) ' -or $text -notmatch 'actualWavePlan=1 RNGWrites=0 initialDefenseFactory=1 fullVictory=NotExecuted'){throw 'Actual Classic narrow-row wave plan/spawn evidence missing.'}
            $suffixes+=@('narrow_rows')
        }
        $refs=@([regex]::Matches($text,('SMOKE_COMBAT377_BIND role='+$role+' case='+$Case+' kind=(\d+) id=(\d+) token=(\d+) row=(\d+)'))|ForEach-Object{($_.Groups[1..4].Value -join ':')}|Sort-Object)
        $expectedRefs=if($Case -eq 'Day'){5}elseif($Case -eq 'Night'){3}elseif($Case -eq 'Crowd'){$CrowdCount}else{0}
        if($refs.Count -ne $expectedRefs){throw 'Missing/duplicate baseline canonical source actor identities.'}
        $peerRefs+=,($refs -join ',')
        if($Case -eq 'Puff'){
            $peerRefs[-1]=(($parents|ForEach-Object{($_.Groups[1..4].Value -join ':')})-join ',')+'|'+(($paid|ForEach-Object{($_.Groups[1..7].Value -join ':')})-join ',')
        }
        if($Case-eq 'GiftBush'){$peerRefs[-1]=($giftVfx[0].Groups[@(1,2,4,5,6)].Value-join ':')}
        foreach($suffix in $suffixes){
            if($Case-eq 'GiftBush' -and [regex]::Matches($text,('SMOKE_COMBAT377_FRAME role='+$role+' case=GiftBush tag='+$suffix+' draw=[1-9]\d*\b')).Count-ne 1){throw 'Expected exactly one fresh native capture per GiftBush phase.'}
            $path=Join-Path $root ('combat377_'+$Case+'_'+$suffix+'.bmp')
            if(!(Test-Path -LiteralPath $path -PathType Leaf)){throw ('Missing actual renderer frame '+$path)}
            $bitmap=[Drawing.Bitmap]::new($path)
            try{
                if($bitmap.Width -ne $width -or $bitmap.Height -ne 600){throw 'Wrong actual viewport dimensions.'}
                $colors=[Collections.Generic.HashSet[int]]::new()
                for($y=16;$y -lt 600;$y+=31){for($x=16;$x -lt $width;$x+=37){[void]$colors.Add($bitmap.GetPixel($x,$y).ToArgb())}}
                if($colors.Count -lt 8){throw 'Blank native screenshot.'}
            }finally{$bitmap.Dispose()}
            $frames+=@{role=$role;tag=$suffix;path=$path;sha256=(Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash}
        }
    }
    if($peerRefs[0] -ne $peerRefs[1]){throw 'Host/client source actor full identities differ.'}
    if($Case -eq 'Puff'){
        $inputs=@([regex]::Matches($clientText,'SMOKE_COMBAT377_PUFF_INPUT role=client step=(\d) packet=(\d+) heldSnapshots=(\d+) mainEcho=(\d+) actualSDL=1 authenticatedClient=1'))
        if($inputs.Count-ne 2 -or @($inputs|Where-Object{[int]$_.Groups[3].Value-lt 3}).Count){throw 'Real client held mouse input did not survive snapshot echo.'}
        $commits=@([regex]::Matches($hostText,'Fusion native SpreadPuff committed incoming=(\d) main=\d+ token=\d+ oldCount=(\d) attempts=(\d) born=(\d) column=(\d) row=(\d) slot=1'))
        if($commits.Count-ne 2 -or ($commits[0].Groups[1..6].Value-join ',')-ne '9,1,1,1,1,1' -or ($commits[1].Groups[1..6].Value-join ',')-ne '7,3,6,6,4,3'){throw 'Actual host SpreadPuff branch executed incorrectly or more than once per card.'}
    }
    $snapshotHostText=if($Case-eq 'Crowd'){$crowdWindowTexts['host']}else{$hostText}
    $snapshotClientText=if($Case-eq 'Crowd'){$crowdWindowTexts['client']}else{$clientText}
    $tx=@(Get-SnapshotHashes -Text $snapshotHostText -Marker SMOKE_SNAPSHOT_TX);$rx=@(Get-SnapshotHashes -Text $snapshotClientText -Marker SMOKE_SNAPSHOT_APPLIED)
    $common=@($rx|Where-Object{$tx -contains $_}|Select-Object -Unique)
    if($common.Count -lt 8){throw 'Fewer than eight matching actual host/client snapshots.'}
    if((Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash -ne $exeHash){throw 'Executable changed during paired smoke.'}
}catch{$failure=$_.Exception.Message}}
Ensure-Directory $runDir
[ordered]@{status=$(if($failure){'Failed'}else{'Passed'});error=$failure;fixture='Combat377';case=$Case;protocol=$expectedProtocol;seed=$Seed;
    executable_sha256=$exeHash;commonSnapshots=$common.Count;frames=$frames;owned_cleanup=[bool]($clientStopped -and $hostStopped);
    workload=$(if($Case-eq 'Crowd'){'Synthetic source NPC crowd, not authored campaign; initial genuine1032/Nut3 defense; unmodified combat'}else{'Existing canonical combat case'});crowdRequested=$(if($Case-eq 'Crowd'){$CrowdCount}else{$null});crowdMeasurements=$crowdMetrics;
    acquisition=$(if($Case-eq 'Puff'){'Actual client SDL manual7/9 paid placement; plain6 parents are source factory fixtures'}else{'Not executed; canonical initial factories'});naturalHealing='Not executed; explicit initial cosmetic overheal input';
    bushTrigger=$(if($Case-eq 'GiftBush'){'Manual source0 factory + native shared helper; natural scheduler Not executed'}else{$null});presentZombie250='Not executed by this invocation';economy=$(if($Case-eq 'GiftBush'){'Not executed; Gift256 initial factory'}else{$null});
    fullVictory='Not executed';visualReview='Pending Root inspection of actual frames; runner does not certify head sprite size/appearance';
    unrelatedCases='Not executed by this invocation'}|ConvertTo-Json -Depth 6|Set-Content -LiteralPath (Join-Path $runDir 'summary.json') -Encoding utf8
if($failure){Write-SmokeStatus ('FAIL Combat377 '+$Case+': '+$failure+'; '+$runDir);exit 1}
Write-SmokeStatus ('PASS Combat377 '+$Case+' commonSnapshots='+$common.Count+' frames='+$frames.Count+'; visual review pending; '+$runDir)
exit 0
