#!/usr/bin/env bash
set -euo pipefail

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${BUILD_DIR:-${PROJECT_ROOT}/build}"
NP="${NP:-4}"
MPI_LAUNCH="${MPI_LAUNCH:-mpirun}"

cmake -S "${PROJECT_ROOT}" -B "${BUILD_DIR}" -DCMAKE_BUILD_TYPE=Release
cmake --build "${BUILD_DIR}" -j

if [[ "$#" -eq 0 ]]; then
  set -- --nx 2048 --ny 2048 --steps 600 --alpha 1.0 --init gaussian --bc dirichlet --output results/performance.csv
fi

"${MPI_LAUNCH}" -np "${NP}" "${BUILD_DIR}/heat_mpi" "$@"
