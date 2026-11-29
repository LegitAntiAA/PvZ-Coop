#requires -Version 5.1
[CmdletBinding()]
param(
    [ValidateSet('Cold','Shooter','Fire')][string]$Family = 'Shooter',
    [switch]$Source41,
    [switch]$Source41Next3,
    [string]$GameExe = '', [string]$ArtifactsRoot = '',
    [ValidateRange(120,1200)][int]$TimeoutSeconds = 480,
    [uint32]$Seed = 424242
)
$ErrorActionPreference = 'Stop'
$source41Requested=[bool]$Source41
$sourceNext3Requested=[bool]$Source41Next3
if($Source41Next3 -and ($Source41 -or $Family -ne 'Shooter')){throw 'Source41Next3 requires Shooter and excludes Source41-first29.'}
if($Source41 -and $Family -ne 'Shooter'){throw 'Source41 is supported only by the existing Shooter fixture.'}
. (Join-Path $PSScriptRoot 'RunCoopSmoke.ps1') -FunctionsOnly -Background `
    -GameExe $GameExe -ArtifactsRoot $ArtifactsRoot -TimeoutSeconds $TimeoutSeconds -Seed $Seed `
    -HostWindowWidth 1066 -ClientWindowWidth 800
$Source41=$source41Requested
$Source41Next3=$sourceNext3Requested
$familyName=$Family.ToLowerInvariant(); $marker=$Family.ToUpperInvariant()+'40'
$repo=Get-NormalizedPath (Join-Path $PSScriptRoot '..\..')
if ([string]::IsNullOrWhiteSpace($GameExe)) {$GameExe=Join-Path $repo 'build\ReleaseGOTY_Win32\bin\PlantsVsZombies.exe'}
$GameExe=Get-NormalizedPath $GameExe; $gameDirectory=Split-Path -Parent $GameExe
$exeHash=(Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash
$expectedProtocol=50;$expectedFns=15
if($Source41 -or $Source41Next3){
    $protocol=[regex]::Match((Get-Content -LiteralPath (Join-Path $repo 'Lawn/Net/NetCommon.cpp') -Raw),'NET_PROTOCOL_VERSION\s*=\s*(\d+)')
    $fns=[regex]::Match((Get-Content -LiteralPath (Join-Path $repo 'Lawn/Fusion/FusionNativeWire.h') -Raw),'kNativeFusionSnapshotVersion\s*=\s*(\d+)')
    if(!$protocol.Success -or !$fns.Success){throw 'Cannot read current protocol/FNS source identity.'}
    $expectedProtocol=[int]$protocol.Groups[1].Value;$expectedFns=[int]$fns.Groups[1].Value
}else{
    $guardPath=Join-Path $repo 'work\fusion\batch40-264\verified-build.json'
    if (-not (Test-Path -LiteralPath $guardPath)) {throw 'Build guard missing: compile the integrated batch before running it.'}
    $guard=Get-Content -LiteralPath $guardPath -Raw | ConvertFrom-Json
    if ($guard.sha256 -ne $exeHash -or $guard.protocol -ne 50 -or $guard.fns -ne 15) {throw 'Batch40 executable differs from the new protocol50/FNS15 build guard.'}
}
if ([string]::IsNullOrWhiteSpace($ArtifactsRoot)) {$ArtifactsRoot=if($Source41Next3){Join-Path $repo 'work/fusion/v41/native-next3'}elseif($Source41){Join-Path $repo 'work/fusion/source41-shooters29'}else{Join-Path $repo ('work\fusion\batch40-264\'+$familyName)}}
$runId=[Guid]::NewGuid().ToString('N');$runRoot=Join-Path (Get-NormalizedPath $ArtifactsRoot) ('run_'+$runId)
$hostRoot=Join-Path $runRoot 'host';$clientRoot=Join-Path $runRoot 'client'
$hostLog=Join-Path $hostRoot 'logs';$clientLog=Join-Path $clientRoot 'logs'
$hostProcess=$null;$clientProcess=$null;$passed=$false;$errorText='';$common=@();$frames=@();$cases=@();$coverage=@();$started=[DateTime]::UtcNow
$environment=@{}
foreach ($item in Get-ChildItem Env: | Where-Object {$_.Name -like 'PVZ_COOP_SMOKE_FUSION*'}) {$environment[$item.Name]=$item.Value}
$enabled='PVZ_COOP_SMOKE_FUSION_'+$marker
foreach ($name in @('PVZ_COOP_SMOKE_FUSION_NATIVE',$enabled,'PVZ_COOP_SMOKE_FUSION_SOURCE41_29','PVZ_COOP_SMOKE_FUSION_SOURCE41_NEXT3','PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY')) {if (-not $environment.ContainsKey($name)) {$environment[$name]=$null}}
function Assert-Batch40Frames([string]$directory,[string]$role,[int]$width,[int]$groups) {
    Add-Type -AssemblyName System.Drawing
    for ($group=0;$group -lt $groups;$group++) {
        $phases=@('chooser','before','flight','complete')
        if($Family -eq 'Cold' -and $group -eq 2){$phases+=@('potato_light2','potato_light1')}
        if(!$Source41 -and !$Source41Next3 -and $Family -eq 'Shooter' -and $group -eq 1){$phases+=@('tier301')}
        foreach ($phase in $phases) {
        $name='fusion_'+$familyName+'40_'+$group+'_'+$phase+'.bmp';$path=Join-Path $directory $name
        if (-not (Test-Path -LiteralPath $path -PathType Leaf)) {throw ('Missing actual owned SDL frame: '+$path)}
        $bitmap=[Drawing.Bitmap]::new($path)
        try {
            if ($bitmap.Width -ne $width -or $bitmap.Height -ne 600) {throw ('Wrong owned frame dimensions: '+$path)}
            $colors=New-Object 'System.Collections.Generic.HashSet[int]'
            for ($x=16;$x -lt $bitmap.Width;$x+=37) {for ($y=16;$y -lt $bitmap.Height;$y+=31) {[void]$colors.Add($bitmap.GetPixel($x,$y).ToArgb())}}
            if ($colors.Count -lt 8) {throw ('Flat/blank native frame: '+$path)}
        } finally {$bitmap.Dispose()}
        [ordered]@{role=$role;group=$group;phase=$phase;path=$path;sha256=(Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash}
    }}
}
function Assert-Next3Evidence([string]$HostText,[string]$ClientText) {
    $wanted=@(@(0,16,1319),@(16,0,1319),@(1032,16,1322),@(1032,16,1322),@(0,23,1412),@(23,0,1412))
    $bindings=@{};$rows=@()
    foreach($role in @('host','client')) {
        $text=if($role -eq 'host'){$HostText}else{$ClientText};$bindings[$role]=@{}
        for($g=0;$g -lt 6;$g++) {
            $m=[regex]::Match($text,('SMOKE_NEXT3_ACQUIRE role='+$role+' group='+$g+' epoch=(\d+) base=(\d+) incoming=(\d+) result=(\d+) id=(\d+) token=(\d+) owner=(\d+) packet=(\d+) cost=(\d+) sunBefore=(\d+) sunAfter=(\d+) cooldown=(\d+) nativeSDL=1 heldEcho=1 freePrerequisite=1 paidIncoming=1'))
            if(!$m.Success){throw "Missing actual NEXT3 paid acquisition $role/$g"}
            $v=@();foreach($i in 1..12){$v+=[long]$m.Groups[$i].Value}
            if(($v[1..3]-join ',') -ne ($wanted[$g]-join ',') -or $v[4] -le 0 -or $v[5] -le 0 -or $v[6] -ne ($g%2) -or $v[7] -le 0 -or $v[8] -lt 0 -or $v[9]-$v[8] -ne $v[10] -or $v[11] -le 0){throw "NEXT3 paid lineage/budget differs $role/$g"}
            $bindings[$role][$g]=$v[0..8]-join '/'
            $case='SMOKE_NEXT3_CASE role='+$role+' group='+$g+' epoch='+$v[0]+' result='+$v[3]+' pauseFreeze=1 commonActorDigest=1 paidIncoming=1 freePrerequisite=1'
            if($text -notmatch $case){throw "Missing actual NEXT3 pause/shared proof $role/$g"}
            $outcome='SMOKE_NEXT3_OUTCOME role='+$role+' group='+$g+' epoch='+$v[0]+' kind='+$v[3]+' id='+$v[4]+' token='+$v[5]+' acquired=1 payload=1 trajectory=1 ghost='+$(if($role -eq 'client'){'1'}else{'[01]'})+' damage=1 jalaPostTick='+$(if($g -lt 4){'1'}else{'[01]'})+' observedChildren=\d+ outcome=pass\b'
            if($text -notmatch $outcome){throw "Missing actual NEXT3 combat/trajectory proof $role/$g"}
            $rows+=[ordered]@{role=$role;group=$g;epoch=$v[0];base=$v[1];incoming=$v[2];result=$v[3];id=$v[4];token=$v[5];owner=$v[6];packet=$v[7];cost=$v[8];proof=$m.Value}
        }
    }
    for($g=0;$g -lt 6;$g++) {
        if($bindings.host[$g] -ne $bindings.client[$g]){throw "NEXT3 peer serialized acquisition differs group $g"}
        $epoch=($rows|Where-Object {$_.role -eq 'host' -and $_.group -eq $g}).epoch
        if($g -lt 4) {
            $hits=@([regex]::Matches($HostText,('SMOKE_NEXT3_JALA epoch='+$epoch+' projectile=(\d+) target=(\d+) phase=preDamage hp=(\d+) jala=1')))
            $ordered=$false
            foreach($hit in $hits) {
                $prefix='SMOKE_NEXT3_JALA epoch='+$epoch+' projectile='+$hit.Groups[1].Value+' target='+$hit.Groups[2].Value
                $before=[regex]::Match($HostText,($prefix+' phase=beforeJala hp='+$hit.Groups[3].Value+' jala=[01]'))
                $after=[regex]::Match($HostText,($prefix+' phase=postDamage hp=(-?\d+) jala=1'))
                if($before.Success -and $after.Success -and $before.Index -lt $hit.Index -and $hit.Index -lt $after.Index -and [long]$after.Groups[1].Value -lt [long]$hit.Groups[3].Value){$ordered=$true;break}
            }
            if(!$ordered){throw "Missing actual Jala-before-damage event order group $g"}
        } else {
            $near=@{};$far=@{}
            foreach($role in @('host','client')) {
                $text=if($role -eq 'host'){$HostText}else{$ClientText}
                $f=[regex]::Match($text,('SMOKE_NEXT3_FAR role='+$role+' group='+$g+' epoch='+$epoch+' id=(\d+) token=(\d+) hp=(\d+) max=(\d+) paused=1 beforeCapture=1'))
                $n=[regex]::Match($text,('SMOKE_NEXT3_DAMAGE_TARGET role='+$role+' group='+$g+' epoch='+$epoch+' id=(\d+) token=(\d+) hp=(\d+) max=(\d+)'))
                if(!$f.Success -or !$n.Success){throw "Missing exact far/near HP witness $role/$g"}
                $far[$role]=$f.Groups[1].Value+'/'+$f.Groups[2].Value
                $near[$role]=$n.Groups[1].Value+'/'+$n.Groups[2].Value
                $hp=[long]$n.Groups[3].Value;$max=[long]$n.Groups[4].Value
                if($near[$role] -eq $far[$role] -or [long]$n.Groups[1].Value -le 0 -or [long]$n.Groups[2].Value -le 0 -or $hp -le 0 -or $hp -ge $max){throw "Invalid fresh near positive HP damage $role/$g"}
            }
            if($far.host -ne $far.client -or $near.host -ne $near.client){throw "NEXT3 peer far/near generation differs group $g"}
            $bursts=@([regex]::Matches($HostText,('SMOKE_NEXT3_BURST epoch='+$epoch+' parent=(\d+) burst=([0-4]) children=(\d+),(\d+),(\d+),(\d+),(\d+) sourceFree=5 nativeFree=2 age=\d+ tick=\d+ damage=20')))
            $full=$false
            foreach($parent in @($bursts|ForEach-Object {$_.Groups[1].Value}|Select-Object -Unique)) {
                $own=@($bursts|Where-Object {$_.Groups[1].Value -eq $parent});$ordinals=@($own|ForEach-Object {$_.Groups[2].Value}|Sort-Object -Unique)
                $children=@($own|ForEach-Object {foreach($i in 3..7){$_.Groups[$i].Value}})
                if($own.Count -eq 5 -and ($ordinals -join ',') -eq '0,1,2,3,4' -and @($children|Select-Object -Unique).Count -eq 25 -and $children -notcontains '0'){$full=$true;break}
            }
            if(!$full){throw "Missing one actual227 parent with five ordered bursts/25 distinct real39 births group $g"}
        }
    }
    return $rows
}

try {
    foreach ($path in @($GameExe,(Join-Path $gameDirectory 'main.pak'),(Join-Path $gameDirectory 'SDL3.dll'))) {
        if (-not (Test-Path -LiteralPath $path -PathType Leaf)) {throw ('Runtime input missing: '+$path)}
    }
    foreach ($dir in @($hostLog,$clientLog,(Join-Path $hostRoot 'appdata'),(Join-Path $clientRoot 'appdata'))) {Ensure-Directory $dir}
    $port=Get-FreeLoopbackPort
    foreach ($name in $environment.Keys) {[Environment]::SetEnvironmentVariable($name,$null,'Process')}
    [Environment]::SetEnvironmentVariable('PVZ_COOP_SMOKE_FUSION_NATIVE','1','Process')
    [Environment]::SetEnvironmentVariable($enabled,'1','Process')
    if($Source41){$env:PVZ_COOP_SMOKE_FUSION_SOURCE41_29='1';$env:PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY='1'}
    if($Source41Next3){$env:PVZ_COOP_SMOKE_FUSION_SOURCE41_NEXT3='1';$env:PVZ_COOP_SMOKE_CAPTURE_REQUESTS_ONLY='1'}
    foreach ($role in @('host','client')) {
        $root=if ($role -eq 'host') {$hostRoot} else {$clientRoot};$width=if ($role -eq 'host') {1066} else {800}
        $nick=$Family+$role
        Write-CoopConfig -Path (Join-Path $root 'coop.ini') -Nickname $nick -WindowWidth $width -WindowHeight 600
        Write-SmokeManifest -Path (Join-Path $root 'smoke.ini') -Role $role -Nickname $nick `
            -AppDataDirectory (Join-Path $root 'appdata') -ConfigPath (Join-Path $root 'coop.ini') -LogDirectory (Join-Path $root 'logs') `
            -ResultPath (Join-Path $root 'result.json') -SelectedPort $port -SelectedMode fusion_validation -SelectedLevel 1 -SelectedSeed $Seed `
            -SelectedTimeoutMs ($TimeoutSeconds*1000) -RequiredSnapshots 8 -SelectedSkipIntro 0
    }
    Write-SmokeStatus ('Batch40 '+$Family+' hidden owned pair: '+$runRoot)
    $hostProcess=Start-SmokeProcess -Executable $GameExe -WorkingDirectory $gameDirectory -ManifestPath (Join-Path $hostRoot 'smoke.ini') -Role host -RunId $runId -EnableUnicodeChat $false
    Save-PidLedger -Path (Join-Path $runRoot 'pids.json') -Executable $GameExe -HostProcess $hostProcess -ClientProcess $null
    Wait-ForLogPattern -LogDirectory $hostLog -Pattern ('(?im)host listening port='+$port+'\b') -Process $hostProcess -Role host -TimeoutSeconds 120
    $clientProcess=Start-SmokeProcess -Executable $GameExe -WorkingDirectory $gameDirectory -ManifestPath (Join-Path $clientRoot 'smoke.ini') -Role client -RunId $runId -EnableUnicodeChat $false
    Save-PidLedger -Path (Join-Path $runRoot 'pids.json') -Executable $GameExe -HostProcess $hostProcess -ClientProcess $clientProcess
    $results=@(Wait-ForResults -HostResultPath (Join-Path $hostRoot 'result.json') -ClientResultPath (Join-Path $clientRoot 'result.json') `
        -HostProcess $hostProcess -ClientProcess $clientProcess -HostLogDirectory $hostLog -ClientLogDirectory $clientLog -TimeoutSeconds $TimeoutSeconds)
    if ($results.Count -ne 2) {throw 'Expected two actual peer results.'}
    foreach ($result in $results) {
        if ($result.status -ne 'pass' -or $result.protocol -ne $expectedProtocol -or $result.mode -ne 'fusion_validation' -or $result.scenario -ne 'fusion_validation' -or $result.skipIntro) {throw 'Peer result failed or does not match requested native manifest.'}
    }
    # Peer result files can precede the asynchronous trace writer's final flush.
    $completion=if($Source41Next3){'SMOKE_NEXT3_COMPLETE role='}elseif($Source41){'SMOKE_SOURCE41_COMPLETE role='}else{'SMOKE_'+$marker+'_COMPLETE role='}
    $traceDeadline=[DateTime]::UtcNow.AddSeconds(3)
    do {
        $hostText=Get-CombinedLogText $hostLog;$clientText=Get-CombinedLogText $clientLog
        if($hostText -match ($completion+'host\b') -and $clientText -match ($completion+'client\b')){break}
        Start-Sleep -Milliseconds 50
    }while([DateTime]::UtcNow -lt $traceDeadline)
    $groups=if($Source41 -or $Source41Next3){6}elseif ($Family -eq 'Fire') {1} else {3}
    foreach ($role in @('host','client')) {
        $logText=if ($role -eq 'host') {$hostText} else {$clientText}
        if ($logText -match 'SMOKE_FAIL|SMOKE_STOPPED|seq-gap|invalid snapshot|snapshot encode rejected|fatal|secondWorld=1|TRACE_OVERFLOW|evidenceIncomplete=1') {throw ('Native pair failure in '+$role)}
        if ($logText -notmatch ($(if($Source41Next3){'SMOKE_NEXT3_COMPLETE role='}elseif($Source41){'SMOKE_SOURCE41_COMPLETE role='}else{'SMOKE_'+$marker+'_COMPLETE role='})+$role+'\b')) {throw ('Missing family completion proof for '+$role)}
        for ($group=0;$group -lt $groups;$group++) {
            $case=[regex]::Match($logText,($(if($Source41Next3){'SMOKE_NEXT3_CASE role='}elseif($Source41){'SMOKE_SOURCE41_CASE role='}else{'SMOKE_'+$marker+'_CASE role='})+$role+' group='+$group+'\b[^\r\n]*'))
            if (-not $case.Success) {throw ('Missing actual grouped outcome '+$role+'/'+$group)}
            $cases+=[ordered]@{role=$role;group=$group;proof=$case.Value}
        }
    }
    if($Source41){
        if($hostText -notmatch 'SMOKE_SOURCE41_IMPACT payload=108[^\r\n]*nominal=320 applied=[1-9][0-9]* nativeContact=1'){
            throw 'Missing actual source108 contact with positive HP damage.'
        }
        $expectedKinds=@(0,6,7,9,14,18,19,902,1000,1017,1018,1019,1020,1023,1024,1025,1026,1032,1034,1035,1037,1038,1042,1046,1052,1053,1055,1058,1182)
        $expectedGroups=@(@(0,6,7,9,14),@(1000,1017,1018,1019,1020,1023),@(1024,1025,1026,1032,1034,1035),@(19,1037,1038,1042,1046,1058),@(0,18,0,1053,1017,1052,1000,1052,1020,1052),@(0,1055,1034,1182,1017,1020,902,1000,902))
        $bindingByRole=@{}
        foreach($role in @('host','client')){
            $text=if($role -eq 'host'){$hostText}else{$clientText}
            $seen=New-Object 'System.Collections.Generic.HashSet[int]';$bindings=@{}
            foreach($m in [regex]::Matches($text,('SMOKE_SOURCE41_KIND role='+$role+' group=(\d+) epoch=(\d+) kind=(\d+) id=(\d+) token=(\d+)[^\r\n]*outcome=pass\b[^\r\n]*'))){
                $g=[int]$m.Groups[1].Value;$kind=[int]$m.Groups[3].Value
                if($expectedKinds -notcontains $kind){throw 'Unexpected cohort kind in native coverage.'}
                [void]$seen.Add($kind)
                # More than one902 actor in group5 is intentional; retain each identity.
                $key=$g.ToString()+'/'+$m.Groups[4].Value
                $bindings[$key]=$m.Groups[2].Value+'/'+$kind+'/'+$m.Groups[5].Value
                $coverage+=[ordered]@{role=$role;group=$g;epoch=[uint32]$m.Groups[2].Value;kind=$kind;id=[int]$m.Groups[4].Value;token=[uint32]$m.Groups[5].Value;proof=$m.Value}
            }
            if($seen.Count -ne 29 -or @($expectedKinds|Where-Object {!$seen.Contains($_)}).Count){throw ('Incomplete actual29 native per-kind coverage: '+$role+' count='+$seen.Count)}
            for($g=0;$g -lt 6;$g++){
                $actualKinds=@($coverage|Where-Object {$_.role -eq $role -and $_.group -eq $g}|ForEach-Object {$_.kind}|Sort-Object)
                $wantedKinds=@($expectedGroups[$g]|Sort-Object)
                if(($actualKinds -join ',') -ne ($wantedKinds -join ',')){throw ('Incomplete exact native actor group '+$role+'/'+$g)}
                if($text -notmatch ('SMOKE_SOURCE41_CASE role='+$role+' group='+$g+'\b[^\r\n]*pauseFreeze=1 commonActorDigest=1')){throw ('Missing actual frozen shared epoch '+$role+'/'+$g)}
            }
            foreach($kind in @(105,108,109)){
                if($text -notmatch ('SMOKE_SOURCE41_PROJECTILE_DRAW role='+$role+'\b[^\r\n]*payload='+$kind+'\b[^\r\n]*actualNativeDraw=1')){throw ('Missing actual native converted projectile draw '+$role+'/'+$kind)}
            }
            $bindingByRole[$role]=$bindings
        }
        if($bindingByRole.host.Count -ne $bindingByRole.client.Count){throw 'Native cohort peer identity counts differ.'}
        foreach($key in $bindingByRole.host.Keys){if(!$bindingByRole.client.ContainsKey($key) -or $bindingByRole.host[$key] -ne $bindingByRole.client[$key]){throw ('Native cohort epoch/kind/ID/generation differs between peers: '+$key)}}
    }
    if($Source41Next3){$coverage=@(Assert-Next3Evidence -HostText $hostText -ClientText $clientText)}
    $tx=@(Get-SnapshotHashes -Text $hostText -Marker SMOKE_SNAPSHOT_TX);$rx=@(Get-SnapshotHashes -Text $clientText -Marker SMOKE_SNAPSHOT_APPLIED)
    $common=@($rx|Where-Object {$tx -contains $_}|Select-Object -Unique)
    if ($common.Count -lt 8) {throw 'Fewer than eight common authoritative snapshots.'}
    $frames=@((Assert-Batch40Frames $hostRoot host 1066 $groups),(Assert-Batch40Frames $clientRoot client 800 $groups))
    $passed=$true;Write-SmokeStatus ('PASS Batch40 '+$Family+' common='+$common.Count)
} catch {
    $errorText=$_.Exception.Message;if ($_.ScriptStackTrace) {$errorText+=' | '+$_.ScriptStackTrace};Write-SmokeStatus ('FAIL Batch40 '+$Family+': '+$errorText)
} finally {
    foreach ($name in $environment.Keys) {[Environment]::SetEnvironmentVariable($name,$environment[$name],'Process')}
    $clientStopped=Stop-OwnedProcess -Process $clientProcess -Role client;$hostStopped=Stop-OwnedProcess -Process $hostProcess -Role host
    if (-not $clientStopped -or -not $hostStopped) {$passed=$false;$errorText+=' Owned process cleanup failed.'}
    Ensure-Directory $runRoot
    $summary=[ordered]@{status=$(if ($passed) {'pass'} else {'fail'});error=$errorText;family=$Family;fixture=$(if($Source41Next3){'Source41-next3-paid-recipes-combat'}elseif($Source41){'Source41-first29-mechanisms'}else{'Batch40-264'});run_id=$runId;
        started_utc=$started.ToString('o');finished_utc=[DateTime]::UtcNow.ToString('o');executable=$GameExe;sha256=$exeHash;protocol=$expectedProtocol;fns=$expectedFns;
        native_grid=$(if($Source41){'10x5 Night/Day and10x6 Fog'}else{'10x5'});source_campaign_complete=$false;factory_setup=$true;source_acquisition_tested=[bool]($Source41Next3 -and $passed);free_prerequisite_factories=[bool]$Source41Next3;
        source41_requested=[bool]$Source41;source41_next3_requested=[bool]$Source41Next3;source_full_parity='Not executed';coverage=$coverage;common_snapshot_hashes=$common;cases=$cases;frames=$frames;owned_cleanup=[bool]($clientStopped -and $hostStopped);artifacts_root=$runRoot}
    if($Source41Next3){$summary.paid_recipe_directions=5;$summary.inverse_gatling_paid='Not executed: fused Gatling is not a selectable seed'}
    Write-Utf8NoBom -Path (Join-Path $runRoot 'summary.json') -Text (($summary|ConvertTo-Json -Depth 8)+[Environment]::NewLine)
}
if ($passed) {exit 0} else {exit 1}
