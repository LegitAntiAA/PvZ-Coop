#requires -Version 5.1
[CmdletBinding()]
param([Parameter(Mandatory=$true)][string]$FusionRoot,[Parameter(Mandatory=$true)][string]$BakedDirectory)
$ErrorActionPreference='Stop'
$fusion=[IO.Path]::GetFullPath((Resolve-Path -LiteralPath $FusionRoot).Path).TrimEnd('\')
$baked=[IO.Path]::GetFullPath((Resolve-Path -LiteralPath $BakedDirectory).Path).TrimEnd('\')
$manifest=Get-Content -LiteralPath (Join-Path $baked 'manifest.json') -Raw -Encoding UTF8|ConvertFrom-Json
if($manifest.schema-ne 1-or $manifest.bakeRevision-ne 1-or $manifest.portraitSize-ne 160-or !$manifest.complete-or $manifest.ready-ne 369-or $manifest.unavailable-ne 0){throw 'Native portrait export is incomplete'}
$sourcePath=Join-Path $fusion 'almanac/portraits/manifest.json'
$source=Get-Content -LiteralPath $sourcePath -Raw -Encoding UTF8|ConvertFrom-Json
if((Get-FileHash -LiteralPath $sourcePath -Algorithm SHA256).Hash.ToLowerInvariant()-ne $manifest.sourceManifestSha256){throw 'Source portrait manifest hash changed'}
function ContainedFile([string]$Root,[string]$Relative){
    if([IO.Path]::IsPathRooted($Relative)){throw 'Absolute baked/source manifest path rejected'}
    $path=[IO.Path]::GetFullPath((Join-Path $Root $Relative))
    if(!$path.StartsWith(($Root+'\'),[StringComparison]::OrdinalIgnoreCase)-or !(Test-Path -LiteralPath $path -PathType Leaf)){throw ('Missing or escaping portrait input '+$Relative)}
    return $path
}
foreach($item in $manifest.sourceInputs.PSObject.Properties){
    $path=ContainedFile $fusion $item.Name
    $bytes=(Get-Item -LiteralPath $path).Length
    $sha=(Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash.ToLowerInvariant()
    if($item.Name.StartsWith('almanac/portraits/',[StringComparison]::Ordinal)-and $item.Name.EndsWith('.png',[StringComparison]::OrdinalIgnoreCase)){
        $relative=$item.Name.Substring('almanac/portraits/'.Length)
        $proof=$source.textures.PSObject.Properties[$relative]
        if(!$proof){
            # Local aliases must match an existing primary proof by actual bytes/hash.
            $proof=@($source.textures.PSObject.Properties|Where-Object{$_.Value.bytes-eq $bytes-and $_.Value.sha256-eq $sha}|Select-Object -First 1)
        }
        if(!$proof-or $proof.Value.sha256-ne $sha-or $proof.Value.bytes-ne $bytes){throw ('Primary portrait texture proof differs '+$relative)}
    }
    if($bytes-ne $item.Value.bytes-or $sha-ne $item.Value.sha256){throw ('Portrait source closure changed '+$item.Name)}
}
Add-Type -AssemblyName System.Drawing
$images=@{}
try{
    foreach($page in $manifest.pages){
        $path=ContainedFile $baked $page.file
        if([IO.Path]::GetExtension($path)-cne '.png'){throw 'Baked atlas must use exact .png extension'}
        $stem=Join-Path (Split-Path -Parent $path) ([IO.Path]::GetFileNameWithoutExtension($path))
        foreach($extension in @('.tga','.jpg','.gif','.j2k','.jp2')){if(Test-Path -LiteralPath ($stem+$extension)){throw 'Ambiguous baked atlas decoder sibling'}}
        if((Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash.ToLowerInvariant()-ne $page.sha256){throw 'Baked atlas hash differs'}
        $image=[Drawing.Bitmap]::new($path)
        if($image.Width-ne $page.width-or $image.Height-ne $page.height){$image.Dispose();throw 'Baked atlas dimensions differ'}
        if($images.ContainsKey([int]$page.key)){$image.Dispose();throw 'Duplicate native portrait page'}
        $images[[int]$page.key]=$image
    }
    $checked=0
    foreach($group in @('plants','zombies')){
        $expected=@($source.groups.$group.PSObject.Properties.Name|Sort-Object)
        $actual=@($manifest.groups.$group.PSObject.Properties.Name|Sort-Object)
        if(($expected-join ',')-ne ($actual-join ',')){throw ('Native portrait ID coverage differs '+$group)}
        foreach($item in $manifest.groups.$group.PSObject.Properties){
            $entry=$item.Value
            if($entry.status-ne 'ready'-or $entry.visiblePixels-le 0-or !$images.ContainsKey([int]$entry.page)){throw ('Portrait not ready '+$group+'/'+$item.Name)}
            $image=$images[[int]$entry.page];$visible=$false
            if($entry.x-lt 0-or $entry.y-lt 0-or $entry.x+160-gt $image.Width-or $entry.y+160-gt $image.Height){throw 'Portrait crop outside native atlas'}
            for($y=[int]$entry.y;$y-lt $entry.y+160-and !$visible;$y++){
                for($x=[int]$entry.x;$x-lt $entry.x+160;$x++){if($image.GetPixel($x,$y).A-ne 0){$visible=$true;break}}
            }
            if(!$visible){throw ('Actual PNG crop has empty alpha '+$group+'/'+$item.Name)}
            $checked++
        }
    }
    if($checked-ne 369-or $images.Count-ne 12){throw 'Expected281plant+88zombie portraits across12nativepages'}
    Write-Output ('Native portrait asset audit Passed: '+$checked+' nonempty crops;12PNG hashes;sourceInputs='+@($manifest.sourceInputs.PSObject.Properties).Count)
}finally{foreach($image in $images.Values){$image.Dispose()}}
