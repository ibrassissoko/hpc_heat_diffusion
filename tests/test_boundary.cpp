#include "boundary.h"

#include <cassert>
#include <cmath>

namespace {
bool nearly_equal(double a, double b, double eps = 1e-14) {
    return std::abs(a - b) <= eps;
}
}

int main() {
    {
        heat::SimulationConfig cfg;
        cfg.nx = 6;
        cfg.ny = 6;
        cfg.bc = heat::BoundaryType::Dirichlet;
        cfg.boundary.left = 1.0;
        cfg.boundary.right = 2.0;
        cfg.boundary.top = 3.0;
        cfg.boundary.bottom = 4.0;

        heat::Grid2D g(cfg.nx, cfg.ny, 0.0);
        heat::apply_boundary_conditions(g, cfg);

        assert(nearly_equal(g(0, 1), 1.0));
        assert(nearly_equal(g(cfg.nx - 1, 1), 2.0));
        assert(nearly_equal(g(1, cfg.ny - 1), 3.0));
        assert(nearly_equal(g(1, 0), 4.0));
    }

    {
        // Neumann: boundary should mirror adjacent interior values.
        heat::SimulationConfig cfg;
        cfg.nx = 5;
        cfg.ny = 5;
        cfg.bc = heat::BoundaryType::Neumann;

        heat::Grid2D g(cfg.nx, cfg.ny, 0.0);
        for (std::size_t i = 0; i < cfg.nx; ++i) {
            for (std::size_t j = 0; j < cfg.ny; ++j) {
                g(i, j) = static_cast<double>(10 * i + j);
            }
        }

        heat::apply_boundary_conditions(g, cfg);

        // top/bottom mirror
        for (std::size_t i = 0; i < cfg.nx; ++i) {
            assert(nearly_equal(g(i, 0), g(i, 1)));
            assert(nearly_equal(g(i, cfg.ny - 1), g(i, cfg.ny - 2)));
        }
        // left/right mirror
        for (std::size_t j = 0; j < cfg.ny; ++j) {
            assert(nearly_equal(g(0, j), g(1, j)));
            assert(nearly_equal(g(cfg.nx - 1, j), g(cfg.nx - 2, j)));
        }
    }

    return 0;
}
