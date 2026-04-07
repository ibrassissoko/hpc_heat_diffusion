# Validation Methodology

## Objectives
- Ensure infrastructure correctness before kernel implementation.
- Ensure numerical correctness once kernels are implemented.
- Guarantee reproducibility across seq/omp/mpi/hybrid modes.

## Phase 3/4 Current Validation

### Infrastructure tests (active now)
1. `test_grid`
   - Verifies dimensions, contiguous row-major indexing, fill/swap semantics.
2. `test_boundary`
   - Verifies Dirichlet boundary assignment and Neumann mirroring behavior.
3. `test_validation`
   - Verifies max-abs and L2 error metrics.
4. `test_small_reference`
   - Verifies deterministic initializations and stability helper.
   - Verifies uniform invariance in sequential mode.
   - Verifies seq vs OpenMP consistency on small Gaussian case.

### Acceptance criteria (current phase)
- All tests pass under `ctest`.
- `heat_seq` and `heat_omp` execute without runtime exceptions.

## Numerical Validation Plan (after kernel implementation)

### Case V1: Uniform + Dirichlet invariance
- Setup:
  - `init=uniform`, same value as all Dirichlet boundaries.
- Expected:
  - Field remains constant for all timesteps.
- Metrics:
  - `max_abs_error <= 1e-12`, `L2 <= 1e-12`.

### Case V2: Seq vs OMP consistency
- Setup:
  - moderate grid (e.g., 256x256), gaussian init, fixed dt.
- Expected:
  - OMP result numerically equivalent to sequential within tolerance.
- Metrics:
  - `max_abs_error <= 1e-11`, `L2 <= 1e-12`.

### Case V3: Seq vs MPI consistency
- Setup:
  - same global domain, multiple ranks, identical init/bc.
- Expected:
  - Gathered MPI field matches sequential baseline.
- Metrics:
  - `max_abs_error <= 1e-10`, `L2 <= 1e-11`.

### Case V4: Seq vs Hybrid consistency
- Setup:
  - fixed ranks x threads combinations.
- Expected:
  - Hybrid matches sequential baseline with same tolerance band as MPI.

### Case V5: Stability violation guard
- Setup:
  - provide `dt > dt_limit` with `--check-stability`.
- Expected:
  - solver exits with explicit error before stepping.

## Reproducibility controls
- Fix random seed for random initialization.
- Store full CLI in notes field for each run.
- Use release build for performance comparisons, debug+sanitizers for diagnostics.

## Tooling
- Unit/integration tests: `ctest`.
- CSV-based regression checks (future extension):
  - scripts to compare field snapshots and norms automatically.
