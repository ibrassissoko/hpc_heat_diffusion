# Parallel Stencil-Based Heat Diffusion Solver

Production-grade academic HPC framework for 2D heat diffusion with sequential, OpenMP, MPI, and hybrid execution modes.

## Governing Equation

\[
\frac{\partial T}{\partial t} = \alpha \left(\frac{\partial^2 T}{\partial x^2} + \frac{\partial^2 T}{\partial y^2}\right)
\]

Explicit Euler + 5-point stencil update (uniform grid):

\[
T_{i,j}^{n+1} = T_{i,j}^{n} + \alpha \Delta t
\left(
\frac{T_{i+1,j}^{n} - 2T_{i,j}^{n} + T_{i-1,j}^{n}}{\Delta x^2}
+
\frac{T_{i,j+1}^{n} - 2T_{i,j}^{n} + T_{i,j-1}^{n}}{\Delta y^2}
\right)
\]

Stability check:

\[
\Delta t \le \frac{1}{2\alpha\left(\frac{1}{\Delta x^2} + \frac{1}{\Delta y^2}\right)}
\]

## Status by Phase

- **Phase 1**:
  - Architecture and repository tree completed.
- **Phase 2**:
  - Infrastructure implemented:
    - Grid abstraction
    - CLI parsing
    - Boundary handling
    - Initialization modes
    - Timing and CSV I/O
    - Validation utilities
    - Scripts, analysis tools, documentation
- **Phase 3**:
  - Sequential, OpenMP, MPI, and Hybrid kernels implemented (5-point stencil + double buffering).
- **Phase 4**:
  - Test suite and validation methodology consolidated (`tests/` + `docs/validation_plan.md`).
- **Phase 5**:
  - Experiment plan, SLURM workflows, profiling flow, and report/presentation outlines consolidated.

## Repository Layout

See root tree in project specification; key modules:

- `include/grid.h`, `src/grid.cpp`: contiguous 2D grid abstraction.
- `include/cli.h`, `src/cli.cpp`: robust CLI parser.
- `include/boundary.h`, `src/boundary.cpp`: centralized BC application.
- `include/initialization.h`, `src/initialization.cpp`: uniform/gaussian/random/hotspot initial states.
- `include/io.h`, `src/io.cpp`: robust CSV writing.
- `analysis/`: post-processing and plotting.
- `scripts/`: local and SLURM workflows.
- `docs/validation_plan.md`: staged validation methodology and acceptance criteria.

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

With sanitizers in Debug:

```bash
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug -DHEAT_ENABLE_SANITIZERS=ON
cmake --build build-debug -j
```

## Run Examples

Sequential:

```bash
./build/heat_seq --nx 2048 --ny 2048 --steps 600 --alpha 1.0 --init gaussian --bc dirichlet --output results/performance.csv
```

OpenMP:

```bash
OMP_NUM_THREADS=8 ./build/heat_omp --nx 2048 --ny 2048 --steps 600 --alpha 1.0 --init gaussian --bc dirichlet --threads 8 --schedule static --output results/performance.csv
```

MPI:

```bash
mpirun -np 4 ./build/heat_mpi --nx 2048 --ny 2048 --steps 600 --alpha 1.0 --init gaussian --bc dirichlet --output results/performance.csv
```

Hybrid:

```bash
OMP_NUM_THREADS=8 mpirun -np 2 ./build/heat_hybrid --nx 2048 --ny 2048 --steps 600 --alpha 1.0 --init gaussian --bc dirichlet --threads 8 --schedule static --output results/performance.csv
```

## CSV Output Format

`mode,Nx,Ny,nsteps,ranks,threads,time_sec,mlups,efficiency,notes`

## Analysis Tools

- `analysis/performance_analysis.py`: aggregate repeated runs.
- `analysis/plot_strong_scaling.py`: speedup + efficiency plot.
- `analysis/plot_weak_scaling.py`: weak-scaling efficiency plot.
- `analysis/roofline_estimator.py`: stencil roofline ceiling estimate.

## Notes

- `seq` and `omp` were executed locally in this workspace.
- `mpi` and `hybrid` are implemented in source and ready for cluster/MPI-toolchain execution.
