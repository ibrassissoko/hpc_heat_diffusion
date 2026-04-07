param(
    [int]$Nx = 2048,
    [int]$Ny = 2048,
    [int]$Steps = 600,
    [double]$Alpha = 1.0,
    [int]$Ranks = 2,
    [int]$Threads = 4,
    [string]$Schedule = "static",
    [string]$Init = "gaussian",
    [string]$Bc = "dirichlet",
    [string]$Output = "results/run_hybrid.csv",
    [string]$Bin = "build_manual/heat_hybrid.exe",
    [string]$MpiRun = "mpirun",
    [switch]$NoRebuild
)

$ErrorActionPreference = "Stop"

$projectRoot = Split-Path -Parent $PSScriptRoot
Set-Location $projectRoot

if (Test-Path "C:/msys64/ucrt64/bin") {
    $env:PATH = "C:/msys64/ucrt64/bin;" + $env:PATH
} elseif (Test-Path "C:/msys64/mingw64/bin") {
    $env:PATH = "C:/msys64/mingw64/bin;" + $env:PATH
}

$env:OMP_NUM_THREADS = "$Threads"

if (-not $NoRebuild) {
    $mpicxxCandidates = @("mpic++", "mpicxx", "C:/msys64/ucrt64/bin/mpic++.exe")
    $mpicxx = $null
    foreach ($c in $mpicxxCandidates) {
        if (Get-Command $c -ErrorAction SilentlyContinue) {
            $mpicxx = $c
            break
        }
    }
    if (-not $mpicxx) {
        throw "Aucun compilateur MPI (mpic++) trouve."
    }

    $buildArgs = @(
        "-std=c++17", "-O3", "-fopenmp",
        "-DHEAT_HAS_OPENMP=1", "-DHEAT_HAS_MPI=1",
        "-Iinclude",
        "src/main_hybrid.cpp",
        "src/grid.cpp",
        "src/boundary.cpp",
        "src/initialization.cpp",
        "src/solver_common.cpp",
        "src/hybrid_solver.cpp",
        "src/timer.cpp",
        "src/validation.cpp",
        "src/io.cpp",
        "src/cli.cpp",
        "-o", $Bin
    )
    & $mpicxx @buildArgs
    if ($LASTEXITCODE -ne 0) {
        throw "Echec compilation hybride (exit code $LASTEXITCODE)."
    }
}

if (-not (Test-Path $Bin)) {
    throw "Binaire hybride introuvable: $Bin"
}

if ($Ranks -le 1) {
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
}

if (-not (Get-Command $MpiRun -ErrorAction SilentlyContinue)) {
    throw "Commande MPI introuvable: $MpiRun (utilise -Ranks 1 pour un run direct)."
}

& $MpiRun -np $Ranks $Bin `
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
