#requires -Version 5.1
[CmdletBinding()]
param([string]$GameExe='', [string]$RepoPath='', [string]$ArtifactsRoot='', [ValidateRange(120,600)][int]$TimeoutSeconds=300, [uint32]$Seed=424242, [switch]$FunctionsOnly)
$ErrorActionPreference='Stop'
function Assert-Snow41PeerEvidence {
    param([string]$Text,[ValidateSet('host','client')][string]$Role)
    if($Text -match 'TRACE_EVIDENCE_INCOMPLETE|TRACE_QUEUE_OVERFLOW|SMOKE_FAIL|snapshot (?:encode|decode|capture|preflight|apply).*reject|Fusion native snapshot .*reject'){throw 'Incomplete/rejected native evidence.'}
    $bindings=@([regex]::Matches($Text,('SMOKE_SNOW41_BIND role='+$Role+' kind=(55|84|85) id=([1-9]\d*) token=([1-9]\d*) row=(0|2|4) body=270 armor=(0|370|1100) ghost=([01])\b')))
    if($bindings.Count-ne 3){throw 'Expected exactly three complete canonical source births.'}
    $refs=@();$expected=@{55=@(0,370);84=@(2,0);85=@(4,1100)}
    foreach($kind in @(55,84,85)){
        $birth=@($bindings|Where-Object{[int]$_.Groups[1].Value-eq $kind})
        if($birth.Count-ne 1){throw 'Duplicate/missing Snow kind.'};$b=$birth[0]
        if([int]$b.Groups[4].Value-ne $expected[$kind][0]-or [int]$b.Groups[5].Value-ne $expected[$kind][1]-or [int]$b.Groups[6].Value-ne [int]($Role-eq 'client')){throw 'Wrong Snow row/armor/ownership.'}
        $id=$b.Groups[2].Value;$token=$b.Groups[3].Value;$refs+=('{0}:{1}:{2}:{3}'-f $kind,$id,$token,$b.Groups[4].Value)
        $identity='kind='+$kind+' id='+$id+' token='+$token
        $outcomes=@([regex]::Matches($Text,('SMOKE_SNOW41_OUTCOME role='+$Role+' '+$identity+' moved=1 bodyDamage=1 thresholdCrossed=1 ordinarySlow=0 ordinaryFreeze=0 armLost=1 headLost=1 retired=1 armorStages='+$(if($kind-eq 84){0}else{2})+' outerHidden='+$(if($kind-eq 85){1}else{0})+'\b')))
        if($outcomes.Count-ne 1){throw 'Missing positive natural combat/retirement outcome.'}
        if([regex]::Matches($Text,('SMOKE_SNOW41_COLD role='+$Role+' '+$identity+' threshold=([2-9]00|1000) slow=0 freeze=0 ordinaryLevel0=1\b')).Count-ne 1){throw 'Ordinary suppression has no real threshold-crossing witness.'}
        foreach($part in @('arm','head')){
            $resource=7100+2*([array]::IndexOf(@(55,84,85),$kind))+[int]($part-eq 'arm')
            $events=@([regex]::Matches($Text,('Fusion Day limb276 started epoch=\d+ '+$identity+' part='+$part+' node=Lose'+$(if($part-eq 'arm'){'Arm'}else{'Head'})+' row='+$expected[$kind][0]+' resource='+$resource+' system=([1-9]\d*) .*role='+$Role+'\b')))
            if($events.Count-ne 1){throw ('Missing/duplicate genuine source limb particle '+$kind+'/'+$part)}
        }
        foreach($phase in @('birth')+$(if($kind-eq 84){@()}else{@(($kind.ToString()+'_stage1'),($kind.ToString()+'_stage2'),($kind.ToString()+'_armor_gone'))})){
            if([regex]::Matches($Text,('SMOKE_SNOW41_DRAW role='+$Role+' '+$identity+' phase='+$phase+' alpha=([1-9]\d*) colors=([1-9]\d*) actualNativeDraw=1 visualReview=Pending\b')).Count-ne 1){throw 'Missing actual nonblank native model Draw.'}
        }
    }
    if([regex]::Matches($Text,('SMOKE_SNOW41_COMPLETE role='+$Role+' epoch=\d+ sourceKinds=55,84,85 actorStatWrites=0 timerWrites=0 RNGWrites=0 positiveControl=NotExecuted force=NotExecuted healing=NotExecuted threshold1000=NotExecuted economy=NotExecuted visualReview=Pending\b')).Count-ne 1){throw 'Missing bounded completion/scope declaration.'}
    foreach($kind in @(55,84,85)){
        if([regex]::Matches($Text,('SMOKE_SNOW41_ALMANAC role='+$Role+' kind='+$kind+' page=\d+ actorless=1 freshNativeFrame=1 portrait=1 model=1 translated=1 visible=16 ready=16\b')).Count-ne 1){throw 'Missing actual actorless Snow Almanac portrait/cards.'}
    }
    return ($refs|Sort-Object)
}
if($FunctionsOnly){return}
if(!$RepoPath){$RepoPath=(Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '../..')).Path}
$RepoPath=[IO.Path]::GetFullPath($RepoPath)
if(!$GameExe){$GameExe=Join-Path $RepoPath 'build/ReleaseGOTY_Win32/bin/PlantsVsZombies.exe'}
if(!$ArtifactsRoot){$ArtifactsRoot=Join-Path $RepoPath 'work/fusion/v41/native-snow41'}
$savedSeed=$Seed;$savedArtifacts=$ArtifactsRoot
$protocolMatch=[regex]::Match((Get-Content -LiteralPath (Join-Path $RepoPath 'Lawn/Net/NetCommon.cpp') -Raw),'NET_PROTOCOL_VERSION\s*=\s*(\d+)')
if(!$protocolMatch.Success){throw 'Cannot read current protocol.'};$protocol=[int]$protocolMatch.Groups[1].Value
. (Join-Path $RepoPath 'tests/CoopSmoke/RunCoopSmoke.ps1') -FunctionsOnly -Background -GameExe $GameExe -ArtifactsRoot $ArtifactsRoot -TimeoutSeconds $TimeoutSeconds -Seed $Seed -HostWindowWidth 1066 -ClientWindowWidth 800
$Seed=$savedSeed;$ArtifactsRoot=$savedArtifacts;$GameExe=Get-NormalizedPath $GameExe;$gameDir=Split-Path -Parent $GameExe
$exeHash=(Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash
$runId=[guid]::NewGuid().ToString('N');$runDir=Join-Path (Get-NormalizedPath $ArtifactsRoot) ('run_'+$runId)
$hostDir=Join-Path $runDir 'host';$clientDir=Join-Path $runDir 'client';$hostLogs=Join-Path $hostDir 'logs';$clientLogs=Join-Path $clientDir 'logs'
$hostProcess=$null;$clientProcess=$null;$failure='';$frames=@();$common=@();$environment=@{}
foreach($entry in @(Get-ChildItem Env:|Where-Object Name -like 'PVZ_COOP_SMOKE_*')){$environment[$entry.Name]=$entry.Value}
foreach($name in @('PVZ_COOP_SMOKE_FUSION_NATIVE','PVZ_COOP_SMOKE_FUSION_SNOW41','PVZ_COOP_SMOKE_HIDE_CONTROL_CHAT','PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY')){if(!$environment.ContainsKey($name)){$environment[$name]=$null}}
try{
    if(@(Get-CimInstance Win32_Process -Filter "Name='PlantsVsZombies.exe'").Count){throw 'Existing game running; refusing to touch it.'}
    $port=Get-FreeLoopbackPort;foreach($name in $environment.Keys){[Environment]::SetEnvironmentVariable($name,$null,'Process')}
    $env:PVZ_COOP_SMOKE_FUSION_NATIVE='1';$env:PVZ_COOP_SMOKE_FUSION_SNOW41='1';$env:PVZ_COOP_SMOKE_HIDE_CONTROL_CHAT='1';$env:PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY='1'
    foreach($role in @('host','client')){
        $root=if($role-eq 'host'){$hostDir}else{$clientDir};$width=if($role-eq 'host'){1066}else{800};$logs=Join-Path $root 'logs';$appData=Join-Path $root 'appdata'
        Ensure-Directory $logs;Ensure-Directory $appData
        Write-CoopConfig -Path (Join-Path $root 'coop.ini') -Nickname ('SNOW41'+$role) -WindowWidth $width -WindowHeight 600
        Write-SmokeManifest -Path (Join-Path $root 'smoke.ini') -Role $role -Nickname ('SNOW41'+$role) -AppDataDirectory $appData -ConfigPath (Join-Path $root 'coop.ini') -LogDirectory $logs -ResultPath (Join-Path $root 'result.json') -SelectedPort $port -SelectedMode fusion_validation -SelectedLevel 1 -SelectedSeed $Seed -SelectedTimeoutMs ($TimeoutSeconds*1000) -RequiredSnapshots 8 -SelectedSkipIntro 0
    }
    Write-SmokeStatus ('Snow41 owned pair protocol='+$protocol+' artifacts='+$runDir)
    $hostProcess=Start-SmokeProcess -Executable $GameExe -WorkingDirectory $gameDir -ManifestPath (Join-Path $hostDir 'smoke.ini') -Role host -RunId $runId -EnableUnicodeChat $false
    Save-PidLedger -Path (Join-Path $runDir 'pids.json') -Executable $GameExe -HostProcess $hostProcess -ClientProcess $null
    Wait-ForLogPattern -LogDirectory $hostLogs -Pattern ('(?im)host listening port='+$port+'\b') -Process $hostProcess -Role host -TimeoutSeconds 90
    $clientProcess=Start-SmokeProcess -Executable $GameExe -WorkingDirectory $gameDir -ManifestPath (Join-Path $clientDir 'smoke.ini') -Role client -RunId $runId -EnableUnicodeChat $false
    Save-PidLedger -Path (Join-Path $runDir 'pids.json') -Executable $GameExe -HostProcess $hostProcess -ClientProcess $clientProcess
    $results=@(Wait-ForResults -HostResultPath (Join-Path $hostDir 'result.json') -ClientResultPath (Join-Path $clientDir 'result.json') -HostProcess $hostProcess -ClientProcess $clientProcess -HostLogDirectory $hostLogs -ClientLogDirectory $clientLogs -TimeoutSeconds $TimeoutSeconds)
    if($results.Count-ne 2){throw 'Expected two peer results.'}
    foreach($result in $results){$samples=if($result.role-eq 'host'){[int]$result.snapshotsSent}else{[int]$result.snapshotsApplied};if($result.status-ne 'pass'-or $result.protocol-ne $protocol-or $result.mode-ne 'fusion_validation'-or $samples-lt 8){throw 'Native result/protocol/mode/snapshots failed.'}}
}catch{$failure=$_.Exception.Message}
finally{
    foreach($name in $environment.Keys){[Environment]::SetEnvironmentVariable($name,$environment[$name],'Process')}
    $clientStopped=Stop-OwnedProcess -Process $clientProcess -Role client;$hostStopped=Stop-OwnedProcess -Process $hostProcess -Role host
    if(!$clientStopped-or !$hostStopped){$failure+=' Owned process cleanup failed.'}
}
if(!$failure){try{
    Add-Type -AssemblyName System.Drawing
    $hostText=Get-CombinedLogText -LogDirectory $hostLogs;$clientText=Get-CombinedLogText -LogDirectory $clientLogs
    $hostRefs=@(Assert-Snow41PeerEvidence -Text $hostText -Role host);$clientRefs=@(Assert-Snow41PeerEvidence -Text $clientText -Role client)
    if(($hostRefs-join ',')-ne ($clientRefs-join ',')){throw 'Canonical source id/token/kind/row differ between peers.'}
    foreach($role in @('host','client')){
        $root=if($role-eq 'host'){$hostDir}else{$clientDir};$width=if($role-eq 'host'){1066}else{800};$text=if($role-eq 'host'){$hostText}else{$clientText}
        foreach($tag in @('birth','55_stage1','55_stage2','55_armor_gone','85_stage1','85_stage2','85_armor_gone','complete','almanac_55','almanac_84','almanac_85')){
            if([regex]::Matches($text,('SMOKE_SNOW41_FRAME role='+$role+' tag='+$tag+' draw=[1-9]\d*\b')).Count-ne 1){throw 'Missing/duplicate fresh native frame marker.'}
            $path=Join-Path $root ('fusion_snow41_'+$tag+'.bmp');if(!(Test-Path -LiteralPath $path -PathType Leaf)){throw ('Missing frame '+$tag)}
            $image=[Drawing.Bitmap]::new($path)
            try{if($image.Width-ne $width-or $image.Height-ne 600){throw 'Wrong native viewport.'};$colors=[Collections.Generic.HashSet[int]]::new();for($y=16;$y-lt 600;$y+=31){for($x=16;$x-lt $width;$x+=37){[void]$colors.Add($image.GetPixel($x,$y).ToArgb())}};if($colors.Count-lt 8){throw 'Blank frame.'}}finally{$image.Dispose()}
            $frames+=@{role=$role;tag=$tag;path=$path;sha256=(Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash}
        }
    }
    $hostRetired=[regex]::Matches($hostText,'SMOKE_SNOW41_RETIRED[^\r\n]*');$clientRetired=[regex]::Matches($clientText,'SMOKE_SNOW41_RETIRED[^\r\n]*')
    if($hostRetired.Count-ne 3-or $clientRetired.Count-ne 3){throw 'Missing/duplicate actual retirement records.'}
    $tx=@(Get-SnapshotHashes -Text $hostText.Substring($hostRetired[2].Index) -Marker SMOKE_SNAPSHOT_TX);$rx=@(Get-SnapshotHashes -Text $clientText.Substring($clientRetired[2].Index) -Marker SMOKE_SNAPSHOT_APPLIED);$common=@($rx|Where-Object{$tx-contains $_}|Select-Object -Unique)
    if($common.Count-lt 5){throw 'Fewer than five common actual snapshots after all three retirements.'}
    if((Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash-ne $exeHash){throw 'Executable changed during run.'}
}catch{$failure=$_.Exception.Message}}
Ensure-Directory $runDir
[ordered]@{status=$(if($failure){'Failed'}else{'Passed'});error=$failure;fixture='Snow41';protocol=$protocol;seed=$Seed;executable_sha256=$exeHash;commonSnapshots=$common.Count;frames=$frames;owned_cleanup=[bool]($clientStopped-and $hostStopped);acquisition='Not executed; canonical initial factories';positiveControl='Not executed native; pure policy only';force='Not executed native';healing='Not executed native';threshold1000='Not executed native';campaign='Not executed';visualReview='Pending Root inspection; pixels/activity checks do not certify artistic correctness'}|ConvertTo-Json -Depth 6|Set-Content -LiteralPath (Join-Path $runDir 'summary.json') -Encoding utf8
if($failure){Write-SmokeStatus ('FAIL Snow41: '+$failure+'; '+$runDir);exit 1}
Write-SmokeStatus ('PASS Snow41 commonSnapshots='+$common.Count+' frames='+$frames.Count+'; visual review pending; '+$runDir);exit 0
