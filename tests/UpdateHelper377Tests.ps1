#requires -Version 5.1
[CmdletBinding()]
param([string]$HelperPath = '')
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
if (!$HelperPath) { $HelperPath = Join-Path $PSScriptRoot '../tools/ApplyUpdate.ps1' }

# Load only the real process-wait functions, without running an install job.
$tokens = $null; $parseErrors = $null
$ast = [Management.Automation.Language.Parser]::ParseFile((Resolve-Path -LiteralPath $HelperPath), [ref]$tokens, [ref]$parseErrors)
if ($parseErrors.Count) { throw 'Update helper has syntax errors.' }
foreach ($name in @('GetOriginalGameProcess', 'WaitForGame', 'RestartGame')) {
    $definition = @($ast.FindAll({param($node) $node -is [Management.Automation.Language.FunctionDefinitionAst] -and $node.Name -eq $name}, $true))
    if ($definition.Count -ne 1) { throw "Missing helper function: $name" }
    . ([scriptblock]::Create($definition[0].Extent.Text))
}

$script:epoch = [datetime]::SpecifyKind([datetime]'2026-11-28T12:00:00', [DateTimeKind]::Utc)
$script:data = [pscustomobject]@{waitPid=999; waitStart100ns=$epoch.ToFileTimeUtc(); restart=$false}
$script:lookup = ''; $script:lookups = 0; $script:fake = $null
function Get-Process {
    [CmdletBinding()]param([int]$Id)
    $script:lookups++
    if ($script:lookup -in @('missing','denied')) {
        $category = if ($script:lookup -eq 'missing') {[Management.Automation.ErrorCategory]::ObjectNotFound} else {[Management.Automation.ErrorCategory]::PermissionDenied}
        $PSCmdlet.ThrowTerminatingError([Management.Automation.ErrorRecord]::new([InvalidOperationException]::new('lookup rejected'), 'MockProcessLookup', $category, $Id))
    }
    return $script:fake
}
function New-FakeProcess {
    $p = [pscustomobject]@{Exited=$false; StartUtc=$epoch; MissingStart=$false; ExitOnStart=$false; FailHandle=$false; DisposeCalls=0; WaitCalls=0; WaitResult=$true; WaitTimeout=0}
    $p | Add-Member ScriptProperty Handle {if($this.FailHandle){throw 'handle access denied'}; return [intptr]17}
    $p | Add-Member ScriptProperty HasExited {return $this.Exited}
    $p | Add-Member ScriptProperty StartTime {if($this.ExitOnStart){$this.Exited=$true;return $null}; if($this.MissingStart){return $null}; return $this.StartUtc}
    $p | Add-Member ScriptMethod Dispose {$this.DisposeCalls += 1}
    $p | Add-Member ScriptMethod WaitForExit {param($timeout) $this.WaitCalls += 1; $this.WaitTimeout=$timeout; return $this.WaitResult}
    return $p
}
function Assert-True([bool]$condition, [string]$reason) {if(!$condition){throw $reason}}
function Assert-Throws([scriptblock]$action, [string]$pattern) {
    try { & $action } catch {if($_.Exception.Message -match $pattern){return}; throw}
    throw 'Expected rejection did not occur.'
}
$script:passed=0; $script:failed=0
function Case([string]$name, [scriptblock]$test) {
    $script:data.waitPid=999; $script:data.restart=$false
    $script:lookup=''; $script:lookups=0; $script:fake=New-FakeProcess
    try { & $test; $script:passed++; Write-Output ('Passed: '+$name) }
    catch {$script:failed++; Write-Output ('Failed: '+$name+': '+$_.Exception.Message)}
}
Case 'No wait identity performs no lookup' {
    $data.waitPid=0
    Assert-True ($null -eq (GetOriginalGameProcess) -and $script:lookups -eq 0) 'Unexpected process lookup.'
}
Case 'Disappeared PID is already gone' {
    $script:lookup='missing'
    Assert-True ($null -eq (GetOriginalGameProcess)) 'Missing process was retained.'
}
Case 'Lookup permission error is preserved' {
    $script:lookup='denied'
    Assert-Throws {GetOriginalGameProcess} 'Cannot look up original game PID 999'
}
Case 'Exited wrapper is released' {
    $fake.Exited=$true
    Assert-True ($null -eq (GetOriginalGameProcess) -and $fake.DisposeCalls -eq 1) 'Exited wrapper was retained/leaked.'
}
Case 'Exit during StartTime read handles null' {
    $fake.ExitOnStart=$true
    Assert-True ($null -eq (GetOriginalGameProcess) -and $fake.DisposeCalls -eq 1) 'Exit race was not handled.'
}
Case 'Missing StartTime on live process rejects install' {
    $fake.MissingStart=$true
    Assert-Throws {GetOriginalGameProcess} 'Cannot verify original game identity for PID 999'
    Assert-True ($fake.DisposeCalls -eq 1) 'Unknown identity leaked its wrapper.'
}
Case 'Live handle access error rejects install' {
    $fake.FailHandle=$true
    Assert-Throws {GetOriginalGameProcess} 'Cannot verify original game identity for PID 999'
    Assert-True ($fake.DisposeCalls -eq 1) 'Handle failure leaked its wrapper.'
}
Case 'Reused PID is never waited on' {
    $fake.StartUtc=$epoch.AddSeconds(1)
    WaitForGame
    Assert-True ($fake.WaitCalls -eq 0 -and $fake.DisposeCalls -eq 1) 'Unrelated process was waited on.'
}
Case 'Original live identity retains handle for caller' {
    $actual=GetOriginalGameProcess
    Assert-True ([object]::ReferenceEquals($actual,$fake) -and $fake.DisposeCalls -eq 0) 'Live handle was not retained.'
    $actual.Dispose()
}
Case 'Wait targets original process and releases handle' {
    WaitForGame
    Assert-True ($fake.WaitCalls -eq 1 -and $fake.WaitTimeout -eq 120000 -and $fake.DisposeCalls -eq 1) 'Wait contract differs.'
}
Case 'Wait timeout rejects install and releases handle' {
    $fake.WaitResult=$false
    Assert-Throws {WaitForGame} 'The game did not exit; update cancelled'
    Assert-True ($fake.DisposeCalls -eq 1) 'Timed-out wait leaked its handle.'
}
Case 'Restart waits for the original live game to close' {
    $data.restart=$true
    RestartGame
    Assert-True ($fake.DisposeCalls -eq 1) 'Restart guard leaked its handle.'
}
Write-Output ('UpdateHelper377: passed={0} failed={1}' -f $passed,$failed)
if($failed){exit 1}
