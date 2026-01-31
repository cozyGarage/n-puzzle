# Build script for N-Puzzle Solver on Windows
# Requires MinGW-w64, MSYS2, or Visual Studio Build Tools

param(
    [switch]$Clean,
    [switch]$Debug,
    [switch]$Help
)

$ProjectRoot = $PSScriptRoot
$SrcDir = Join-Path $ProjectRoot "src"
$IncDir = Join-Path $ProjectRoot "include"
$ObjDir = Join-Path $ProjectRoot "obj"
$Target = Join-Path $ProjectRoot "npuzzle.exe"

$Sources = @(
    "main.cpp",
    "puzzle.cpp",
    "heuristics.cpp",
    "solver.cpp"
)

function Show-Help {
    Write-Host "N-Puzzle Solver Build Script" -ForegroundColor Cyan
    Write-Host ""
    Write-Host "Usage: .\build.ps1 [-Clean] [-Debug] [-Help]"
    Write-Host ""
    Write-Host "Options:"
    Write-Host "  -Clean   Remove build artifacts"
    Write-Host "  -Debug   Build with debug symbols"
    Write-Host "  -Help    Show this help"
    Write-Host ""
    Write-Host "Requirements: g++ (MinGW-w64) or cl.exe (Visual Studio)"
}

function Find-Compiler {
    # Check for g++ in PATH
    $gpp = Get-Command "g++" -ErrorAction SilentlyContinue
    if ($gpp) { return @("g++", "mingw") }
    
    # Check MSYS2 locations
    $msys2Paths = @(
        "C:\msys64\mingw64\bin\g++.exe",
        "C:\msys64\ucrt64\bin\g++.exe",
        "C:\msys64\clang64\bin\clang++.exe"
    )
    foreach ($path in $msys2Paths) {
        if (Test-Path $path) { return @($path, "mingw") }
    }
    
    # Check for cl.exe (Visual Studio)
    $cl = Get-Command "cl.exe" -ErrorAction SilentlyContinue
    if ($cl) { return @("cl.exe", "msvc") }
    
    return $null
}

function Build-WithMinGW {
    param($Compiler, $IsDebug)
    
    # Create obj directory
    if (-not (Test-Path $ObjDir)) {
        New-Item -ItemType Directory -Path $ObjDir | Out-Null
    }
    
    $CxxFlags = "-std=c++17 -Wall -Wextra -I`"$IncDir`""
    if ($IsDebug) {
        $CxxFlags += " -g -O0"
    } else {
        $CxxFlags += " -O3"
    }
    
    $Objects = @()
    foreach ($src in $Sources) {
        $srcPath = Join-Path $SrcDir $src
        $objPath = Join-Path $ObjDir ($src -replace '\.cpp$', '.o')
        $Objects += $objPath
        
        Write-Host "Compiling $src..." -ForegroundColor Yellow
        $cmd = "$Compiler $CxxFlags -c `"$srcPath`" -o `"$objPath`""
        Invoke-Expression $cmd
        if ($LASTEXITCODE -ne 0) {
            Write-Host "Compilation failed!" -ForegroundColor Red
            exit 1
        }
    }
    
    Write-Host "Linking..." -ForegroundColor Yellow
    $objList = $Objects -join '" "'
    $cmd = "$Compiler $CxxFlags -o `"$Target`" `"$objList`""
    Invoke-Expression $cmd
    if ($LASTEXITCODE -ne 0) {
        Write-Host "Linking failed!" -ForegroundColor Red
        exit 1
    }
    
    Write-Host "Build complete: $Target" -ForegroundColor Green
}

function Clean-Build {
    Write-Host "Cleaning..." -ForegroundColor Yellow
    if (Test-Path $ObjDir) {
        Remove-Item -Recurse -Force $ObjDir
    }
    if (Test-Path $Target) {
        Remove-Item -Force $Target
    }
    Write-Host "Clean complete." -ForegroundColor Green
}

# Main
if ($Help) {
    Show-Help
    exit 0
}

if ($Clean) {
    Clean-Build
    exit 0
}

$compiler = Find-Compiler
if (-not $compiler) {
    Write-Host "Error: No C++ compiler found!" -ForegroundColor Red
    Write-Host ""
    Write-Host "Please install one of the following:" -ForegroundColor Yellow
    Write-Host "  1. MSYS2 with MinGW-w64: https://www.msys2.org/"
    Write-Host "     Then run: pacman -S mingw-w64-x86_64-gcc"
    Write-Host ""
    Write-Host "  2. Visual Studio Build Tools:"
    Write-Host "     https://visualstudio.microsoft.com/visual-cpp-build-tools/"
    Write-Host ""
    Write-Host "  3. Standalone MinGW-w64:"
    Write-Host "     https://www.mingw-w64.org/"
    exit 1
}

Write-Host "Using compiler: $($compiler[0])" -ForegroundColor Cyan

if ($compiler[1] -eq "mingw") {
    Build-WithMinGW -Compiler $compiler[0] -IsDebug $Debug
} else {
    Write-Host "MSVC build not yet implemented. Please use MinGW." -ForegroundColor Yellow
    exit 1
}
