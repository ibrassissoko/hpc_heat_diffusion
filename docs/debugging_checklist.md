# Debugging Checklist

## Build and Runtime
- [ ] Debug build with sanitizers enabled
- [ ] Compiler warnings reviewed (`-Wall -Wextra -Wpedantic`)
- [ ] MPI runtime and launcher validated

## Numerical Correctness
- [ ] `dt` satisfies stability limit
- [ ] Boundary conditions applied every iteration
- [ ] Double buffering swap is correct
- [ ] No off-by-one on interior loops

## OpenMP
- [ ] No data races on update buffers
- [ ] Expected thread count is used
- [ ] Schedule policy documented in runs

## MPI
- [ ] Halo sizes and tags consistent
- [ ] Non-blocking requests completed (`MPI_Waitall`)
- [ ] First/last rank physical boundaries handled
- [ ] Gather/scatter sizes and offsets verified

## Hybrid
- [ ] No oversubscription (ranks x threads <= cores)
- [ ] Affinity/binding policy controlled
- [ ] MPI calls outside OpenMP regions where required

## Performance
- [ ] Timing excludes setup when comparing kernels
- [ ] Multiple runs for noise reduction
- [ ] CSV entries include notes/config metadata
