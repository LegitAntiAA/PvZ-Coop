param(
    [Parameter(Mandatory=$true)][ValidateSet('Stage','Apply','Recover')][string]$Mode,
    [Parameter(Mandatory=$true)][string]$Job
)
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest

function Full([string]$path) { [IO.Path]::GetFullPath($path) }
function Inside([string]$path,[string]$root) {
    $prefix = (Full $root).TrimEnd('\','/') + [IO.Path]::DirectorySeparatorChar
    (Full $path).StartsWith($prefix,[StringComparison]::OrdinalIgnoreCase)
}
function SafeRelative([string]$path) {
    if (!$path -or [IO.Path]::IsPathRooted($path) -or $path.Contains(':')) { return $false }
    foreach ($part in ($path -split '[/\\]')) {
        if (!$part -or $part -eq '.' -or $part -eq '..' -or $part -match '[<>:"|?*\x00-\x1f]' -or
            $part.EndsWith('.') -or $part.EndsWith(' ') -or
            $part -match '^(?i:CON|PRN|AUX|NUL|COM[1-9]|LPT[1-9])(?:\.|$)') { return $false }
    }
    return $true
}
function Child([string]$root,[string]$relative) {
    if (!(SafeRelative $relative)) { throw "Invalid relative update path: $relative" }
    $path = Full (Join-Path $root $relative)
    if (!(Inside $path $root)) { throw 'Update path escapes its root.' }
    return $path
}
function NoReparse([string]$path,[string]$root) {
    $cursor = Full $path
    while ($cursor -and ($cursor -eq (Full $root) -or (Inside $cursor $root))) {
        if (Test-Path -LiteralPath $cursor) {
            if ((Get-Item -LiteralPath $cursor -Force).Attributes -band [IO.FileAttributes]::ReparsePoint) {
                throw 'Update path contains a reparse point.'
            }
        }
        if ($cursor -eq (Full $root)) { break }
        $cursor = [IO.Path]::GetDirectoryName($cursor)
    }
}
function AtomicText([string]$path,[string]$text) {
    [IO.Directory]::CreateDirectory([IO.Path]::GetDirectoryName($path)) | Out-Null
    $temp = $path + '.tmp'
    $bytes = [Text.UTF8Encoding]::new($false).GetBytes($text)
    $stream = [IO.File]::Open($temp,[IO.FileMode]::Create,[IO.FileAccess]::Write,[IO.FileShare]::None)
    try { $stream.Write($bytes,0,$bytes.Length); $stream.Flush($true) }
    finally { $stream.Dispose() }
    if ([IO.File]::Exists($path)) { [IO.File]::Replace($temp,$path,[NullString]::Value) }
    else { [IO.File]::Move($temp,$path) }
}
function DurableCopy([string]$source,[string]$target,[bool]$overwrite) {
    [IO.File]::Copy($source,$target,$overwrite)
    $stream = [IO.File]::Open($target,[IO.FileMode]::Open,[IO.FileAccess]::Write,[IO.FileShare]::Read)
    try { $stream.Flush($true) } finally { $stream.Dispose() }
}
function Hash([string]$path) {
    $stream=[IO.File]::OpenRead($path);$sha=[Security.Cryptography.SHA256]::Create()
    try { return ([BitConverter]::ToString($sha.ComputeHash($stream))).Replace('-','').ToLowerInvariant() }
    finally { $sha.Dispose();$stream.Dispose() }
}
function Verify([string]$path,$file) {
    if (!(Test-Path -LiteralPath $path -PathType Leaf) -or
        [uint64](Get-Item -LiteralPath $path).Length -ne [uint64]$file.size -or
        (Hash $path) -ne [string]$file.sha256) { throw "Update file verification failed: $($file.path)" }
}
function Protected([string]$path,[string]$kind) {
    $key = $path.Replace('\','/').ToLowerInvariant()
    if ($kind -eq 'language') {
        return !($key -eq 'main.pak' -or $key.StartsWith('languages/en/'))
    }
    $first = ($key -split '/')[0]
    return $first -in @('main.pak','properties','userdata','saves','profiles','coop.ini','languages','.updates','cached','cache','coop_logs','logs')
}

$jobPath = Full $Job
$jobRoot = [IO.Path]::GetDirectoryName($jobPath)
$data = Get-Content -LiteralPath $jobPath -Raw -Encoding UTF8 | ConvertFrom-Json
$installRoot = Full ([string]$data.installRoot)
$jobsRoot = Join-Path $installRoot '.updates/jobs'
if ($data.schema -ne 1 -or !(Inside $jobRoot $jobsRoot) -or
    $jobPath -ne (Join-Path $jobRoot 'state.json') -or $data.kind -notin @('game','language')) { throw 'Invalid update job.' }
NoReparse $jobRoot $installRoot
$stageRoot = Join-Path $jobRoot 'stage'
$downloadRoot = Join-Path $jobRoot 'downloads'
$backupRoot = Join-Path $jobRoot 'backup'
$journalPath = Join-Path $jobRoot 'journal.json'
$files = @($data.files)
if (!$files.Count -or $files.Count -gt 50000) { throw 'Invalid update file count.' }
$seen = [Collections.Generic.HashSet[string]]::new([StringComparer]::OrdinalIgnoreCase)
[uint64]$total = 0
foreach ($file in $files) {
    if (!(SafeRelative $file.path) -or !(SafeRelative $file.source) -or
        !( $seen.Add([string]$file.path.Replace('\','/'))) -or
        (Protected $file.path $data.kind) -or $file.sha256 -notmatch '^[a-f0-9]{64}$') { throw 'Invalid or protected update file.' }
    if ($data.kind -eq 'game' -and $file.source.Replace('\','/') -ne $file.path.Replace('\','/')) { throw 'Game archive path differs from manifest.' }
    $total += [uint64]$file.size
    if ($total -gt 16GB) { throw 'Update exceeds the unpacked size limit.' }
    NoReparse (Child $installRoot $file.path) $installRoot
}
if ($data.kind -eq 'language' -and $data.locale -notin @('en','ru')) { throw 'Invalid target language.' }

function WriteProgress([string]$phase,[uint64]$done,[string]$message='') {
    AtomicText (Join-Path $jobRoot 'progress.json') (@{phase=$phase;done=$done;total=$total;message=$message} | ConvertTo-Json -Compress)
}
function SaveJournal { AtomicText $journalPath ($script:journal | ConvertTo-Json -Depth 12) }
function BackupTarget([string]$relative) {
    $target = Child $installRoot $relative
    NoReparse $target $installRoot
    $backup = Child $backupRoot $relative
    NoReparse $backup $installRoot
    $existed = [IO.File]::Exists($target)
    if ((Test-Path -LiteralPath $target) -and !$existed) { throw 'A directory occupies an update file target.' }
    if ($existed) {
        [IO.Directory]::CreateDirectory([IO.Path]::GetDirectoryName($backup)) | Out-Null
        DurableCopy $target $backup $true
    }
    $script:journal.entries += @{path=$relative;existed=$existed}
    SaveJournal
    return $target
}
function InstallOne([string]$relative,[string]$source) {
    NoReparse $source $installRoot
    $target = Child $installRoot $relative
    $temp = $target + '.pvz-update.tmp'
    if (Test-Path -LiteralPath $temp) { throw 'An update temporary target already exists.' }
    $target = BackupTarget $relative
    [IO.Directory]::CreateDirectory([IO.Path]::GetDirectoryName($target)) | Out-Null
    DurableCopy $source $temp $false
    if ([IO.File]::Exists($target)) { [IO.File]::Replace($temp,$target,[NullString]::Value) }
    else { [IO.File]::Move($temp,$target) }
}
function Rollback {
    $entries = @($script:journal.entries)
    $problems = @()
    for ($i=$entries.Count-1; $i -ge 0; --$i) {
      try {
        $entry = $entries[$i]
        $target = Child $installRoot $entry.path
        NoReparse $target $installRoot
        $temp = $target + '.pvz-update.tmp'
        if ([IO.File]::Exists($temp)) { [IO.File]::Delete($temp) }
        if ($entry.existed) {
            $backup = Child $backupRoot $entry.path
            NoReparse $backup $installRoot
            if (![IO.File]::Exists($target) -or (Hash $target) -ne (Hash $backup)) {
                DurableCopy $backup $target $true
            }
        }
        elseif ([IO.File]::Exists($target)) { [IO.File]::Delete($target) }
      }
      catch { $problems += $_.Exception.Message }
    }
    if ($problems.Count) { throw ('Rollback is incomplete: ' + ($problems -join '; ')) }
    $script:journal.status = 'RolledBack'
    SaveJournal
}
# Return a pinned handle only for the still-live original game. Get-Process
# can return a wrapper while the OS process is exiting; never chain StartTime.
function GetOriginalGameProcess {
    $gameProcessId = [int]$data.waitPid
    if ($gameProcessId -le 0) { return $null }
    try { $process = Get-Process -Id $gameProcessId -ErrorAction Stop }
    catch {
        if ($_.CategoryInfo.Category -eq [Management.Automation.ErrorCategory]::ObjectNotFound) { return $null }
        throw ('Cannot look up original game PID ' + $gameProcessId + ': ' + $_.Exception.Message)
    }
    if ($null -eq $process) { return $null }
    try {
        # Pin the process object before reading identity, so a recycled PID
        # cannot redirect the later WaitForExit to an unrelated process.
        $handle = $process.Handle
        if ($null -eq $handle -or $handle -eq [IntPtr]::Zero) { throw 'Process handle is unavailable.' }
        if ($process.HasExited) { $process.Dispose(); return $null }
        $started = $process.StartTime
        if ($null -eq $started) { throw 'Process start time is unavailable.' }
        $start100ns = [int64]$started.ToUniversalTime().ToFileTimeUtc()
        if ($start100ns -ne [int64]$data.waitStart100ns -or $process.HasExited) {
            $process.Dispose(); return $null
        }
        return $process
    }
    catch {
        $reason = $_.Exception.Message
        $gone = $false
        try { $gone = $process.HasExited }
        catch { $reason += '; exit state unavailable: ' + $_.Exception.Message }
        $process.Dispose()
        if ($gone) { return $null }
        throw ('Cannot verify original game identity for PID ' + $gameProcessId + ': ' + $reason)
    }
}
function WaitForGame {
    $process = GetOriginalGameProcess
    if ($null -eq $process) { return }
    try {
        if (!$process.WaitForExit(120000)) { throw 'The game did not exit; update cancelled.' }
    }
    finally { $process.Dispose() }
}
function RestartGame {
    if (!$data.restart) { return }
    $previous = GetOriginalGameProcess
    if ($null -ne $previous) {
        try { if (!$previous.HasExited) { return } }
        finally { $previous.Dispose() }
    }
    $exe = Child $installRoot 'PlantsVsZombies.exe'
    if ([IO.File]::Exists($exe)) { Start-Process -FilePath $exe -WorkingDirectory $installRoot | Out-Null }
}
function RussianIdentity {
    $metadata = Child $installRoot 'languages/ru/backup.json'
    $ru = Child $installRoot 'languages/ru/main.pak'
    NoReparse $metadata $installRoot; NoReparse $ru $installRoot
    if (![IO.File]::Exists($metadata)) { throw 'Russian backup has no trusted identity.' }
    $identity = Get-Content -LiteralPath $metadata -Raw -Encoding UTF8 | ConvertFrom-Json
    if ($identity.schema -ne 1 -or $identity.sha256 -notmatch '^[a-f0-9]{64}$' -or
        [uint64]$identity.size -eq 0 -or [uint64]$identity.size -gt 16GB) { throw 'Invalid Russian backup identity.' }
    Verify $ru @{path='languages/ru/main.pak';size=$identity.size;sha256=$identity.sha256}
    return $identity
}
function PreserveRussianBackup($english) {
    $ru = Child $installRoot 'languages/ru/main.pak'
    $metadata = Child $installRoot 'languages/ru/backup.json'
    NoReparse $ru $installRoot; NoReparse $metadata $installRoot
    if ([IO.File]::Exists($metadata)) { return (RussianIdentity) }
    $active = Child $installRoot 'main.pak'; NoReparse $active $installRoot
    $localeFile = Child $installRoot 'languages/active.json'; NoReparse $localeFile $installRoot
    if ([IO.File]::Exists($localeFile)) {
        $locale = Get-Content -LiteralPath $localeFile -Raw -Encoding UTF8 | ConvertFrom-Json
        if ($locale.locale -ne 'ru') { throw 'Cannot establish original Russian backup while another language is active.' }
    }
    if (![IO.File]::Exists($active)) { throw 'Original Russian main.pak is unavailable.' }
    $identity = @{schema=1;size=[uint64](Get-Item -LiteralPath $active).Length;sha256=(Hash $active)}
    if (!$identity.size -or $identity.sha256 -eq $english.sha256) { throw 'Original Russian main.pak is unavailable.' }
    if ([IO.File]::Exists($ru)) {
        # An existing file is not authority: only a matching still-active RU
        # original can establish the first durable identity.
        Verify $ru @{path='languages/ru/main.pak';size=$identity.size;sha256=$identity.sha256}
    }
    else {
        # Copy into the private job, flush and verify before the atomic rename.
        # An interruption leaves only a disposable private partial file.
        $partial = Child $jobRoot 'russian-backup.partial'; NoReparse $partial $installRoot
        DurableCopy $active $partial $true
        Verify $partial @{path='main.pak';size=$identity.size;sha256=$identity.sha256}
        [IO.Directory]::CreateDirectory([IO.Path]::GetDirectoryName($ru)) | Out-Null
        [IO.File]::Move($partial,$ru)
    }
    # Must be durable before the transaction may replace the active main.pak.
    AtomicText $metadata ($identity | ConvertTo-Json)
    return (RussianIdentity)
}

try {
    if ($Mode -eq 'Stage') {
        if (Test-Path -LiteralPath $stageRoot) {
            NoReparse $stageRoot $jobRoot
            foreach ($item in Get-ChildItem -LiteralPath $stageRoot -Recurse -Force) {
                if ($item.Attributes -band [IO.FileAttributes]::ReparsePoint) { throw 'Staging cleanup contains a reparse point.' }
            }
            # The verified absolute target is this job's private staging directory.
            if (!(Inside (Full $stageRoot) $jobRoot)) { throw 'Invalid staging cleanup target.' }
            Remove-Item -LiteralPath $stageRoot -Recurse -Force
        }
        [IO.Directory]::CreateDirectory($stageRoot) | Out-Null
        WriteProgress 'Preparing' 0
        if ($data.archive) {
            Add-Type -AssemblyName System.IO.Compression.FileSystem
            $archivePath = Child $downloadRoot ([string]$data.archive)
            NoReparse $archivePath $installRoot
            $archive = [IO.Compression.ZipFile]::OpenRead($archivePath)
            try {
                $expected = @{}
                foreach ($file in $files) { $expected[$file.source.Replace('\','/')] = $file }
                $found = [Collections.Generic.HashSet[string]]::new([StringComparer]::OrdinalIgnoreCase)
                [uint64]$done = 0
                foreach ($entry in $archive.Entries) {
                    $name = $entry.FullName.Replace('\','/')
                    if ($name.EndsWith('/')) {
                        if (!(SafeRelative $name.TrimEnd('/'))) { throw 'Unsafe ZIP directory.' }
                        continue
                    }
                    if (!(SafeRelative $name) -or !$found.Add($name) -or !$expected.ContainsKey($name) -or
                        (($entry.ExternalAttributes -shr 16) -band 0xF000) -eq 0xA000 -or
                        ($entry.ExternalAttributes -band 0x400)) { throw 'Unexpected, linked or unsafe ZIP entry.' }
                    $file = $expected[$name]
                    if ([uint64]$entry.Length -ne [uint64]$file.size) { throw 'ZIP entry size differs from manifest.' }
                    $target = Child $stageRoot $file.path
                    [IO.Directory]::CreateDirectory([IO.Path]::GetDirectoryName($target)) | Out-Null
                    [IO.Compression.ZipFileExtensions]::ExtractToFile($entry,$target,$false)
                    Verify $target $file
                    $done += [uint64]$file.size
                    WriteProgress 'Preparing' $done
                }
                if ($found.Count -ne $files.Count) { throw 'ZIP is missing manifest files.' }
            }
            finally { $archive.Dispose() }
        }
        else {
            foreach ($file in $files) {
                $source = Child $downloadRoot $file.source
                NoReparse $source $installRoot
                Verify $source $file
                $target = Child $stageRoot $file.path
                [IO.Directory]::CreateDirectory([IO.Path]::GetDirectoryName($target)) | Out-Null
                [IO.File]::Copy($source,$target,$false)
            }
        }
        $exeFile = $files | Where-Object {$_.path -ieq 'PlantsVsZombies.exe'} | Select-Object -First 1
        if ($data.kind -eq 'game') {
            if (!$exeFile) { throw 'Game update has no executable.' }
            $stream = [IO.File]::OpenRead((Child $stageRoot $exeFile.path))
            $reader = [IO.BinaryReader]::new($stream)
            try {
                if ($reader.ReadUInt16() -ne 0x5A4D) { throw 'Update executable has no DOS header.' }
                $stream.Position = 0x3C; $pe = $reader.ReadInt32(); $stream.Position = $pe
                if ($reader.ReadUInt32() -ne 0x4550) { throw 'Update executable has no PE header.' }
                $machine = $reader.ReadUInt16()
                if (($data.build.architecture -eq 'Win32' -and $machine -ne 0x14C) -or
                    ($data.build.architecture -eq 'x64' -and $machine -ne 0x8664)) { throw 'Update executable architecture differs.' }
            }
            finally { $reader.Dispose() }
        }
        WriteProgress 'Ready' $total
        exit 0
    }

    WaitForGame
    if (Test-Path -LiteralPath $journalPath) {
        $script:journal = Get-Content -LiteralPath $journalPath -Raw -Encoding UTF8 | ConvertFrom-Json
        if ($script:journal.status -eq 'Applying') { Rollback }
    }
    if ($Mode -eq 'Recover') { RestartGame; exit 0 }
    foreach ($file in $files) { Verify (Child $stageRoot $file.path) $file }
    if ($data.kind -eq 'language') {
        $pak = $files | Where-Object {$_.path -ieq 'main.pak'} | Select-Object -First 1
        if (!$pak) { throw 'Language update has no main.pak.' }
        if ($data.locale -eq 'en') { $ruIdentity = PreserveRussianBackup $pak }
        else {
            $ruIdentity = RussianIdentity
            if ($pak.sha256 -ne $ruIdentity.sha256 -or [uint64]$pak.size -ne [uint64]$ruIdentity.size) { throw 'Russian restore does not match the trusted original.' }
        }
    }
    $script:journal = @{schema=1;status='Applying';entries=@()}
    SaveJournal
    foreach ($file in $files) {
        InstallOne $file.path (Child $stageRoot $file.path)
    }
    if ($data.kind -eq 'game') {
        $installedPath = Join-Path $installRoot '.updates/installed.json'
        if ([IO.File]::Exists($installedPath)) {
            $previous = Get-Content -LiteralPath $installedPath -Raw -Encoding UTF8 | ConvertFrom-Json
            foreach ($old in @($previous.files)) {
                if ((SafeRelative $old.path) -and !(Protected $old.path 'game') -and !$seen.Contains($old.path.Replace('\','/'))) {
                    $target = BackupTarget $old.path
                    if ([IO.File]::Exists($target)) { [IO.File]::Delete($target) }
                }
            }
        }
        $metadata = Join-Path $jobRoot 'installed-new.json'
        AtomicText $metadata ($data | ConvertTo-Json -Depth 16)
        InstallOne '.updates/installed.json' $metadata
    }
    else {
        $metadata = Join-Path $jobRoot 'language-new.json'
        $pak = $files | Where-Object {$_.path -ieq 'main.pak'} | Select-Object -First 1
        if (!$pak) { throw 'Language update has no main.pak.' }
        AtomicText $metadata (@{schema=1;locale=$data.locale;pakSha256=$pak.sha256;backupSha256=$ruIdentity.sha256} | ConvertTo-Json)
        InstallOne 'languages/active.json' $metadata
    }
    $script:journal.status = 'Committed'
    SaveJournal
    $data.phase = 'Applied'
    AtomicText $jobPath ($data | ConvertTo-Json -Depth 16)
    WriteProgress 'Applied' $total
    RestartGame
}
catch {
    $reason = $_.Exception.Message
    $rollbackSafe = $true
    if ($Mode -ne 'Stage' -and (Test-Path -LiteralPath $journalPath)) {
        try {
            $script:journal = Get-Content -LiteralPath $journalPath -Raw -Encoding UTF8 | ConvertFrom-Json
            if ($script:journal.status -eq 'Applying') { Rollback }
        }
        catch { $reason += '; rollback failed: ' + $_.Exception.Message; $rollbackSafe = $false }
    }
    WriteProgress 'Failed' 0 $reason
    if ($Mode -ne 'Stage' -and $rollbackSafe) { RestartGame }
    Write-Error $reason -ErrorAction Continue
    exit 1
}
