#include "boundary.h"
#include "cli.h"
#include "hybrid_solver.h"
#include "initialization.h"
#include "io.h"

#include <iostream>

#if HEAT_HAS_MPI
#include <mpi.h>
#endif

int main(int argc, char** argv) {
    using namespace heat;
    int rank = 0;
    int size = 1;

#if HEAT_HAS_MPI
    int provided = MPI_THREAD_SINGLE;
    MPI_Init_thread(&argc, &argv, MPI_THREAD_FUNNELED, &provided);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
#endif

    try {
        auto cfg = parse_cli(argc, argv, SolverMode::Hybrid);
        if (cfg.help) {
            if (rank == 0) {
                print_usage(argv[0], SolverMode::Hybrid);
            }
#if HEAT_HAS_MPI
            MPI_Finalize();
#endif
            return 0;
        }

        Grid2D current(cfg.nx, cfg.ny, 0.0);
        Grid2D next(cfg.nx, cfg.ny, 0.0);
        initialize_field(current, cfg);
        apply_boundary_conditions(current, cfg);

        const RunStats stats = run_hybrid_solver(cfg, current, next);
        if (rank == 0) {
            print_run_stats_console(std::cout, SolverMode::Hybrid, cfg, size, cfg.threads, stats);
            append_run_stats_csv(cfg.output_csv, SolverMode::Hybrid, cfg, size, cfg.threads, stats);
            write_field_csv(cfg.field_output, current, cfg.lx, cfg.ly);
        }
#if HEAT_HAS_MPI
        MPI_Finalize();
#endif
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "[heat_hybrid][rank " << rank << "] " << ex.what() << "\n";
#if HEAT_HAS_MPI
        MPI_Abort(MPI_COMM_WORLD, 1);
#endif
        return 1;
    }
}
