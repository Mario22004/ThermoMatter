cmake_minimum_required(VERSION 3.22)
project(ThermoMatter VERSION 0.1.0 LANGUAGES CXX)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
  message(FATAL_ERROR "In-source builds are not allowed. Use: cmake -B build")
endif()

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(TM_ENABLE_OPENMP    "Build the solver with OpenMP" ON)
option(TM_BUILD_PYTHON     "Build pybind11 module"        ON)
option(TM_BUILD_TESTS      "Build GoogleTest tests"       ON)
option(TM_BUILD_BENCHMARKS "Build C++ benchmarks"         OFF)

add_subdirectory(src)


if(TM_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests/cpp)
endif()
