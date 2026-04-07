#include "grid.h"

#include <algorithm>
#include <stdexcept>

namespace heat {

Grid2D::Grid2D(std::size_t nx, std::size_t ny, double init_value) {
    resize(nx, ny, init_value);
}

void Grid2D::resize(std::size_t nx, std::size_t ny, double init_value) {
    if (nx == 0 || ny == 0) {
        throw std::invalid_argument("Grid dimensions must be positive.");
    }
    nx_ = nx;
    ny_ = ny;
    data_.assign(nx_ * ny_, init_value);
}

void Grid2D::fill(double value) {
    std::fill(data_.begin(), data_.end(), value);
}

void Grid2D::swap(Grid2D& other) {
    if (nx_ != other.nx_ || ny_ != other.ny_) {
        throw std::invalid_argument("Cannot swap grids with different dimensions.");
    }
    data_.swap(other.data_);
}

double& Grid2D::operator()(std::size_t i, std::size_t j) noexcept {
    return data_[i * ny_ + j];
}

const double& Grid2D::operator()(std::size_t i, std::size_t j) const noexcept {
    return data_[i * ny_ + j];
}

}  // namespace heat
