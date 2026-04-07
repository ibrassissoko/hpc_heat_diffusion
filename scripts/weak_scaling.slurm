#!/bin/bash
#SBATCH --job-name=heat-weak
#SBATCH --output=slurm-weak-%j.out
#SBATCH --error=slurm-weak-%j.err
#SBATCH --partition=compute
#SBATCH --nodes=2
#SBATCH --ntasks=16
#SBATCH --cpus-per-task=1
#SBATCH --time=00:30:00

set -euo pipefail

PROJECT_ROOT="${SLURM_SUBMIT_DIR}"
BUILD_DIR="${PROJECT_ROOT}/build"
CSV="${PROJECT_ROOT}/results/weak_scaling.csv"

module purge
module load gcc cmake openmpi

cmake -S "${PROJECT_ROOT}" -B "${BUILD_DIR}" -DCMAKE_BUILD_TYPE=Release
cmake --build "${BUILD_DIR}" -j

echo "mode,Nx,Ny,nsteps,ranks,threads,time_sec,mlups,efficiency,notes" > "${CSV}"
for p in 1 2 4 8 16; do
  n=$((2048 * p))
  srun --ntasks="${p}" --cpus-per-task=1 "${BUILD_DIR}/heat_mpi" \
    --nx "${n}" --ny 2048 --steps 600 --alpha 1.0 --bc dirichlet --init gaussian \
    --output "${CSV}" --notes "weak-scaling"
done
