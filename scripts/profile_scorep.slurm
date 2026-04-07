#!/bin/bash
#SBATCH --job-name=heat-profile
#SBATCH --output=slurm-profile-%j.out
#SBATCH --error=slurm-profile-%j.err
#SBATCH --partition=compute
#SBATCH --nodes=1
#SBATCH --ntasks=4
#SBATCH --cpus-per-task=4
#SBATCH --time=00:20:00

set -euo pipefail

PROJECT_ROOT="${SLURM_SUBMIT_DIR}"
BUILD_DIR="${PROJECT_ROOT}/build"

module purge
module load gcc cmake openmpi scorep

cmake -S "${PROJECT_ROOT}" -B "${BUILD_DIR}" -DCMAKE_BUILD_TYPE=Release
cmake --build "${BUILD_DIR}" -j

export SCOREP_ENABLE_PROFILING=true
export SCOREP_ENABLE_TRACING=false
export OMP_NUM_THREADS="${SLURM_CPUS_PER_TASK}"

srun --ntasks="${SLURM_NTASKS}" --cpus-per-task="${SLURM_CPUS_PER_TASK}" \
  scorep "${BUILD_DIR}/heat_hybrid" \
  --nx 2048 --ny 2048 --steps 600 --alpha 1.0 --init gaussian --bc dirichlet \
  --threads "${OMP_NUM_THREADS}" --output results/profile.csv --notes "scorep-profile"
