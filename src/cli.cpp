#include "cli.h"

#include "solver_common.h"

#include <cstdlib>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace heat {
namespace {

std::string require_value(int argc, char** argv, int& i, const std::string& opt) {
    if (i + 1 >= argc) {
        throw std::invalid_argument("Missing value for option: " + opt);
    }
    ++i;
    return std::string(argv[i]);
}

std::size_t parse_size_t(const std::string& s, const std::string& opt) {
    std::size_t pos = 0;
    const auto v = std::stoull(s, &pos);
    if (pos != s.size()) {
        throw std::invalid_argument("Invalid integer for " + opt + ": " + s);
    }
    return static_cast<std::size_t>(v);
}

int parse_int(const std::string& s, const std::string& opt) {
    std::size_t pos = 0;
    const auto v = std::stoi(s, &pos);
    if (pos != s.size()) {
        throw std::invalid_argument("Invalid integer for " + opt + ": " + s);
    }
    return v;
}

double parse_double(const std::string& s, const std::string& opt) {
    std::size_t pos = 0;
    const auto v = std::stod(s, &pos);
    if (pos != s.size()) {
        throw std::invalid_argument("Invalid float for " + opt + ": " + s);
    }
    return v;
}

BoundaryType parse_bc(const std::string& s) {
    if (s == "dirichlet") return BoundaryType::Dirichlet;
    if (s == "neumann") return BoundaryType::Neumann;
    throw std::invalid_argument("Unknown boundary type: " + s);
}

InitType parse_init(const std::string& s) {
    if (s == "uniform") return InitType::Uniform;
    if (s == "gaussian") return InitType::Gaussian;
    if (s == "random") return InitType::Random;
    if (s == "hotspots") return InitType::MultiHotspot;
    throw std::invalid_argument("Unknown init type: " + s);
}

OmpSchedule parse_schedule(const std::string& s) {
    if (s == "static") return OmpSchedule::Static;
    if (s == "dynamic") return OmpSchedule::Dynamic;
    if (s == "guided") return OmpSchedule::Guided;
    throw std::invalid_argument("Unknown OpenMP schedule: " + s);
}

Hotspot parse_hotspot(const std::string& s) {
    std::stringstream ss(s);
    std::string token;
    std::vector<double> vals;
    while (std::getline(ss, token, ',')) {
        vals.push_back(std::stod(token));
    }
    if (vals.size() != 4) {
        throw std::invalid_argument("Hotspot must be cx,cy,amplitude,sigma");
    }
    return Hotspot{vals[0], vals[1], vals[2], vals[3]};
}

void validate_config(const SimulationConfig& cfg) {
    if (cfg.nx < 3 || cfg.ny < 3) {
        throw std::invalid_argument("nx and ny must be >= 3.");
    }
    if (cfg.steps == 0) {
        throw std::invalid_argument("steps must be > 0.");
    }
    if (cfg.alpha <= 0.0) {
        throw std::invalid_argument("alpha must be > 0.");
    }
    if (cfg.lx <= 0.0 || cfg.ly <= 0.0) {
        throw std::invalid_argument("lx and ly must be > 0.");
    }
    if (cfg.random_min > cfg.random_max) {
        throw std::invalid_argument("random-min must be <= random-max.");
    }
    if (cfg.threads <= 0) {
        throw std::invalid_argument("threads must be > 0.");
    }
}

}  // namespace

SimulationConfig parse_cli(int argc, char** argv, SolverMode mode) {
    SimulationConfig cfg;

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--help" || arg == "-h") {
            cfg.help = true;
            return cfg;
        }
        if (arg == "--nx") cfg.nx = parse_size_t(require_value(argc, argv, i, arg), arg);
        else if (arg == "--ny") cfg.ny = parse_size_t(require_value(argc, argv, i, arg), arg);
        else if (arg == "--steps") cfg.steps = parse_size_t(require_value(argc, argv, i, arg), arg);
        else if (arg == "--alpha") cfg.alpha = parse_double(require_value(argc, argv, i, arg), arg);
        else if (arg == "--lx") cfg.lx = parse_double(require_value(argc, argv, i, arg), arg);
        else if (arg == "--ly") cfg.ly = parse_double(require_value(argc, argv, i, arg), arg);
        else if (arg == "--dt") {
            cfg.dt = parse_double(require_value(argc, argv, i, arg), arg);
            cfg.dt_auto = false;
        } else if (arg == "--check-stability") cfg.check_stability = true;
        else if (arg == "--no-check-stability") cfg.check_stability = false;
        else if (arg == "--bc") cfg.bc = parse_bc(require_value(argc, argv, i, arg));
        else if (arg == "--left") cfg.boundary.left = parse_double(require_value(argc, argv, i, arg), arg);
        else if (arg == "--right") cfg.boundary.right = parse_double(require_value(argc, argv, i, arg), arg);
        else if (arg == "--top") cfg.boundary.top = parse_double(require_value(argc, argv, i, arg), arg);
        else if (arg == "--bottom") cfg.boundary.bottom = parse_double(require_value(argc, argv, i, arg), arg);
        else if (arg == "--init") cfg.init = parse_init(require_value(argc, argv, i, arg));
        else if (arg == "--uniform-value") cfg.uniform_value = parse_double(require_value(argc, argv, i, arg), arg);
        else if (arg == "--gaussian-amplitude") cfg.gaussian_amplitude = parse_double(require_value(argc, argv, i, arg), arg);
        else if (arg == "--gaussian-sigma") cfg.gaussian_sigma = parse_double(require_value(argc, argv, i, arg), arg);
        else if (arg == "--gaussian-cx") cfg.gaussian_cx = parse_double(require_value(argc, argv, i, arg), arg);
        else if (arg == "--gaussian-cy") cfg.gaussian_cy = parse_double(require_value(argc, argv, i, arg), arg);
        else if (arg == "--random-seed") cfg.random_seed = static_cast<std::uint64_t>(parse_size_t(require_value(argc, argv, i, arg), arg));
        else if (arg == "--random-min") cfg.random_min = parse_double(require_value(argc, argv, i, arg), arg);
        else if (arg == "--random-max") cfg.random_max = parse_double(require_value(argc, argv, i, arg), arg);
        else if (arg == "--hotspot") cfg.hotspots.push_back(parse_hotspot(require_value(argc, argv, i, arg)));
        else if (arg == "--threads") cfg.threads = parse_int(require_value(argc, argv, i, arg), arg);
        else if (arg == "--schedule") cfg.omp_schedule = parse_schedule(require_value(argc, argv, i, arg));
        else if (arg == "--tile-size") cfg.tile_size = parse_int(require_value(argc, argv, i, arg), arg);
        else if (arg == "--output") cfg.output_csv = require_value(argc, argv, i, arg);
        else if (arg == "--field-output") cfg.field_output = require_value(argc, argv, i, arg);
        else if (arg == "--notes") cfg.notes = require_value(argc, argv, i, arg);
        else if (arg == "--verbose") cfg.verbose = true;
        else throw std::invalid_argument("Unknown option: " + arg);
    }

    if (mode == SolverMode::Seq) {
        cfg.threads = 1;
    }

    validate_config(cfg);
    finalize_dt(cfg);
    return cfg;
}

void print_usage(const char* exe_name, SolverMode mode) {
    std::cout << "Usage: " << exe_name << " [options]\n"
              << "Core:\n"
              << "  --nx --ny --steps --alpha --lx --ly --dt\n"
              << "  --check-stability | --no-check-stability\n"
              << "Boundary:\n"
              << "  --bc dirichlet|neumann --left --right --top --bottom\n"
              << "Initialization:\n"
              << "  --init uniform|gaussian|random|hotspots\n"
              << "  --uniform-value\n"
              << "  --gaussian-amplitude --gaussian-sigma --gaussian-cx --gaussian-cy\n"
              << "  --random-seed --random-min --random-max\n"
              << "  --hotspot cx,cy,amplitude,sigma  (repeatable)\n"
              << "Output:\n"
              << "  --output <csv> --field-output <csv> --notes <text>\n";
    if (mode != SolverMode::Seq) {
        std::cout << "Parallel:\n"
                  << "  --threads <int> --schedule static|dynamic|guided --tile-size <int>\n";
    }
}

std::string to_string(SolverMode mode) {
    switch (mode) {
        case SolverMode::Seq: return "seq";
        case SolverMode::Omp: return "omp";
        case SolverMode::Mpi: return "mpi";
        case SolverMode::Hybrid: return "hybrid";
    }
    return "unknown";
}

std::string to_string(BoundaryType bc) {
    return bc == BoundaryType::Dirichlet ? "dirichlet" : "neumann";
}

std::string to_string(InitType init) {
    switch (init) {
        case InitType::Uniform: return "uniform";
        case InitType::Gaussian: return "gaussian";
        case InitType::Random: return "random";
        case InitType::MultiHotspot: return "hotspots";
    }
    return "unknown";
}

std::string to_string(OmpSchedule schedule) {
    switch (schedule) {
        case OmpSchedule::Static: return "static";
        case OmpSchedule::Dynamic: return "dynamic";
        case OmpSchedule::Guided: return "guided";
    }
    return "unknown";
}

}  // namespace heat
