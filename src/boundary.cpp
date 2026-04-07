#include "boundary.h"

#include <stdexcept>

namespace heat {

void apply_boundary_conditions(Grid2D& field, const SimulationConfig& cfg) {
    if (field.nx() < 2 || field.ny() < 2) {
        throw std::invalid_argument("Grid too small for boundary application.");
    }

    const std::size_t nx = field.nx();
    const std::size_t ny = field.ny();

    if (cfg.bc == BoundaryType::Dirichlet) {
        for (std::size_t i = 0; i < nx; ++i) {
            field(i, 0) = cfg.boundary.bottom;
            field(i, ny - 1) = cfg.boundary.top;
        }
        for (std::size_t j = 0; j < ny; ++j) {
            field(0, j) = cfg.boundary.left;
            field(nx - 1, j) = cfg.boundary.right;
        }
        return;
    }

    // Homogeneous Neumann (zero normal derivative): copy nearest interior cells.
    for (std::size_t i = 0; i < nx; ++i) {
        field(i, 0) = field(i, 1);
        field(i, ny - 1) = field(i, ny - 2);
    }
    for (std::size_t j = 0; j < ny; ++j) {
        field(0, j) = field(1, j);
        field(nx - 1, j) = field(nx - 2, j);
    }
}

}  // namespace heat
