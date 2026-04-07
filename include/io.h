#pragma once

#include "config.h"
#include "grid.h"
#include "solver_common.h"

#include <iosfwd>
#include <string>

namespace heat {

void append_run_stats_csv(
    const std::string& path,
    SolverMode mode,
    const SimulationConfig& cfg,
    int ranks,
    int threads,
    const RunStats& stats
);

void print_run_stats_console(
    std::ostream& os,
    SolverMode mode,
    const SimulationConfig& cfg,
    int ranks,
    int threads,
    const RunStats& stats
);

void write_field_csv(const std::string& path, const Grid2D& field, double lx, double ly);

}  // namespace heat
