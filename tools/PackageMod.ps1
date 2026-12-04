#requires -Version 5.1
[CmdletBinding()]
param(
    [string]$RepoRoot = (Split-Path -Parent $PSScriptRoot),
    [Parameter(Mandatory=$true)][string]$OutputDirectory,
    [string]$Tag = ''
)
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
$python = (Get-Command python -ErrorAction Stop).Source
$repo = [IO.Path]::GetFullPath($RepoRoot).TrimEnd('\','/')
$source = Join-Path $repo 'build/ReleaseGOTY_Win32/bin'
$assets = Join-Path $repo 'assets'
$output = [IO.Path]::GetFullPath($OutputDirectory).TrimEnd('\','/')
foreach ($inputDirectory in @($assets,$source,(Join-Path $repo 'third_party/online-licenses'))) {
    if ($output -eq $inputDirectory -or $output.StartsWith($inputDirectory+[IO.Path]::DirectorySeparatorChar,[StringComparison]::OrdinalIgnoreCase)) {
        throw 'Package output must be outside its input directories.'
    }
}
$archive = Join-Path $output 'PvZ-Coop-Win32.zip'
$manifest = Join-Path $output 'update-manifest-Win32.json'
if ((Test-Path -LiteralPath $archive) -or (Test-Path -LiteralPath $manifest)) { throw 'Package outputs already exist; choose a fresh output directory.' }
foreach ($relative in @('PlantsVsZombies.exe','Cursor13.bmp','Cursor13.png','SDL3.dll','SDL3_ttf.dll','bass.dll','datachannel.dll',
    'portaudio_x86.dll','tinyfiledialogs32.dll','avcodec-62.dll','avdevice-62.dll','avfilter-11.dll','avformat-62.dll','avutil-60.dll','swresample-6.dll','swscale-9.dll')) {
    if (!(Test-Path -LiteralPath (Join-Path $source $relative) -PathType Leaf)) { throw "Build runtime input missing: $relative" }
}
$ownedDirectories = @('extension','fusion','locales','videos')
$ownedFiles = @('dependency.pak','ParticleEditor.bat','ScreenSaver.bat')
foreach ($name in $ownedDirectories) {
    if (!(Test-Path -LiteralPath (Join-Path $assets $name) -PathType Container)) { throw "Owned asset directory missing: $name" }
}
foreach ($name in $ownedFiles) {
    if (!(Test-Path -LiteralPath (Join-Path $assets $name) -PathType Leaf)) { throw "Owned asset input missing: $name" }
}
foreach ($item in Get-ChildItem -LiteralPath $assets -Force) {
    if ($item.Name -notin $ownedDirectories -and $item.Name -notin $ownedFiles) { throw "Unclassified assets root entry: $($item.Name)" }
}
foreach ($relative in @('tools/ApplyUpdate.ps1','tools/MakeUpdateManifest.ps1','tools/PackFusionAssets.py','Lawn/Net/NetBuildVersion.h','LICENSE.txt','README.md','docs/ONLINE_SETUP_RU.md')) {
    if (!(Test-Path -LiteralPath (Join-Path $repo $relative) -PathType Leaf)) { throw "Package input missing: $relative" }
}
& $python (Join-Path $repo 'tools/PackFusionAssets.py') --executable (Join-Path $source 'PlantsVsZombies.exe')
if ($LASTEXITCODE -ne 0) { throw 'The game executable does not support compact resources.' }
function NoLinkedInput([string]$path) {
    if ((Get-Item -LiteralPath $path -Force).Attributes -band [IO.FileAttributes]::ReparsePoint) { throw "Linked package resource: $path" }
}
function CopyFile([string]$from,[string]$to) {
    [IO.Directory]::CreateDirectory([IO.Path]::GetDirectoryName($to)) | Out-Null
    # File.Copy copies source bytes, including local build DLL link targets;
    # the distribution must contain regular standalone files, never links.
    [IO.File]::Copy($from,$to,$false)
    NoLinkedInput $to
}
function CopyTree([string]$from,[string]$to) {
    NoLinkedInput $from
    foreach ($item in Get-ChildItem -LiteralPath $from -Recurse -Force) {
        NoLinkedInput $item.FullName
        if (!$item.PSIsContainer) {
            $relative = $item.FullName.Substring($from.Length+1)
            # English packs/dictionaries and user state have separate ownership.
            if (($relative -split '[/\\]') -contains 'remote' -or ($relative -split '[/\\]') -contains 'languages') {
                throw "Remote language content cannot be bundled: $relative"
            }
            CopyFile $item.FullName (Join-Path $to $relative)
        }
    }
}
[IO.Directory]::CreateDirectory($output) | Out-Null
$stage = Join-Path $output ('stage_'+[guid]::NewGuid().ToString('N'))
[IO.Directory]::CreateDirectory($stage) | Out-Null
foreach ($relative in @('PlantsVsZombies.exe','Cursor13.bmp','Cursor13.png')) { CopyFile (Join-Path $source $relative) (Join-Path $stage $relative) }
foreach ($dll in Get-ChildItem -LiteralPath $source -File -Filter '*.dll') { CopyFile $dll.FullName (Join-Path $stage $dll.Name) }
foreach ($name in $ownedDirectories) {
    if ($name -eq 'fusion') {
        & $python (Join-Path $repo 'tools/PackFusionAssets.py') --source (Join-Path $assets $name) --output (Join-Path $stage $name)
        if ($LASTEXITCODE -ne 0) { throw 'Compact Fusion asset packaging failed.' }
    }
    else { CopyTree (Join-Path $assets $name) (Join-Path $stage $name) }
}
foreach ($name in $ownedFiles) { NoLinkedInput (Join-Path $assets $name); CopyFile (Join-Path $assets $name) (Join-Path $stage $name) }
CopyFile (Join-Path $repo 'tools/ApplyUpdate.ps1') (Join-Path $stage 'tools/ApplyUpdate.ps1')
CopyTree (Join-Path $repo 'third_party/online-licenses') (Join-Path $stage 'licenses')
foreach ($relative in @('LICENSE.txt','README.md')) { CopyFile (Join-Path $repo $relative) (Join-Path $stage $relative) }
CopyFile (Join-Path $repo 'docs/ONLINE_SETUP_RU.md') (Join-Path $stage 'ONLINE_SETUP_RU.md')
@'
PvZ Co-op / Fusion mod
=====================
This archive contains the mod executable, runtime libraries and mod resources.
It does not contain the original Plants vs. Zombies game assets.

You must own the original game. Put this mod beside main.pak and the properties
directory from your legally obtained copy, then run PlantsVsZombies.exe.
See README.md and ONLINE_SETUP_RU.md for installation and co-op instructions.

The separate English language pack is downloaded in the game and is not included
here. Game updates preserve original assets, coop.ini, profiles and caches.

Fusion resources use lossless compressed models and shared textures. For a
manual upgrade, replace the previous fusion directory with this archive's
fusion directory to reclaim obsolete files; do not merge the two directories.
'@ | Set-Content -LiteralPath (Join-Path $stage 'INSTALL.txt') -Encoding UTF8
# Fresh staging, no original game/user state directories are enumerated.
# ZipFile includes hidden owned files in the same staged inventory.
Add-Type -AssemblyName System.IO.Compression.FileSystem
[IO.Compression.ZipFile]::CreateFromDirectory($stage,$archive,[IO.Compression.CompressionLevel]::Optimal,$false)
& (Join-Path $repo 'tools/MakeUpdateManifest.ps1') -SourceRoot $stage -ArchivePath $archive -OutputPath $manifest `
    -BuildHeader (Join-Path $repo 'Lawn/Net/NetBuildVersion.h') -Architecture Win32 -Tag $Tag
Write-Output "Package ZIP: $archive"
Write-Output "Update manifest: $manifest"
Write-Output "Verified stage retained: $stage"
