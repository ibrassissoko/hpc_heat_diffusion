#include "hybrid_solver.h"

#include "solver_common.h"

#include <algorithm>
#include <cstddef>
#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>

#if HEAT_HAS_MPI
#include <mpi.h>
#endif
#if HEAT_HAS_OPENMP
#include <omp.h>
#endif

namespace heat {
namespace {

struct RowPartition {
    std::size_t global_begin = 0;
    std::size_t global_end = 0;
    std::size_t local_rows = 0;
};

RowPartition partition_rows_1d(std::size_t nx, int rank, int size) {
    const std::size_t base = nx / static_cast<std::size_t>(size);
    const std::size_t rem = nx % static_cast<std::size_t>(size);
    const std::size_t local_rows = base + (static_cast<std::size_t>(rank) < rem ? 1U : 0U);
    const std::size_t begin =
        static_cast<std::size_t>(rank) * base + std::min(static_cast<std::size_t>(rank), rem);
    std::size_t end = begin;
    if (local_rows > 0) {
        end = begin + local_rows - 1U;
    }
    return RowPartition{begin, end, local_rows};
}

void configure_openmp_runtime(const SimulationConfig& cfg) {
#if HEAT_HAS_OPENMP
    omp_set_num_threads(cfg.threads);
    omp_sched_t sched = omp_sched_static;
    if (cfg.omp_schedule == OmpSchedule::Dynamic) sched = omp_sched_dynamic;
    if (cfg.omp_schedule == OmpSchedule::Guided) sched = omp_sched_guided;
    omp_set_schedule(sched, 0);
#else
    (void)cfg;
#endif
}

void apply_local_physical_bc(Grid2D& local, const SimulationConfig& cfg, const RowPartition& p) {
    if (p.local_rows == 0) {
        return;
    }

    const std::size_t ny = cfg.ny;
    const std::size_t local_rows = p.local_rows;

    if (cfg.bc == BoundaryType::Dirichlet) {
        for (std::size_t li = 1; li <= local_rows; ++li) {
            local(li, 0) = cfg.boundary.bottom;
            local(li, ny - 1) = cfg.boundary.top;
        }
    } else {
        for (std::size_t li = 1; li <= local_rows; ++li) {
            local(li, 0) = local(li, 1);
            local(li, ny - 1) = local(li, ny - 2);
        }
    }

    if (p.global_begin == 0) {
        if (cfg.bc == BoundaryType::Dirichlet) {
            for (std::size_t j = 0; j < ny; ++j) {
                local(1, j) = cfg.boundary.left;
            }
        } else if (local_rows >= 2) {
            for (std::size_t j = 0; j < ny; ++j) {
                local(1, j) = local(2, j);
            }
        }
    }

    if (p.global_end == cfg.nx - 1) {
        if (cfg.bc == BoundaryType::Dirichlet) {
            for (std::size_t j = 0; j < ny; ++j) {
                local(local_rows, j) = cfg.boundary.right;
            }
        } else if (local_rows >= 2) {
            for (std::size_t j = 0; j < ny; ++j) {
                local(local_rows, j) = local(local_rows - 1, j);
            }
        }
    }
}

inline void update_row(
    const Grid2D& local_current,
    Grid2D& local_next,
    std::size_t li,
    std::size_t ny,
    double cx,
    double cy,
    bool isotropic,
    double factor
) {
    const double* old_buf = local_current.raw_data();
    double* new_buf = local_next.raw_data();
    const std::size_t row = li * ny;
    const std::size_t up = (li - 1) * ny;
    const std::size_t down = (li + 1) * ny;

    for (std::size_t j = 1; j < ny - 1; ++j) {
        const std::size_t idx = row + j;
        const double c = old_buf[idx];
        const double n = old_buf[up + j];
        const double s = old_buf[down + j];
        const double w = old_buf[idx - 1];
        const double e = old_buf[idx + 1];
        if (isotropic) {
            new_buf[idx] = c + factor * (n + s + w + e - 4.0 * c);
        } else {
            new_buf[idx] = c + cx * (n + s - 2.0 * c) + cy * (w + e - 2.0 * c);
        }
    }
}

void post_halo_exchange(
    Grid2D& local_current,
    std::size_t local_rows,
    std::size_t ny,
    int north,
    int south,
    MPI_Request requests[4]
) {
    if (local_rows == 0) {
        for (int i = 0; i < 4; ++i) {
            requests[i] = MPI_REQUEST_NULL;
        }
        return;
    }

    static constexpr int TAG_UP = 100;
    static constexpr int TAG_DOWN = 101;
    double* old_buf = local_current.raw_data();

    MPI_Irecv(old_buf + 0 * ny, static_cast<int>(ny), MPI_DOUBLE, north, TAG_DOWN, MPI_COMM_WORLD, &requests[0]);
    MPI_Irecv(old_buf + (local_rows + 1) * ny, static_cast<int>(ny), MPI_DOUBLE, south, TAG_UP, MPI_COMM_WORLD, &requests[1]);
    MPI_Isend(old_buf + 1 * ny, static_cast<int>(ny), MPI_DOUBLE, north, TAG_UP, MPI_COMM_WORLD, &requests[2]);
    MPI_Isend(old_buf + local_rows * ny, static_cast<int>(ny), MPI_DOUBLE, south, TAG_DOWN, MPI_COMM_WORLD, &requests[3]);
}

}  // namespace

#if !HEAT_HAS_MPI
RunStats run_hybrid_solver(const SimulationConfig&, Grid2D&, Grid2D&) {
    throw std::logic_error("Hybrid solver requested but project was built without MPI support.");
}
#else
RunStats run_hybrid_solver(const SimulationConfig& cfg, Grid2D& current, Grid2D& next) {
    (void)next;
    int rank = 0;
    int size = 1;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    const RowPartition p = partition_rows_1d(cfg.nx, rank, size);
    configure_openmp_runtime(cfg);

    const int north = (rank == 0) ? MPI_PROC_NULL : rank - 1;
    const int south = (rank == size - 1) ? MPI_PROC_NULL : rank + 1;

    const double dx = cfg.lx / static_cast<double>(cfg.nx - 1);
    const double dy = cfg.ly / static_cast<double>(cfg.ny - 1);
    const double inv_dx2 = 1.0 / (dx * dx);
    const double inv_dy2 = 1.0 / (dy * dy);
    const double cx = cfg.alpha * cfg.dt * inv_dx2;
    const double cy = cfg.alpha * cfg.dt * inv_dy2;
    const bool isotropic = std::abs(dx - dy) <= (1e-14 * std::max(dx, dy));
    const double factor = cfg.alpha * cfg.dt * inv_dx2;

    Grid2D local_current(p.local_rows + 2, cfg.ny, 0.0);
    Grid2D local_next(p.local_rows + 2, cfg.ny, 0.0);

    for (std::size_t li = 1; li <= p.local_rows; ++li) {
        const std::size_t gi = p.global_begin + (li - 1);
        for (std::size_t j = 0; j < cfg.ny; ++j) {
            local_current(li, j) = current(gi, j);
        }
    }
    apply_local_physical_bc(local_current, cfg, p);

    const double total_start = MPI_Wtime();
    double local_compute_sec = 0.0;

    for (std::size_t step = 0; step < cfg.steps; ++step) {
        MPI_Request requests[4] = {MPI_REQUEST_NULL, MPI_REQUEST_NULL, MPI_REQUEST_NULL, MPI_REQUEST_NULL};
        post_halo_exchange(local_current, p.local_rows, cfg.ny, north, south, requests);

        const double compute_start = MPI_Wtime();

        std::size_t update_begin = 1;
        std::size_t update_end = p.local_rows;
        if (p.local_rows > 0 && p.global_begin == 0) {
            ++update_begin;
        }
        if (p.local_rows > 0 && p.global_end == cfg.nx - 1 && update_begin <= update_end) {
            --update_end;
        }

        if (p.local_rows > 0 && update_begin <= update_end) {
            const std::size_t interior_begin = std::max<std::size_t>(update_begin, 2);
            const std::size_t interior_end =
                (p.local_rows >= 1) ? std::min<std::size_t>(update_end, p.local_rows - 1) : 0;

            if (interior_begin <= interior_end) {
#if HEAT_HAS_OPENMP
#pragma omp parallel for schedule(runtime)
#endif
                for (std::ptrdiff_t li = static_cast<std::ptrdiff_t>(interior_begin);
                     li <= static_cast<std::ptrdiff_t>(interior_end);
                     ++li) {
                    update_row(
                        local_current,
                        local_next,
                        static_cast<std::size_t>(li),
                        cfg.ny,
                        cx,
                        cy,
                        isotropic,
                        factor
                    );
                }
            }

            MPI_Waitall(4, requests, MPI_STATUSES_IGNORE);

            auto compute_if_needed = [&](std::size_t li) {
                if (li < update_begin || li > update_end) {
                    return;
                }
                if (interior_begin <= interior_end && li >= interior_begin && li <= interior_end) {
                    return;
                }
                update_row(local_current, local_next, li, cfg.ny, cx, cy, isotropic, factor);
            };

            compute_if_needed(update_begin);
            if (update_end != update_begin) {
                compute_if_needed(update_end);
            }
        } else {
            MPI_Waitall(4, requests, MPI_STATUSES_IGNORE);
        }

        local_compute_sec += MPI_Wtime() - compute_start;

        apply_local_physical_bc(local_next, cfg, p);
        local_current.swap(local_next);
    }

    std::vector<int> recvcounts;
    std::vector<int> displs;
    if (rank == 0) {
        recvcounts.resize(static_cast<std::size_t>(size), 0);
        displs.resize(static_cast<std::size_t>(size), 0);
        for (int r = 0; r < size; ++r) {
            const RowPartition pr = partition_rows_1d(cfg.nx, r, size);
            recvcounts[static_cast<std::size_t>(r)] = static_cast<int>(pr.local_rows * cfg.ny);
            displs[static_cast<std::size_t>(r)] = static_cast<int>(pr.global_begin * cfg.ny);
        }
    }

    const int send_count = static_cast<int>(p.local_rows * cfg.ny);
    double* send_ptr = (p.local_rows > 0) ? (local_current.raw_data() + cfg.ny) : nullptr;
    double* recv_ptr = (rank == 0) ? current.raw_data() : nullptr;
    MPI_Gatherv(
        send_ptr,
        send_count,
        MPI_DOUBLE,
        recv_ptr,
        rank == 0 ? recvcounts.data() : nullptr,
        rank == 0 ? displs.data() : nullptr,
        MPI_DOUBLE,
        0,
        MPI_COMM_WORLD
    );

    const double local_total_sec = MPI_Wtime() - total_start;
    double global_compute_sec = 0.0;
    double global_total_sec = 0.0;
    MPI_Reduce(&local_compute_sec, &global_compute_sec, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);
    MPI_Reduce(&local_total_sec, &global_total_sec, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

    RunStats stats{};
    if (rank == 0) {
        stats.total_time_sec = global_total_sec;
        stats.compute_time_sec = global_compute_sec;
        stats.mlups = compute_mlups(cfg.nx, cfg.ny, cfg.steps, global_compute_sec);
        stats.efficiency = 1.0;
        stats.notes =
            "hybrid-ranks:" + std::to_string(size) + ";threads:" + std::to_string(cfg.threads) +
            ";schedule:" + to_string(cfg.omp_schedule);
    }
    return stats;
}
#endif

}  // namespace heat
