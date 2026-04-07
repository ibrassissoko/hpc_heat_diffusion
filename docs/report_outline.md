# Report Outline

## 0. Executive Consistency Rules
- Use one **main reference case** for all headline performance claims:
  - `Nx=2048`, `Ny=2048`, `steps=600`, `alpha=1.0`, `init=gaussian`, `bc=dirichlet`
- Keep **sensitivity** (`1024x1024`, `550` steps) in a dedicated subsection only.
- Keep **numerical consistency field comparison** (`512x512`, `300` steps) in validation section only.
- Cite values from:
  - `results/perf_campaign.csv`
  - `results/sensitivity_campaign.csv`
  - `results/consistency_perf.csv`

## 1. Introduction
- Problem statement and HPC motivation
- Heat equation and stencil formulation

## 2. Numerical Method
- Explicit Euler update equation
- Stability criterion and parameter choices
- Boundary and initial conditions

## 3. Software Architecture
- Module decomposition
- Data structures and memory layout
- Build and reproducibility workflow

## 4. Parallelization Strategy
- OpenMP design
- MPI decomposition and halo exchange
- Hybrid MPI+OpenMP mapping

## 5. Validation
- Reference methodology
- Error metrics (max abs, L2)
- Deterministic test cases
- Explicit seq vs omp field comparison case (`512x512`, `300` steps)

## 6. Performance Evaluation
- Experimental setup (hardware, compiler, flags)
- Strong scaling results
- Weak scaling results
- Efficiency and bottleneck discussion
- Reproducibility details (scripts, CSV schema, plotting pipeline)
- Main table must be built from the canonical reference case (`2048x2048`, `600` steps)

## 7. Profiling and Optimization
- Profiling tools and observations
- Optimization actions and impact

## 8. Conclusion and Future Work
- Summary of findings
- Future directions (2D decomposition, vectorization, async overlap)
