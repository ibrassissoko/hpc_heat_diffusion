#include "validation.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace heat {

ErrorMetrics compute_error_metrics(const Grid2D& reference, const Grid2D& candidate) {
    if (reference.nx() != candidate.nx() || reference.ny() != candidate.ny()) {
        throw std::invalid_argument("Error metric grids must have same shape.");
    }

    ErrorMetrics m{};
    double sum_sq = 0.0;
    const std::size_t n = reference.size();
    const double* ref = reference.raw_data();
    const double* cand = candidate.raw_data();

    for (std::size_t idx = 0; idx < n; ++idx) {
        const double diff = std::abs(ref[idx] - cand[idx]);
        m.max_abs = std::max(m.max_abs, diff);
        sum_sq += diff * diff;
    }

    m.l2 = std::sqrt(sum_sq / static_cast<double>(n));
    return m;
}

double compute_l2_norm(const Grid2D& field) {
    if (field.size() == 0) {
        return 0.0;
    }
    double sum_sq = 0.0;
    for (std::size_t idx = 0; idx < field.size(); ++idx) {
        const double v = field.raw_data()[idx];
        sum_sq += v * v;
    }
    return std::sqrt(sum_sq / static_cast<double>(field.size()));
}

}  // namespace heat
