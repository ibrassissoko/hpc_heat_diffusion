#pragma once

#include "config.h"

namespace heat {

SimulationConfig parse_cli(int argc, char** argv, SolverMode mode);
void print_usage(const char* exe_name, SolverMode mode);

}  // namespace heat
