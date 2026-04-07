#!/usr/bin/env bash
set -euo pipefail

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${BUILD_DIR:-${PROJECT_ROOT}/build}"
NP="${NP:-2}"

cmake -S "${PROJECT_ROOT}" -B "${BUILD_DIR}" -DCMAKE_BUILD_TYPE=Debug -DHEAT_ENABLE_SANITIZERS=ON
cmake --build "${BUILD_DIR}" -j

mpirun -np "${NP}" "${BUILD_DIR}/heat_mpi" \
  --nx 64 --ny 64 --steps 10 --alpha 1.0 --bc dirichlet --init uniform --uniform-value 1.0 \
  --output results/debug_mpi.csv --verbose "$@"
