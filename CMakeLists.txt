cmake_minimum_required(VERSION 3.18)
project(hpc_heat_diffusion VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(HEAT_ENABLE_SANITIZERS "Enable address/undefined sanitizers for Debug builds" OFF)
option(HEAT_ENABLE_MPI "Enable MPI solvers when MPI is available" ON)
option(HEAT_ENABLE_OPENMP "Enable OpenMP solvers when OpenMP is available" ON)
option(HEAT_WARNINGS_AS_ERRORS "Treat warnings as errors" OFF)
option(HEAT_BUILD_TESTS "Build unit/integration tests" ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(CompilerWarnings)
include(Sanitizers)

if(HEAT_ENABLE_OPENMP)
  find_package(OpenMP QUIET)
endif()

if(HEAT_ENABLE_MPI)
  find_package(MPI QUIET)
endif()

add_library(heat_core
  src/grid.cpp
  src/boundary.cpp
  src/initialization.cpp
  src/solver_common.cpp
  src/sequential_solver.cpp
  src/openmp_solver.cpp
  src/mpi_solver.cpp
  src/hybrid_solver.cpp
  src/timer.cpp
  src/validation.cpp
  src/io.cpp
  src/cli.cpp
)

target_include_directories(heat_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_definitions(heat_core PUBLIC
  $<$<BOOL:${OpenMP_CXX_FOUND}>:HEAT_HAS_OPENMP=1>
  $<$<NOT:$<BOOL:${OpenMP_CXX_FOUND}>>:HEAT_HAS_OPENMP=0>
  $<$<BOOL:${MPI_CXX_FOUND}>:HEAT_HAS_MPI=1>
  $<$<NOT:$<BOOL:${MPI_CXX_FOUND}>>:HEAT_HAS_MPI=0>
)

set_project_warnings(heat_core ${HEAT_WARNINGS_AS_ERRORS})
if(HEAT_ENABLE_SANITIZERS)
  enable_sanitizers(heat_core)
endif()

if(OpenMP_CXX_FOUND)
  target_link_libraries(heat_core PUBLIC OpenMP::OpenMP_CXX)
endif()

if(MPI_CXX_FOUND)
  target_link_libraries(heat_core PUBLIC MPI::MPI_CXX)
endif()

add_executable(heat_seq src/main_seq.cpp)
target_link_libraries(heat_seq PRIVATE heat_core)
set_project_warnings(heat_seq ${HEAT_WARNINGS_AS_ERRORS})
if(HEAT_ENABLE_SANITIZERS)
  enable_sanitizers(heat_seq)
endif()

add_executable(heat_omp src/main_omp.cpp)
target_link_libraries(heat_omp PRIVATE heat_core)
set_project_warnings(heat_omp ${HEAT_WARNINGS_AS_ERRORS})
if(HEAT_ENABLE_SANITIZERS)
  enable_sanitizers(heat_omp)
endif()

add_executable(heat_mpi src/main_mpi.cpp)
target_link_libraries(heat_mpi PRIVATE heat_core)
set_project_warnings(heat_mpi ${HEAT_WARNINGS_AS_ERRORS})
if(HEAT_ENABLE_SANITIZERS)
  enable_sanitizers(heat_mpi)
endif()

add_executable(heat_hybrid src/main_hybrid.cpp)
target_link_libraries(heat_hybrid PRIVATE heat_core)
set_project_warnings(heat_hybrid ${HEAT_WARNINGS_AS_ERRORS})
if(HEAT_ENABLE_SANITIZERS)
  enable_sanitizers(heat_hybrid)
endif()

if(HEAT_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
