# Presentation Outline

## Consistency Rules (for oral coherence)
- Headline performance slides use only:
  - `2048x2048`, `600` steps, `gaussian + dirichlet`
- Sensitivity slide uses only:
  - `1024x1024`, `550` steps
- Validation slide references:
  - seq vs omp field comparison on `512x512`, `300` steps

## Slide 1 - Title
- Project title
- Team members
- Cluster/platform

## Slide 2 - Problem and Objective
- 2D heat diffusion equation
- Why parallel stencil matters in HPC

## Slide 3 - Numerical Model
- Explicit Euler + 5-point stencil
- Stability condition

## Slide 4 - Software Architecture
- Repository structure
- Core modules

## Slide 5 - Sequential Baseline
- Correctness baseline
- Initial performance point

## Slide 6 - OpenMP Strategy
- Loop-level parallelism
- Scheduling choices

## Slide 7 - MPI Strategy
- Domain decomposition
- Halo exchange plan

## Slide 8 - Hybrid Strategy
- Process-thread mapping
- Oversubscription avoidance

## Slide 9 - Validation
- Metrics and test cases
- Seq vs parallel consistency

## Slide 10 - Strong Scaling
- Speedup and efficiency curves
- Key interpretation
- Main reference case: `2048x2048`, `600` steps, `gaussian + dirichlet`

## Slide 11 - Weak Scaling
- Efficiency trend
- Communication impact

## Slide 12 - Profiling Insights
- Top hotspots
- Optimization outcomes

## Slide 13 - Conclusion
- Achievements
- Next improvements
