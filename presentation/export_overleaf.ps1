param(
  [string]$SourceDir = "c:\Users\Poseidon\Desktop\dev\projet ecole\hpc_heat_diffusion\presentation",
  [string]$OutZip = "c:\Users\Poseidon\Desktop\dev\projet ecole\presentation_overleaf_package.zip"
)

$ErrorActionPreference = "Stop"
if (Test-Path $OutZip) { Remove-Item $OutZip -Force }
Compress-Archive -Path (Join-Path $SourceDir '*') -DestinationPath $OutZip -Force
Write-Host "Overleaf package created:" $OutZip
