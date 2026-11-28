#requires -Version 5.1
[CmdletBinding()]
param([ValidateSet(1,4,7,10,11,12,13)][int]$Level=10,[int]$TimeoutSeconds=240,[string]$ArtifactsRoot='')
$requestedLevel377=$Level;$requestedTimeout377=$TimeoutSeconds;$requestedArtifacts377=$ArtifactsRoot
$repo377=[IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..\..'))
. (Join-Path $PSScriptRoot 'RunCoopSmoke.ps1') -FunctionsOnly -Background
$Level=$requestedLevel377;$TimeoutSeconds=$requestedTimeout377;$ArtifactsRoot=$requestedArtifacts377
$exe377=Join-Path $repo377 'build\ReleaseGOTY_Win32\bin\PlantsVsZombies.exe'
if(!$ArtifactsRoot){$ArtifactsRoot=Join-Path $repo377 'work\fusion\stage377\mystery'}
$runId377=[Guid]::NewGuid().ToString('N')
$run377=Join-Path $ArtifactsRoot ('run_'+$runId377)
$port377=Get-FreeLoopbackPort
$processes377=@();$roots377=@();$results377=@();$failure377='';$common377=@();$slots377=@();$plants377=@()
$environment377=@{}
foreach($name in @('PVZ_COOP_SMOKE_FUSION_NATIVE','PVZ_COOP_SMOKE_MYSTERY377','PVZ_COOP_SMOKE_MYSTERY377_LEVEL','PVZ_COOP_SMOKE_HIDE_CONTROL_CHAT')){
    $environment377[$name]=[Environment]::GetEnvironmentVariable($name,'Process')
}
try {
    if(@(Get-CimInstance Win32_Process -Filter "Name='PlantsVsZombies.exe'").Count){throw 'Existing game running; not touched.'}
    $env:PVZ_COOP_SMOKE_FUSION_NATIVE='1';$env:PVZ_COOP_SMOKE_MYSTERY377='1'
    $env:PVZ_COOP_SMOKE_MYSTERY377_LEVEL=[string]$Level;$env:PVZ_COOP_SMOKE_HIDE_CONTROL_CHAT='1'
    $cached377=Join-Path $repo377 'work\fusion\batch40-269\smoke-cached-sounds\sounds'
    for($index377=0;$index377 -lt 3;$index377++) {
        $role377=if(!$index377){'host'}else{'client'}
        $root377=Join-Path $run377 ('peer'+$index377);$roots377+=$root377
        $app377=Join-Path $root377 'appdata';$log377=Join-Path $root377 'logs'
        Ensure-Directory $app377;Ensure-Directory $log377
        if(Test-Path -LiteralPath $cached377){$cache377=Join-Path $app377 'cached';Ensure-Directory $cache377;Copy-Item -LiteralPath $cached377 -Destination $cache377 -Recurse}
        $nick377='Mystery377_'+$index377
        Write-CoopConfig -Path (Join-Path $root377 'coop.ini') -Nickname $nick377 -WindowWidth 1066 -WindowHeight 600
        Add-Content -LiteralPath (Join-Path $root377 'coop.ini') -Encoding utf8 -Value @(
            ('fusion_source_completed='+([uint64]([Math]::Pow(2,$Level-1)-1))),
            'fusion_source_cycle=1',('fusion_source_frontier='+$Level))
        Write-SmokeManifest -Path (Join-Path $root377 'smoke.ini') -Role $role377 -Nickname $nick377 `
            -AppDataDirectory $app377 -ConfigPath (Join-Path $root377 'coop.ini') -LogDirectory $log377 `
            -ResultPath (Join-Path $root377 'result.json') -SelectedPort $port377 -SelectedMode fusion_validation `
            -SelectedLevel 1 -SelectedSeed 424242 -SelectedTimeoutMs ($TimeoutSeconds*1000) -RequiredSnapshots 8 -SelectedSkipIntro 0
        $process377=Start-SmokeProcess -Executable $exe377 -WorkingDirectory (Split-Path $exe377) `
            -ManifestPath (Join-Path $root377 'smoke.ini') -Role $role377 -RunId $runId377 -EnableUnicodeChat $false
        $processes377+=$process377
        if(!$index377){Wait-ForLogPattern -LogDirectory $log377 -Pattern ('(?im)host listening port='+$port377+'\b') -Process $process377 -Role host -TimeoutSeconds 90}
    }
    $deadline377=[DateTime]::UtcNow.AddSeconds($TimeoutSeconds)
    while([DateTime]::UtcNow -lt $deadline377) {
        $ready377=$true
        for($i377=0;$i377 -lt 3;$i377++) {
            $path377=Join-Path $roots377[$i377] 'result.json'
            if(Test-Path -LiteralPath $path377) {
                $result377=Get-Content -LiteralPath $path377 -Raw | ConvertFrom-Json
                if($result377.status -ne 'pass'){throw ('Peer'+$i377+' failed: '+($result377|ConvertTo-Json -Compress))}
            } else {
                $ready377=$false
                if($processes377[$i377].HasExited){throw ('Peer'+$i377+' exited without result.')}
            }
        }
        if($ready377){break}
        Start-Sleep -Milliseconds 200
    }
    if(!$ready377){throw 'Three-peer Mystery deadline.'}
    for($i377=0;$i377 -lt 3;$i377++) {
        $results377+=Get-Content -LiteralPath (Join-Path $roots377[$i377] 'result.json') -Raw | ConvertFrom-Json
        $text377=Get-CombinedLogText (Join-Path $roots377[$i377] 'logs')
        $complete377=[regex]::Matches($text377,('SMOKE_MYSTERY377_COMPLETE slot=([012]) epoch=\d+ level='+$Level+'\b[^\r\n]*clientPurchase=1 restart=NotExecuted'))
        if($complete377.Count -ne 1){throw ('Missing/duplicate real reveal+purchase checkpoint in peer'+$i377)}
        $actualSlot377=[int]$complete377[0].Groups[1].Value
        if(!$i377 -and $actualSlot377 -ne 0){throw 'The host directory did not report authoritative slot0.'}
        $slots377+=@{directory=('peer'+$i377);slot=$actualSlot377}
        $purchase377=[regex]::Matches($text377,('SMOKE_MYSTERY377_PURCHASE slot='+$actualSlot377+' sid=\d+ plant=([1-9]\d*) token=([1-9]\d*) owner=1 kind=(\d+) price=(\d+) sunBefore=(\d+) sunAfter=(\d+) cooldown=([1-9]\d*) first=\d+ later=\d+ clientSDL=1'))
        if($purchase377.Count -ne 1){throw ('Missing/duplicate exact purchase proof in peer'+$i377)}
        $plants377+=($purchase377[0].Groups[1].Value+'_'+$purchase377[0].Groups[2].Value+'_'+$purchase377[0].Groups[3].Value)
        if([int]$purchase377[0].Groups[5].Value-[int]$purchase377[0].Groups[6].Value -ne [int]$purchase377[0].Groups[4].Value){throw 'Purchase proof does not debit its exact displayed price.'}
        if($text377 -match 'SMOKE_FAIL|native Fusion snapshot[^\r\n]*rejected|Access Violation'){throw 'Native rejection/crash detected.'}
        $marker377=if(!$i377){'SMOKE_SNAPSHOT_TX'}else{'SMOKE_SNAPSHOT_APPLIED'}
        $hashes377=@(Get-SnapshotHashes -Text $text377 -Marker $marker377)
        if(!$i377){$hostHashes377=$hashes377}else{
            $matches377=@($hashes377|Where-Object{$hostHashes377 -contains $_}|Select-Object -Unique)
            if($matches377.Count -lt 8){throw ('Too few shared hashes peer'+$i377)}
            $common377+=@{directory=('peer'+$i377);slot=$actualSlot377;count=$matches377.Count}
        }
        foreach($name377 in @('pending','revealed','held','purchased','complete')) {
            if(!(Test-Path -LiteralPath (Join-Path $roots377[$i377] ('mystery377_'+$name377+'.bmp')))){throw 'Missing renderer frame.'}
        }
    }
    $uniqueSlots377=@($slots377 | ForEach-Object {$_.slot} | Sort-Object -Unique)
    if(($uniqueSlots377 -join ',') -ne '0,1,2'){throw 'Actual peer slots must be exactly0,1,2 without duplicates.'}
    if(@($plants377|Select-Object -Unique).Count -ne 1){throw 'The three peers disagree on purchased plant id/token/sourcekind.'}
} catch {$failure377=$_.Exception.Message;Write-SmokeStatus ('FAIL Mystery377: '+$failure377)}
finally {
    foreach($name in $environment377.Keys){[Environment]::SetEnvironmentVariable($name,$environment377[$name],'Process')}
    for($i377=$processes377.Count-1;$i377 -ge 0;$i377--){[void](Stop-OwnedProcess -Process $processes377[$i377] -Role ('peer'+$i377))}
    Ensure-Directory $run377
    Write-Utf8NoBom -Path (Join-Path $run377 'summary.json') -Text (([ordered]@{status=$(if($failure377){'failed'}else{'passed'});level=$Level;peers=3;failure=$failure377;slots=$slots377;common=$common377;plants=$plants377;restart='Not executed';transitionFromPreviousVictory='Not executed';results=$results377}|ConvertTo-Json -Depth 8)+[Environment]::NewLine)
}
Write-SmokeStatus ('Mystery377 artifacts: '+$run377)
if($failure377){exit 1}
