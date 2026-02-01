#!/bin/bash
# Build script for Algorithms Performance Benchmark

set -e

echo ""
echo "===================================================================="
echo "Algorithms Performance Benchmark - Build Script"
echo "===================================================================="
echo ""

# Check if CMake is installed
if ! command -v cmake &> /dev/null; then
    echo "ERROR: CMake is not installed"
    echo "Please install CMake from: https://cmake.org/download/"
    echo ""
    exit 1
fi

# Create build directory
if [ ! -d "build" ]; then
    echo "Creating build directory..."
    mkdir build
else
    echo "Build directory already exists"
fi

# Generate build files
echo ""
echo "Generating CMake build files..."
cd build
cmake ..

# Build the project
echo ""
echo "Building project..."
cmake --build . --config Release --parallel

echo ""
echo "===================================================================="
echo "Build completed successfully!"
echo "===================================================================="
echo ""
echo "Executable location: build/benchmark"
echo ""
echo "To run the benchmark, execute:"
echo "  ./build/benchmark"
echo ""
