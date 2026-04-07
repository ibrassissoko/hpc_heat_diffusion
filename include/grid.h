#pragma once

#include <cstddef>
#include <vector>

namespace heat {

class Grid2D {
public:
    Grid2D() = default;
    Grid2D(std::size_t nx, std::size_t ny, double init_value = 0.0);

    void resize(std::size_t nx, std::size_t ny, double init_value = 0.0);
    void fill(double value);
    void swap(Grid2D& other);

    [[nodiscard]] std::size_t nx() const noexcept { return nx_; }
    [[nodiscard]] std::size_t ny() const noexcept { return ny_; }
    [[nodiscard]] std::size_t size() const noexcept { return data_.size(); }
    [[nodiscard]] std::size_t bytes() const noexcept { return data_.size() * sizeof(double); }

    [[nodiscard]] double* raw_data() noexcept { return data_.data(); }
    [[nodiscard]] const double* raw_data() const noexcept { return data_.data(); }

    double& operator()(std::size_t i, std::size_t j) noexcept;
    const double& operator()(std::size_t i, std::size_t j) const noexcept;

private:
    std::size_t nx_ = 0;
    std::size_t ny_ = 0;
    std::vector<double> data_{};
};

}  // namespace heat
