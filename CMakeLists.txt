cmake_minimum_required(VERSION 3.10)
project(AlgorithmsBenchmark)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/main.cpp
    src/sorting.cpp
    src/searching.cpp
    src/benchmark.cpp
)

# Create executable
add_executable(benchmark ${SOURCES})

# Optional: Add optimization flags
if(MSVC)
    target_compile_options(benchmark PRIVATE /O2)
else()
    target_compile_options(benchmark PRIVATE -O2)
endif()
