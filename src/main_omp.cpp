#include "boundary.h"
#include "cli.h"
#include "initialization.h"
#include "io.h"
#include "openmp_solver.h"

#include <iostream>

int main(int argc, char** argv) {
    using namespace heat;
    try {
        auto cfg = parse_cli(argc, argv, SolverMode::Omp);
        if (cfg.help) {
            print_usage(argv[0], SolverMode::Omp);
            return 0;
        }

        Grid2D current(cfg.nx, cfg.ny, 0.0);
        Grid2D next(cfg.nx, cfg.ny, 0.0);
        initialize_field(current, cfg);
        apply_boundary_conditions(current, cfg);

        const RunStats stats = run_openmp_solver(cfg, current, next);
        print_run_stats_console(std::cout, SolverMode::Omp, cfg, 1, cfg.threads, stats);
        append_run_stats_csv(cfg.output_csv, SolverMode::Omp, cfg, 1, cfg.threads, stats);
        write_field_csv(cfg.field_output, current, cfg.lx, cfg.ly);
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "[heat_omp] " << ex.what() << "\n";
        return 1;
    }
}
