#include "boundary.h"
#include "initialization.h"
#include "openmp_solver.h"
#include "sequential_solver.h"
#include "solver_common.h"
#include "validation.h"

#include <cassert>
#include <cmath>

int main() {
    // 1) Deterministic initialization checks (uniform + random seed)
    {
        heat::SimulationConfig cfg;
        cfg.nx = 16;
        cfg.ny = 16;
        cfg.init = heat::InitType::Uniform;
        cfg.uniform_value = 2.5;

        heat::Grid2D g(cfg.nx, cfg.ny, 0.0);
        heat::initialize_field(g, cfg);
        for (std::size_t i = 0; i < cfg.nx; ++i) {
            for (std::size_t j = 0; j < cfg.ny; ++j) {
                assert(g(i, j) == 2.5);
            }
        }
    }

    {
        heat::SimulationConfig cfg;
        cfg.nx = 8;
        cfg.ny = 8;
        cfg.init = heat::InitType::Random;
        cfg.random_seed = 1234;
        cfg.random_min = -1.0;
        cfg.random_max = 1.0;

        heat::Grid2D a(cfg.nx, cfg.ny, 0.0);
        heat::Grid2D b(cfg.nx, cfg.ny, 0.0);
        heat::initialize_field(a, cfg);
        heat::initialize_field(b, cfg);
        for (std::size_t i = 0; i < cfg.nx; ++i) {
            for (std::size_t j = 0; j < cfg.ny; ++j) {
                assert(a(i, j) == b(i, j));
            }
        }
    }

    // 2) Stability helper check
    {
        heat::SimulationConfig cfg;
        cfg.nx = 17;
        cfg.ny = 17;
        cfg.lx = 1.0;
        cfg.ly = 1.0;
        cfg.alpha = 1.0;
        const double dt_lim = heat::compute_stable_dt_limit(cfg);
        assert(dt_lim > 0.0);
    }

    // 3) Uniform + Dirichlet invariance on sequential solver.
    {
        heat::SimulationConfig cfg;
        cfg.nx = 16;
        cfg.ny = 16;
        cfg.steps = 20;
        cfg.bc = heat::BoundaryType::Dirichlet;
        cfg.boundary.left = 1.0;
        cfg.boundary.right = 1.0;
        cfg.boundary.top = 1.0;
        cfg.boundary.bottom = 1.0;
        cfg.init = heat::InitType::Uniform;
        cfg.uniform_value = 1.0;
        heat::finalize_dt(cfg);

        heat::Grid2D current(cfg.nx, cfg.ny, 0.0);
        heat::Grid2D next(cfg.nx, cfg.ny, 0.0);
        heat::initialize_field(current, cfg);
        heat::apply_boundary_conditions(current, cfg);
        (void)heat::run_sequential_solver(cfg, current, next);

        for (std::size_t i = 0; i < cfg.nx; ++i) {
            for (std::size_t j = 0; j < cfg.ny; ++j) {
                assert(std::abs(current(i, j) - 1.0) < 1e-12);
            }
        }
    }

    // 4) Seq vs OMP consistency on a small Gaussian case.
    {
        heat::SimulationConfig cfg;
        cfg.nx = 32;
        cfg.ny = 32;
        cfg.steps = 25;
        cfg.alpha = 1.0;
        cfg.bc = heat::BoundaryType::Neumann;
        cfg.init = heat::InitType::Gaussian;
        cfg.threads = 4;
        heat::finalize_dt(cfg);

        heat::Grid2D seq_current(cfg.nx, cfg.ny, 0.0);
        heat::Grid2D seq_next(cfg.nx, cfg.ny, 0.0);
        heat::initialize_field(seq_current, cfg);
        heat::apply_boundary_conditions(seq_current, cfg);
        (void)heat::run_sequential_solver(cfg, seq_current, seq_next);

        heat::Grid2D omp_current(cfg.nx, cfg.ny, 0.0);
        heat::Grid2D omp_next(cfg.nx, cfg.ny, 0.0);
        heat::initialize_field(omp_current, cfg);
        heat::apply_boundary_conditions(omp_current, cfg);
        (void)heat::run_openmp_solver(cfg, omp_current, omp_next);

        const auto err = heat::compute_error_metrics(seq_current, omp_current);
        assert(err.max_abs < 1e-11);
    }

    return 0;
}
