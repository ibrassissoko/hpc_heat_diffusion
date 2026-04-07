#pragma once

#include "grid.h"

namespace heat {

struct ErrorMetrics {
    double max_abs = 0.0;
    double l2 = 0.0;
};

ErrorMetrics compute_error_metrics(const Grid2D& reference, const Grid2D& candidate);
double compute_l2_norm(const Grid2D& field);

}  // namespace heat
