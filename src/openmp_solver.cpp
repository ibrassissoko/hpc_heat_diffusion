#include "openmp_solver.h"

#include "boundary.h"
#include "solver_common.h"
#include "timer.h"

#include <algorithm>
#include <cstddef>
#include <cmath>
#include <stdexcept>

#if HEAT_HAS_OPENMP
#include <omp.h>
#endif

namespace heat {
namespace {

void configure_openmp_runtime(const SimulationConfig& cfg) {
#if HEAT_HAS_OPENMP
    omp_set_num_threads(cfg.threads);
    omp_sched_t sched = omp_sched_static;
    if (cfg.omp_schedule == OmpSchedule::Dynamic) {
        sched = omp_sched_dynamic;
    } else if (cfg.omp_schedule == OmpSchedule::Guided) {
        sched = omp_sched_guided;
    }
    omp_set_schedule(sched, 0);
#else
    (void)cfg;
#endif
}

}  // namespace

RunStats run_openmp_solver(const SimulationConfig& cfg, Grid2D& current, Grid2D& next) {
    if (current.nx() != cfg.nx || current.ny() != cfg.ny) {
        throw std::invalid_argument("OpenMP solver: current grid shape mismatch with config.");
    }
    if (next.nx() != cfg.nx || next.ny() != cfg.ny) {
        throw std::invalid_argument("OpenMP solver: next grid shape mismatch with config.");
    }

    const std::size_t nx = cfg.nx;
    const std::size_t ny = cfg.ny;
    const double dx = cfg.lx / static_cast<double>(nx - 1);
    const double dy = cfg.ly / static_cast<double>(ny - 1);
    const double inv_dx2 = 1.0 / (dx * dx);
    const double inv_dy2 = 1.0 / (dy * dy);
    const double cx = cfg.alpha * cfg.dt * inv_dx2;
    const double cy = cfg.alpha * cfg.dt * inv_dy2;

    const bool isotropic = std::abs(dx - dy) <= (1e-14 * std::max(dx, dy));
    const double factor = cfg.alpha * cfg.dt * inv_dx2;

    configure_openmp_runtime(cfg);
    apply_boundary_conditions(current, cfg);

    Timer total_timer;
    double compute_time_sec = 0.0;

    for (std::size_t step = 0; step < cfg.steps; ++step) {
        Timer compute_timer;
        const double* old_buf = current.raw_data();
        double* new_buf = next.raw_data();

#if HEAT_HAS_OPENMP
#pragma omp parallel for schedule(runtime)
#endif
        for (std::ptrdiff_t i = 1; i < static_cast<std::ptrdiff_t>(nx) - 1; ++i) {
            const std::size_t ui = static_cast<std::size_t>(i);
            const std::size_t row = ui * ny;
            const std::size_t up = (ui - 1) * ny;
            const std::size_t down = (ui + 1) * ny;

            for (std::size_t j = 1; j < ny - 1; ++j) {
                const std::size_t idx = row + j;
                const double c = old_buf[idx];
                const double n = old_buf[up + j];
                const double s = old_buf[down + j];
                const double w = old_buf[idx - 1];
                const double e = old_buf[idx + 1];

                if (isotropic) {
                    new_buf[idx] = c + factor * (n + s + w + e - 4.0 * c);
                } else {
                    new_buf[idx] = c + cx * (n + s - 2.0 * c) + cy * (w + e - 2.0 * c);
                }
            }
        }
        compute_time_sec += compute_timer.elapsed_sec();

        apply_boundary_conditions(next, cfg);
        current.swap(next);
    }

    RunStats stats;
    stats.total_time_sec = total_timer.elapsed_sec();
    stats.compute_time_sec = compute_time_sec;
    stats.mlups = compute_mlups(nx, ny, cfg.steps, compute_time_sec);
    stats.efficiency = 1.0;
    stats.notes = "schedule:" + to_string(cfg.omp_schedule);
    return stats;
}

}  // namespace heat
