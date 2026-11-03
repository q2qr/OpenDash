# Windows build profile: builds GeometryDash.sln with the newest installed Visual Studio and optionally runs it.
#
#   .\proj.win32\build.ps1                 # Debug build
#   .\proj.win32\build.ps1 -Release -Run   # Release build, then launch
#   .\proj.win32\build.ps1 -Apk path\to\gd1.710.apk   # also extract the game assets into Resources\ first
#
# Expects this repo at cocos2d-x\projects\GD (the README's recursive clone); a junction to it works too.
# Engine fixes in engine.patch (next to this script) are applied to the engine checkout automatically.
param(
    [switch]$Release,
    [switch]$Run,
    [string]$Apk
)
$ErrorActionPreference = 'Stop'

# Resolve through the projects\GD path so the solution's ..\..\..\ engine paths line up even via a junction
$gd = Split-Path $PSScriptRoot -Parent
$engine = Resolve-Path "$gd\..\.." -ErrorAction SilentlyContinue
if (-not $engine -or -not (Test-Path "$engine\cocos2dx\proj.win32")) {
    throw "cocos2d-x engine not found two levels above $gd. Clone https://github.com/aloaf812/cocos2d-x recursively (see README)."
}

# engine.patch: fixes the engine needs for modern MSVC, plus engine functions the decomp relies on
# (decompiled DS_Dictionary methods). Applied once; skipped if already applied.
$patch = "$PSScriptRoot\engine.patch"
$ErrorActionPreference = 'Continue'  # git writes to stderr on a failed --check; PS 5.1 would throw on it
git -C $engine apply --check --reverse $patch 2>$null
if ($LASTEXITCODE) {
    git -C $engine apply $patch
    if ($LASTEXITCODE) { throw "engine.patch does not apply to $engine (engine fork changed?)" }
    Write-Host "Applied engine.patch to $engine"
}
$ErrorActionPreference = 'Stop'

if ($Apk) {
    Add-Type -AssemblyName System.IO.Compression.FileSystem
    $zip = [IO.Compression.ZipFile]::OpenRead((Resolve-Path $Apk))
    try {
        foreach ($e in $zip.Entries) {
            if ($e.FullName -like 'assets/*' -and $e.Name) {
                $dest = Join-Path "$gd\Resources" $e.FullName.Substring(7)
                New-Item -ItemType Directory -Force (Split-Path $dest) | Out-Null
                [IO.Compression.ZipFileExtensions]::ExtractToFile($e, $dest, $true)
            }
        }
    } finally { $zip.Dispose() }
    Write-Host "Extracted assets to $gd\Resources"
}

$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$msbuild = & $vswhere -latest -prerelease -requires Microsoft.Component.MSBuild -find 'MSBuild\**\Bin\MSBuild.exe' | Select-Object -First 1
if (-not $msbuild) { throw 'MSBuild not found; install Visual Studio with the "Desktop development with C++" workload.' }

# The checked-in projects only list VS2010-2013 toolsets; pick the toolset matching this Visual Studio.
$vsVer = [int](& $vswhere -latest -prerelease -property installationVersion).Split('.')[0]
$toolset = @{ 16 = 'v142'; 17 = 'v143'; 18 = 'v145' }[$vsVer]
if (-not $toolset) { $toolset = 'v143' }

$config = if ($Release) { 'Release' } else { 'Debug' }
& $msbuild "$gd\proj.win32\GeometryDash.sln" /m /nologo /v:minimal `
    /p:Configuration=$config /p:Platform=Win32 /p:PlatformToolset=$toolset /p:WindowsTargetPlatformVersion=10.0
if ($LASTEXITCODE) { throw "Build failed ($LASTEXITCODE)" }

$out = "$gd\proj.win32\$config.win32"
Write-Host "Built $out\GeometryDash.exe"
if ($Run) {
    Start-Process "$out\GeometryDash.exe" -WorkingDirectory $out
}
