param(
    [int]$Nx = 2048,
    [int]$Ny = 2048,
    [int]$Steps = 600,
    [double]$Alpha = 1.0,
    [int]$Threads = 16,
    [string]$Schedule = "static",
    [string]$Init = "gaussian",
    [string]$Bc = "dirichlet",
    [string]$Output = "results/run_omp.csv",
    [string]$Bin = "build_manual/heat_omp.exe",
    [switch]$NoRebuild
)

$ErrorActionPreference = "Stop"

$projectRoot = Split-Path -Parent $PSScriptRoot
Set-Location $projectRoot

# Runtime DLL path for MinGW builds on Windows
if (Test-Path "C:/msys64/ucrt64/bin") {
    $env:PATH = "C:/msys64/ucrt64/bin;" + $env:PATH
} elseif (Test-Path "C:/msys64/mingw64/bin") {
    $env:PATH = "C:/msys64/mingw64/bin;" + $env:PATH
}

$env:OMP_NUM_THREADS = "$Threads"

if (-not $NoRebuild) {
    $compilerCandidates = @(
        "C:/msys64/ucrt64/bin/g++.exe",
        "C:/msys64/mingw64/bin/g++.exe",
        "g++"
    )
    $compiler = $null
    foreach ($c in $compilerCandidates) {
        if (Get-Command $c -ErrorAction SilentlyContinue) {
            $compiler = $c
            break
        }
    }
    if (-not $compiler) {
        throw "Aucun compilateur g++ trouve pour reconstruire heat_omp."
    }

    $buildArgs = @(
        "-std=c++17", "-O3", "-fopenmp",
        "-DHEAT_HAS_OPENMP=1", "-DHEAT_HAS_MPI=0",
        "-Iinclude",
        "src/main_omp.cpp",
        "src/grid.cpp",
        "src/boundary.cpp",
        "src/initialization.cpp",
        "src/solver_common.cpp",
        "src/openmp_solver.cpp",
        "src/timer.cpp",
        "src/validation.cpp",
        "src/io.cpp",
        "src/cli.cpp",
        "-o", $Bin
    )
    & $compiler @buildArgs
    if ($LASTEXITCODE -ne 0) {
        throw "Echec compilation OpenMP (exit code $LASTEXITCODE)."
    }
}

if (-not (Test-Path $Bin)) {
    throw "Binaire introuvable apres build: $Bin"
}

& $Bin `
    --nx $Nx `
    --ny $Ny `
    --steps $Steps `
    --alpha $Alpha `
    --init $Init `
    --bc $Bc `
    --threads $Threads `
    --schedule $Schedule `
    --output $Output

exit $LASTEXITCODE
