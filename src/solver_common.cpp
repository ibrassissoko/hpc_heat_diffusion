#include "solver_common.h"

#include <algorithm>
#include <stdexcept>

namespace heat {

double compute_stable_dt_limit(const SimulationConfig& cfg) {
    if (cfg.nx < 2 || cfg.ny < 2) {
        throw std::invalid_argument("nx and ny must be >= 2.");
    }
    if (cfg.alpha <= 0.0) {
        throw std::invalid_argument("alpha must be > 0.");
    }

    const double dx = cfg.lx / static_cast<double>(cfg.nx - 1);
    const double dy = cfg.ly / static_cast<double>(cfg.ny - 1);
    const double inv_dx2 = 1.0 / (dx * dx);
    const double inv_dy2 = 1.0 / (dy * dy);
    return 1.0 / (2.0 * cfg.alpha * (inv_dx2 + inv_dy2));
}

void finalize_dt(SimulationConfig& cfg) {
    const double dt_limit = compute_stable_dt_limit(cfg);
    if (cfg.dt <= 0.0) {
        cfg.dt = 0.90 * dt_limit;
        cfg.dt_auto = true;
        return;
    }
    cfg.dt_auto = false;
    if (cfg.check_stability && cfg.dt > dt_limit) {
        throw std::invalid_argument("Provided dt violates explicit Euler stability limit.");
    }
}

double compute_mlups(std::size_t nx, std::size_t ny, std::size_t steps, double compute_time_sec) {
    if (compute_time_sec <= 0.0 || nx < 2 || ny < 2) {
        return 0.0;
    }
    const double updates = static_cast<double>((nx - 2) * (ny - 2) * steps);
    return updates / compute_time_sec / 1.0e6;
}

}  // namespace heat
