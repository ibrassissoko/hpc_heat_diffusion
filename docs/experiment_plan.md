# Experiment Plan

## Canonical Configurations (Do Not Mix in Main Narrative)
- **Main performance case (reference in oral/report):**
  - `Nx=2048`, `Ny=2048`, `steps=600`, `alpha=1.0`, `init=gaussian`, `bc=dirichlet`
- **Sensitivity case (only for BC/init impact section):**
  - `Nx=1024`, `Ny=1024`, `steps=550`, vary `bc` and `init`
- **Numerical consistency case (seq vs omp field comparison):**
  - `Nx=512`, `Ny=512`, `steps=300`, `init=gaussian`, `bc=neumann`

## Goals
- Validate numerical correctness against sequential baseline.
- Measure strong and weak scaling.
- Quantify MPI/OpenMP/hybrid trade-offs.

## Controlled Variables
- Compiler and flags (`-O3`, `Release`)
- Grid size and timesteps
- Boundary/initial conditions
- Number of ranks and threads
- Node/CPU binding policy (`OMP_PROC_BIND`, `OMP_PLACES`, `srun --cpu-bind`)
- Number of repetitions per point (recommended: 3 to 5)

## Strong Scaling
- Fixed global problem size
- Vary ranks/threads: 1, 2, 4, 8, 16, ...
- Metrics: time, MLUPS, speedup, efficiency
- Report best and median runtime over repeated runs
- Recommended fixed size for consistency with current reports: `2048x2048`, `600` steps

## Weak Scaling
- Fixed work per rank
- Increase global size with rank count
- Metrics: time stability and weak-scaling efficiency
- Keep aspect ratio and timestep count fixed across points
- Recommended base per rank from current scripts: `2048x2048`, `600` steps equivalent workload

## Validation Cases
- Uniform + Dirichlet invariance
- Gaussian diffusion smoothness
- Random deterministic seed reproducibility
- Seq vs OMP consistency (max abs, L2)
- Seq vs MPI/hybrid consistency after gather

## Output Artifacts
- Raw CSV results (`results/*.csv`)
- Generated plots (`results/*.png`)
- Profiling traces/reports
- Validation logs and norms per case
- Run manifest (command line, module list, hostname, date)

## Source-of-Truth Files for Report/Slides
- `docs/rapport_tests_2026-04-06.md`
- `docs/rapport_soutenance_detaille.md`
- `results/perf_campaign.csv`
- `results/sensitivity_campaign.csv`
- `results/consistency_perf.csv`
