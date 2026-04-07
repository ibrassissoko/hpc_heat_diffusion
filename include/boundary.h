#pragma once

#include "config.h"
#include "grid.h"

namespace heat {

void apply_boundary_conditions(Grid2D& field, const SimulationConfig& cfg);

}  // namespace heat
