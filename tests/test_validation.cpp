#include "validation.h"

#include <cassert>
#include <cmath>

int main() {
    heat::Grid2D a(4, 4, 1.0);
    heat::Grid2D b(4, 4, 1.0);
    b(2, 2) = 2.0;

    const auto m = heat::compute_error_metrics(a, b);
    assert(m.max_abs == 1.0);
    assert(m.l2 > 0.0);

    const auto m_same = heat::compute_error_metrics(a, a);
    assert(std::abs(m_same.max_abs) < 1e-15);
    assert(std::abs(m_same.l2) < 1e-15);

    const double l2 = heat::compute_l2_norm(a);
    assert(std::abs(l2 - 1.0) < 1e-14);

    return 0;
}
