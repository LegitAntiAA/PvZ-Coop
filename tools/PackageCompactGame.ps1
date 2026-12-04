#requires -Version 5.1
[CmdletBinding()]
param(
    [string]$RepoRoot = (Split-Path -Parent $PSScriptRoot),
    [Parameter(Mandatory=$true)][string]$OutputDirectory
)
$ErrorActionPreference='Stop'
Set-StrictMode -Version Latest
$repo=[IO.Path]::GetFullPath($RepoRoot).TrimEnd('\','/')
$source=Join-Path $repo 'build/ReleaseGOTY_Win32/bin'
$output=[IO.Path]::GetFullPath($OutputDirectory).TrimEnd('\','/')
if($output -eq $source -or $output.StartsWith($source+[IO.Path]::DirectorySeparatorChar,[StringComparison]::OrdinalIgnoreCase)){
    throw 'Compact output must be outside the working game directory.'
}
if(Test-Path -LiteralPath $output){throw 'Choose a new compact output directory.'}
$python=(Get-Command python -ErrorAction Stop).Source
if(!(Test-Path -LiteralPath (Join-Path $source 'PlantsVsZombies.exe'))){throw 'Build the game first.'}
& $python (Join-Path $repo 'tools/PackFusionAssets.py') --executable (Join-Path $source 'PlantsVsZombies.exe')
if($LASTEXITCODE -ne 0){throw 'The game executable does not support compact resources.'}
$executableHash=(Get-FileHash -LiteralPath (Join-Path $source 'PlantsVsZombies.exe') -Algorithm SHA256).Hash
$finalOutput=$output
$output=$finalOutput+'.packing_'+[guid]::NewGuid().ToString('N')
[IO.Directory]::CreateDirectory($output)|Out-Null
# This is a private playable copy. The public mod-only package continues to
# exclude original main.pak/properties; no user configuration or logs are copied.
foreach($name in @('PlantsVsZombies.exe','Cursor13.bmp','Cursor13.png','main.pak','dependency.pak','ParticleEditor.bat','ScreenSaver.bat')){
    $path=Join-Path $source $name
    if(Test-Path -LiteralPath $path -PathType Leaf){[IO.File]::Copy($path,(Join-Path $output $name),$false)}
}
foreach($dll in Get-ChildItem -LiteralPath $source -File -Filter '*.dll'){
    [IO.File]::Copy($dll.FullName,(Join-Path $output $dll.Name),$false)
}
foreach($name in @('extension','locales','videos','properties','licenses','tools')){
    $directory=Join-Path $source $name
    if(Test-Path -LiteralPath $directory -PathType Container){Copy-Item -LiteralPath $directory -Destination (Join-Path $output $name) -Recurse}
}
& $python (Join-Path $repo 'tools/PackFusionAssets.py') --source (Join-Path $source 'fusion') --output (Join-Path $output 'fusion')
if($LASTEXITCODE -ne 0){throw "Compact asset packaging failed ($LASTEXITCODE); partial output retained for inspection."}
if((Get-FileHash -LiteralPath (Join-Path $source 'PlantsVsZombies.exe') -Algorithm SHA256).Hash -ne $executableHash){throw 'The executable changed during packaging; rebuild and package again.'}
# Publish only the complete, verified playable directory.
[IO.Directory]::Move($output,$finalOutput)
Write-Output "Compact game: $finalOutput"
