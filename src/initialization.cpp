#include "initialization.h"

#include <cmath>
#include <random>
#include <stdexcept>

namespace heat {
namespace {

void add_gaussian(
    Grid2D& field,
    double lx,
    double ly,
    double cx,
    double cy,
    double amplitude,
    double sigma
) {
    if (sigma <= 0.0) {
        throw std::invalid_argument("Gaussian sigma must be > 0.");
    }

    const std::size_t nx = field.nx();
    const std::size_t ny = field.ny();
    const double dx = lx / static_cast<double>(nx - 1);
    const double dy = ly / static_cast<double>(ny - 1);
    const double inv_2_sigma2 = 1.0 / (2.0 * sigma * sigma);

    for (std::size_t i = 0; i < nx; ++i) {
        const double x = static_cast<double>(i) * dx;
        for (std::size_t j = 0; j < ny; ++j) {
            const double y = static_cast<double>(j) * dy;
            const double rx = x - cx;
            const double ry = y - cy;
            field(i, j) += amplitude * std::exp(-(rx * rx + ry * ry) * inv_2_sigma2);
        }
    }
}

}  // namespace

void initialize_field(Grid2D& field, const SimulationConfig& cfg) {
    field.fill(0.0);

    if (cfg.init == InitType::Uniform) {
        field.fill(cfg.uniform_value);
        return;
    }

    if (cfg.init == InitType::Gaussian) {
        field.fill(cfg.uniform_value);
        add_gaussian(
            field,
            cfg.lx,
            cfg.ly,
            cfg.gaussian_cx * cfg.lx,
            cfg.gaussian_cy * cfg.ly,
            cfg.gaussian_amplitude,
            cfg.gaussian_sigma
        );
        return;
    }

    if (cfg.init == InitType::Random) {
        std::mt19937_64 rng(cfg.random_seed);
        std::uniform_real_distribution<double> dist(cfg.random_min, cfg.random_max);
        for (std::size_t i = 0; i < field.nx(); ++i) {
            for (std::size_t j = 0; j < field.ny(); ++j) {
                field(i, j) = dist(rng);
            }
        }
        return;
    }

    field.fill(cfg.uniform_value);
    for (const auto& hs : cfg.hotspots) {
        add_gaussian(
            field,
            cfg.lx,
            cfg.ly,
            hs.cx * cfg.lx,
            hs.cy * cfg.ly,
            hs.amplitude,
            hs.sigma
        );
    }
}

}  // namespace heat
