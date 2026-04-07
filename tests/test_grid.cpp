#include "grid.h"

#include <cassert>
#include <cmath>

namespace {
bool nearly_equal(double a, double b, double eps = 1e-14) {
    return std::abs(a - b) <= eps;
}
}

int main() {
    heat::Grid2D g(8, 4, 2.0);
    assert(g.nx() == 8);
    assert(g.ny() == 4);
    assert(g.size() == 32);
    assert(g.bytes() == 32 * sizeof(double));

    // Verify contiguous row-major indexing
    g(0, 0) = 1.0;
    g(0, 1) = 2.0;
    g(1, 0) = 3.0;
    const double* ptr = g.raw_data();
    assert(nearly_equal(ptr[0], 1.0));
    assert(nearly_equal(ptr[1], 2.0));
    assert(nearly_equal(ptr[4], 3.0));  // 1*ny + 0, ny=4

    // Fill and swap semantics
    g.fill(7.0);
    for (std::size_t i = 0; i < g.nx(); ++i) {
        for (std::size_t j = 0; j < g.ny(); ++j) {
            assert(nearly_equal(g(i, j), 7.0));
        }
    }

    heat::Grid2D other(8, 4, -2.0);
    g.swap(other);
    assert(nearly_equal(g(0, 0), -2.0));
    assert(nearly_equal(other(0, 0), 7.0));

    return 0;
}
