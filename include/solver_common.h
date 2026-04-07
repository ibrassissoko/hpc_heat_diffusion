#pragma once

#include "config.h"

#include <cstddef>
#include <string>

namespace heat {

struct RunStats {
    double total_time_sec = 0.0;
    double compute_time_sec = 0.0;
    double mlups = 0.0;
    double efficiency = 0.0;
    std::string notes{};
};

double compute_stable_dt_limit(const SimulationConfig& cfg);
void finalize_dt(SimulationConfig& cfg);
double compute_mlups(std::size_t nx, std::size_t ny, std::size_t steps, double compute_time_sec);

}  // namespace heat
