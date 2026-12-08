# Windows build profile: builds GeometryDash.sln with the newest installed Visual Studio and optionally runs it.
#
#   .\proj.win32\build.ps1                 # Debug build
#   .\proj.win32\build.ps1 -Release -Run   # Release build, then launch
#   .\proj.win32\build.ps1 -Apk path\to\gd1.710.apk   # also extract the game assets into Resources\ first
#   .\proj.win32\build.ps1 -FmodDll path\to\fmod.dll  # 1.9+: FMOD 1.5.10 from the 1.9 PC build (copied once)
#
# Expects this repo at cocos2d-x\projects\GD (the README's recursive clone); a junction to it works too.
# Engine patches (..\engine-robtop.patch, then engine-win32.patch next to this script) are applied to the engine checkout automatically.
param(
    [switch]$Release,
    [switch]$Run,
    [string]$Apk,
    [string]$FmodDll
)
$ErrorActionPreference = 'Stop'

# Resolve through the projects\GD path so the solution's ..\..\..\ engine paths line up even via a junction
$gd = Split-Path $PSScriptRoot -Parent
$engine = Resolve-Path "$gd\..\.." -ErrorAction SilentlyContinue
if (-not $engine -or -not (Test-Path "$engine\cocos2dx\proj.win32")) {
    throw "cocos2d-x engine not found two levels above $gd. Clone https://github.com/aloaf812/cocos2d-x recursively (see README)."
}

# Engine patches, applied in order, each only once:
#   ..\engine-robtop.patch   RobTop's engine changes decompiled from the 1.71 binary (all platforms)
#   engine-win32.patch       Windows port only: modern MSVC fixes, win32 audio volume, save folder,
#                            ObjectDecoder hook for the engine DLL. Applies on top of the robtop patch.
# An engine that had the old single engine.patch applied already counts as both applied.
$patches = @("$gd\engine-robtop.patch", "$PSScriptRoot\engine-win32.patch")
$ErrorActionPreference = 'Continue'  # git writes to stderr on a failed --check; PS 5.1 would throw on it
# Each version branch carries its own engine patches. Copies of the ones last applied are kept in
# .gd-applied in the engine; when this branch's differ (another branch was built last), undo those first.
$kept = "$engine\.gd-applied"
$other = $false
if (Test-Path $kept) {
    for ($i = 0; $i -lt $patches.Count; $i++) {
        if ((Get-FileHash "$kept\$i.patch").Hash -ne (Get-FileHash $patches[$i]).Hash) { $other = $true }
    }
}
if ($other) {
    for ($i = $patches.Count - 1; $i -ge 0; $i--) {
        git -C $engine apply --reverse "$kept\$i.patch"
        if ($LASTEXITCODE) { throw "could not undo the engine patch $kept\$i.patch left by another branch" }
    }
    Write-Host "Undid another branch's engine patches"
}
# Find how many patches are already applied: a later patch only reverse-applies once the earlier ones are in.
$applied = 0
for ($i = $patches.Count - 1; $i -ge 0; $i--) {
    git -C $engine apply --check --reverse $patches[$i] 2>$null
    if (-not $LASTEXITCODE) { $applied = $i + 1; break }
}
for ($i = $applied; $i -lt $patches.Count; $i++) {
    $name = Split-Path $patches[$i] -Leaf
    git -C $engine apply $patches[$i]
    if ($LASTEXITCODE) { throw "$name does not apply to $engine (engine fork changed?)" }
    Write-Host "Applied $name to $engine"
}
New-Item -ItemType Directory -Force $kept | Out-Null
for ($i = 0; $i -lt $patches.Count; $i++) { Copy-Item $patches[$i] "$kept\$i.patch" }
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
$out = "$gd\proj.win32\$config.win32"
New-Item -ItemType Directory -Force $out | Out-Null

# 1.9 plays audio through FMOD. RobTop's fmod.dll (1.5.10, from the 1.9 PC build) isn't in the repo: it is copied in
# once with -FmodDll; fmod.lib is made from proj.win32\fmod\fmod.def (the dll's own export names).
if ($FmodDll) { Copy-Item $FmodDll "$out\fmod.dll" -Force }
if (-not (Test-Path "$out\fmod.dll")) { throw "fmod.dll missing: pass -FmodDll path\to\fmod.dll (from the 1.9 PC build)" }
$def = "$gd\proj.win32\fmod\fmod.def"
if (-not (Test-Path "$out\fmod.lib") -or (Get-Item $def).LastWriteTime -gt (Get-Item "$out\fmod.lib").LastWriteTime) {
    $lib = & $vswhere -latest -prerelease -find 'VC\Tools\MSVC\**\bin\Hostx64\x86\lib.exe' | Select-Object -Last 1
    if (-not $lib) { throw 'lib.exe not found (Visual Studio C++ tools)' }
    & $lib /nologo /def:$def /machine:x86 /out:"$out\fmod.lib" | Out-Null
    if ($LASTEXITCODE) { throw "could not make fmod.lib from $def" }
}

& $msbuild "$gd\proj.win32\GeometryDash.sln" /m /nologo /v:minimal `
    /p:Configuration=$config /p:Platform=Win32 /p:PlatformToolset=$toolset /p:WindowsTargetPlatformVersion=10.0
if ($LASTEXITCODE) { throw "Build failed ($LASTEXITCODE)" }

Write-Host "Built $out\GeometryDash.exe"
if ($Run) {
    Start-Process "$out\GeometryDash.exe" -WorkingDirectory $out
}
