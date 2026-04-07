#include "io.h"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace heat {
namespace {

void ensure_parent_exists(const std::string& path) {
    const std::filesystem::path p(path);
    if (p.has_parent_path()) {
        std::filesystem::create_directories(p.parent_path());
    }
}

bool file_is_empty_or_missing(const std::string& path) {
    if (!std::filesystem::exists(path)) {
        return true;
    }
    return std::filesystem::file_size(path) == 0;
}

}  // namespace

void print_run_stats_console(
    std::ostream& os,
    SolverMode mode,
    const SimulationConfig& cfg,
    int ranks,
    int threads,
    const RunStats& stats
) {
    const std::string line(72, '=');
    os << line << "\n";
    os << "Heat Diffusion Run Summary\n";
    os << line << "\n";

    os << std::left;
    os << std::setw(20) << "Mode" << ": " << to_string(mode) << "\n";
    os << std::setw(20) << "Grid (Nx x Ny)" << ": " << cfg.nx << " x " << cfg.ny << "\n";
    os << std::setw(20) << "Steps" << ": " << cfg.steps << "\n";
    os << std::setw(20) << "Boundary" << ": " << to_string(cfg.bc) << "\n";
    os << std::setw(20) << "Initialization" << ": " << to_string(cfg.init) << "\n";
    os << std::setw(20) << "Ranks" << ": " << ranks << "\n";
    os << std::setw(20) << "Threads" << ": " << threads << "\n";

    os << std::fixed << std::setprecision(6);
    os << std::setw(20) << "Total time (s)" << ": " << stats.total_time_sec << "\n";
    os << std::setw(20) << "Compute time (s)" << ": " << stats.compute_time_sec << "\n";
    os << std::setw(20) << "MLUPS" << ": " << stats.mlups << "\n";
    os << std::setw(20) << "Efficiency" << ": " << stats.efficiency << "\n";
    os << std::setw(20) << "CSV output" << ": " << cfg.output_csv << "\n";
    os << std::setw(20) << "Notes" << ": " << stats.notes << "\n";

    os << line << "\n";
}

void append_run_stats_csv(
    const std::string& path,
    SolverMode mode,
    const SimulationConfig& cfg,
    int ranks,
    int threads,
    const RunStats& stats
) {
    ensure_parent_exists(path);
    const bool write_header = file_is_empty_or_missing(path);

    std::ofstream out(path, std::ios::app);
    if (!out) {
        throw std::runtime_error("Cannot open output CSV: " + path);
    }

    if (write_header) {
        out << "mode,Nx,Ny,nsteps,ranks,threads,time_sec,mlups,efficiency,notes\n";
    }

    out << to_string(mode) << ","
        << cfg.nx << ","
        << cfg.ny << ","
        << cfg.steps << ","
        << ranks << ","
        << threads << ","
        << std::setprecision(10) << stats.compute_time_sec << ","
        << stats.mlups << ","
        << stats.efficiency << ","
        << "\"" << stats.notes << "\"\n";
}

void write_field_csv(const std::string& path, const Grid2D& field, double lx, double ly) {
    if (path.empty()) {
        return;
    }

    ensure_parent_exists(path);
    std::ofstream out(path);
    if (!out) {
        throw std::runtime_error("Cannot open field CSV: " + path);
    }

    const double dx = lx / static_cast<double>(field.nx() - 1);
    const double dy = ly / static_cast<double>(field.ny() - 1);

    out << "i,j,x,y,T\n";
    out << std::setprecision(14);
    for (std::size_t i = 0; i < field.nx(); ++i) {
        const double x = static_cast<double>(i) * dx;
        for (std::size_t j = 0; j < field.ny(); ++j) {
            const double y = static_cast<double>(j) * dy;
            out << i << "," << j << "," << x << "," << y << "," << field(i, j) << "\n";
        }
    }
}

}  // namespace heat
