#pragma once

#include "config.h"
#include "grid.h"
#include "solver_common.h"

namespace heat {

RunStats run_sequential_solver(const SimulationConfig& cfg, Grid2D& current, Grid2D& next);

}  // namespace heat
