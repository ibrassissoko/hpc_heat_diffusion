#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace heat {

enum class SolverMode {
    Seq,
    Omp,
    Mpi,
    Hybrid
};

enum class BoundaryType {
    Dirichlet,
    Neumann
};

enum class InitType {
    Uniform,
    Gaussian,
    Random,
    MultiHotspot
};

enum class OmpSchedule {
    Static,
    Dynamic,
    Guided
};

struct BoundaryValues {
    double left = 0.0;
    double right = 0.0;
    double top = 0.0;
    double bottom = 0.0;
};

struct Hotspot {
    double cx = 0.5;
    double cy = 0.5;
    double amplitude = 1.0;
    double sigma = 0.05;
};

struct SimulationConfig {
    std::size_t nx = 256;
    std::size_t ny = 256;
    std::size_t steps = 1000;

    double alpha = 1.0;
    double lx = 1.0;
    double ly = 1.0;
    double dt = -1.0;
    bool dt_auto = true;
    bool check_stability = true;

    BoundaryType bc = BoundaryType::Dirichlet;
    BoundaryValues boundary{};

    InitType init = InitType::Uniform;
    double uniform_value = 0.0;

    double gaussian_amplitude = 1.0;
    double gaussian_sigma = 0.08;
    double gaussian_cx = 0.5;
    double gaussian_cy = 0.5;

    std::uint64_t random_seed = 12345U;
    double random_min = 0.0;
    double random_max = 1.0;

    std::vector<Hotspot> hotspots{};

    int threads = 1;
    OmpSchedule omp_schedule = OmpSchedule::Static;
    int tile_size = 0;

    std::string output_csv = "results/performance.csv";
    std::string field_output = "";
    std::string notes = "";

    bool verbose = false;
    bool help = false;
};

std::string to_string(SolverMode mode);
std::string to_string(BoundaryType bc);
std::string to_string(InitType init);
std::string to_string(OmpSchedule schedule);

}  // namespace heat
