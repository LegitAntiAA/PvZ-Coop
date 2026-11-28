param(
    [Parameter(Mandatory=$true)][string]$SourceRoot,
    [Parameter(Mandatory=$true)][string]$ArchivePath,
    [Parameter(Mandatory=$true)][string]$OutputPath,
    [Parameter(Mandatory=$true)][string]$BuildHeader,
    [Parameter(Mandatory=$true)][ValidateSet('Win32','x64')][string]$Architecture,
    [string]$Tag = ''
)
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
function Hash([string]$path) {
    $stream=[IO.File]::OpenRead($path);$sha=[Security.Cryptography.SHA256]::Create()
    try { return ([BitConverter]::ToString($sha.ComputeHash($stream))).Replace('-','').ToLowerInvariant() }
    finally { $sha.Dispose();$stream.Dispose() }
}
$root = [IO.Path]::GetFullPath($SourceRoot).TrimEnd('\','/')
if (!(Test-Path -LiteralPath $root -PathType Container)) { throw 'Package source directory is missing.' }
$archive = Get-Item -LiteralPath $ArchivePath
if ($archive.PSIsContainer -or $archive.Extension -ine '.zip') { throw 'Update archive must be a ZIP.' }
$header = Get-Content -LiteralPath $BuildHeader -Raw
if ($header -notmatch 'NET_MOD_BUILD_STRING\s+"([^"\r\n]+)-([a-f0-9]{7,40})-(\d{13})"') { throw 'Build identity header is invalid.' }
$identity = $Matches[1] + '-' + $Matches[2] + '-' + $Matches[3]
$commit = $Matches[2]; [uint64]$stamp = $Matches[3]
$files = @()
if ((Get-Item -LiteralPath $root -Force).Attributes -band [IO.FileAttributes]::ReparsePoint) { throw 'Package source is linked.' }
foreach ($file in Get-ChildItem -LiteralPath $root -Recurse -Force) {
    if ($file.Attributes -band [IO.FileAttributes]::ReparsePoint) { throw 'Package contains a linked file or directory.' }
    if ($file.PSIsContainer) { continue }
    $relative = $file.FullName.Substring($root.Length+1).Replace('\','/')
    $first = ($relative -split '/')[0].ToLowerInvariant()
    if ($first -in @('main.pak','properties','userdata','saves','profiles','coop.ini','languages','.updates','cached','cache','coop_logs','logs') -or
        $relative.StartsWith('remote/',[StringComparison]::OrdinalIgnoreCase)) { throw "Package contains protected or remote-language content: $relative" }
    $files += @{path=$relative;source=$relative;size=[uint64]$file.Length;sha256=(Hash $file.FullName)}
}
if (!($files | Where-Object {$_.path -ieq 'PlantsVsZombies.exe'})) { throw 'Package has no game executable.' }
if (!($files | Where-Object {$_.path.StartsWith('fusion/')})) { throw 'Package is missing Fusion owned resources.' }
Add-Type -AssemblyName System.IO.Compression.FileSystem
$zip = [IO.Compression.ZipFile]::OpenRead($archive.FullName)
try {
    $expected = @{}; foreach ($file in $files) { $expected[$file.path] = $file }
    $seen = [Collections.Generic.HashSet[string]]::new([StringComparer]::OrdinalIgnoreCase)
    foreach ($entry in $zip.Entries) {
        $name = $entry.FullName.Replace('\','/')
        if ($name.EndsWith('/')) { continue }
        if (!$seen.Add($name) -or !$expected.ContainsKey($name) -or
            [uint64]$entry.Length -ne [uint64]$expected[$name].size -or
            (($entry.ExternalAttributes -shr 16) -band 0xF000) -eq 0xA000 -or
            ($entry.ExternalAttributes -band 0x400)) { throw "Archive inventory differs from staged package: $name" }
        $stream = $entry.Open(); $sha = [Security.Cryptography.SHA256]::Create()
        try { $digest = ([BitConverter]::ToString($sha.ComputeHash($stream))).Replace('-','').ToLowerInvariant() }
        finally { $sha.Dispose(); $stream.Dispose() }
        if ($digest -ne $expected[$name].sha256) { throw "Archive content differs from staged package: $name" }
    }
    if ($seen.Count -ne $files.Count) { throw 'Archive is missing staged package files.' }
}
finally { $zip.Dispose() }
$manifest = @{
    schema=1;minimumUpdaterSchema=1;kind='game';releaseId=0;tag=$Tag;releaseUrl='';archive=$archive.Name;locale=''
    build=@{buildId=$identity;commit=$commit;architecture=$Architecture;buildUtcMs=$stamp}
    downloads=@(@{name=$archive.Name;url='';size=[uint64]$archive.Length;sha256=(Hash $archive.FullName);cachePath=''})
    files=@($files | Sort-Object path)
}
$output = [IO.Path]::GetFullPath($OutputPath)
[IO.Directory]::CreateDirectory([IO.Path]::GetDirectoryName($output)) | Out-Null
[IO.File]::WriteAllText($output,($manifest | ConvertTo-Json -Depth 8),[Text.UTF8Encoding]::new($false))
Write-Output "Update manifest: $($files.Count) owned files, $($archive.Length) compressed bytes, $identity"
