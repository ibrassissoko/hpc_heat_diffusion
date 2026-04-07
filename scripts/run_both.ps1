param(
    [int]$Nx = 2048,
    [int]$Ny = 2048,
    [int]$Steps = 600,
    [double]$Alpha = 1.0,
    [int]$Threads = 4
)

$ErrorActionPreference = "Stop"

$scriptDir = $PSScriptRoot

Write-Host "[1/2] Lancement sequentiel..."
& "$scriptDir/run_sequential.ps1" -Nx $Nx -Ny $Ny -Steps $Steps -Alpha $Alpha -Output "results/run_seq.csv"
$seqCode = $LASTEXITCODE
Write-Host "Exit seq = $seqCode"

Write-Host "[2/2] Lancement OpenMP..."
& "$scriptDir/run_openmp.ps1" -Nx $Nx -Ny $Ny -Steps $Steps -Alpha $Alpha -Threads $Threads -Output "results/run_omp.csv"
$ompCode = $LASTEXITCODE
Write-Host "Exit omp = $ompCode"

if ($seqCode -ne 0 -or $ompCode -ne 0) {
    exit 1
}

exit 0
