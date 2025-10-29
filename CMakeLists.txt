cmake_minimum_required(VERSION 3.24)
project(biqbin LANGUAGES C CXX)

# O3 optimization, -fexceptions, fPIC position independant, -fno-common global vars, fast maths
# set(CMAKE_CXX_FLAGS  "-O3 -fexceptions -fPIC -fno-common -ffast-math")

# I need it verbose for debugging
set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_CXX_FLAGS "-O3 -fexceptions -ffast-math -fno-common")
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

find_package(Python3 COMPONENTS Interpreter Development REQUIRED)

# Tell CMake where pip installed pybind11
execute_process(
    COMMAND "${Python3_EXECUTABLE}" -m pybind11 --cmakedir
    OUTPUT_VARIABLE PYBIND11_CMAKE_DIR
    OUTPUT_STRIP_TRAILING_WHITESPACE
)
list(APPEND CMAKE_PREFIX_PATH "${PYBIND11_CMAKE_DIR}")

find_package(pybind11 REQUIRED)

# find_package(pybind11 CONFIG REQUIRED)

# execute_process(
#     COMMAND "${Python3_EXECUTABLE}" -m pybind11 --cmakedir
#     OUTPUT_VARIABLE PYBIND11_CMAKE_DIR
#     OUTPUT_STRIP_TRAILING_WHITESPACE
# )
# list(APPEND CMAKE_PREFIX_PATH "${PYBIND11_CMAKE_DIR}")

find_package(pybind11 REQUIRED)
find_package(MPI REQUIRED)
find_package(BLAS REQUIRED)

# ************* BIQBIN ****************
pybind11_add_module(biqbin
    src/wrapper.cpp
    src/biqbin.cpp
    src/heuristic.cpp
    src/data_getter/data_getter.cpp
    src/data_getter/data_getter_wrapper.cpp
)

target_include_directories(biqbin PRIVATE
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/include/biqbin
    ${PROJECT_SOURCE_DIR}/include/data_getter
)
# *************************************************
# Create an interface target for header-only spdlog
add_library(spdlog_header_only INTERFACE)
target_include_directories(spdlog_header_only INTERFACE
    ${PROJECT_SOURCE_DIR}/include/external/spdlog/include
)

target_link_libraries(biqbin PRIVATE
    spdlog_header_only
    MPI::MPI_CXX
    ${BLAS_LIBRARIES}
)

# SPDLOG 
pybind11_add_module(spdlog
    src/pyspdlog.cpp
)

target_include_directories(spdlog PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(spdlog PRIVATE
    spdlog_header_only
)

# BQP placeholder
pybind11_add_module(bqp
    src/bqp_PLACEHOLDER/bqp_data_processing.cpp
)

target_include_directories(bqp PRIVATE
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/include/data_getter
    ${PROJECT_SOURCE_DIR}/include/bqp_PLACEHOLDER
)
target_link_libraries(bqp PRIVATE
    spdlog_header_only
    MPI::MPI_CXX
    ${BLAS_LIBRARIES}
)
