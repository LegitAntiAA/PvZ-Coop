$ErrorActionPreference = 'Stop'
$pvzRepo = Split-Path -Parent $PSScriptRoot
$pvzVswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$pvzMsbuild = & $pvzVswhere -latest -products '*' -requires Microsoft.Component.MSBuild -find 'MSBuild\**\Bin\MSBuild.exe' | Select-Object -First 1
if (-not $pvzMsbuild) { throw 'Visual Studio MSBuild with C++ tools was not found.' }
Push-Location $pvzRepo
try {
    & $pvzMsbuild 'PlantsVsZombies.sln' /t:LawnProject /m:4 /p:Configuration=ReleaseGOTY /p:Platform=Win32 /v:minimal /nologo
    if ($LASTEXITCODE -ne 0) { throw "Game build failed with exit code $LASTEXITCODE." }
    Write-Host (Join-Path $pvzRepo 'build\ReleaseGOTY_Win32\bin\PlantsVsZombies.exe')
}
finally { Pop-Location }
