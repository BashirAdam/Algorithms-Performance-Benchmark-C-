# BUILD AND RUN INSTRUCTIONS

## Prerequisites

### Windows
1. **CMake** (3.10 or higher)
   - Download from: https://cmake.org/download/
   - Add to PATH during installation
   
2. **Visual Studio** or **MSVC Compiler**
   - Visual Studio 2019 or newer with C++ development tools
   - Or MinGW/Clang with C++17 support

### Linux/Mac
```bash
# Ubuntu/Debian
sudo apt-get install build-essential cmake

# macOS
brew install cmake
```

## Building

### Windows (Recommended)

**Method 1: Using build.bat script**
```cmd
cd "d:\3. Algorithms Performance Benchmark (C++)"
build.bat
```

**Method 2: Manual CMake**
```cmd
cd "d:\3. Algorithms Performance Benchmark (C++)"
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022"
cmake --build . --config Release --parallel
```

### Linux/Mac

**Method 1: Using build.sh script**
```bash
cd "d:/3. Algorithms Performance Benchmark (C++)"
chmod +x build.sh
./build.sh
```

**Method 2: Manual CMake**
```bash
cd "d:/3. Algorithms Performance Benchmark (C++)"
mkdir -p build
cd build
cmake ..
make -j$(nproc)
```

## Running the Benchmark

### Windows
```cmd
cd build
Release\benchmark.exe
```

### Linux/Mac
```bash
cd build
./benchmark
```

## Expected Output

The program will run benchmarks on sorting and searching algorithms with different data sizes and distributions. Output will look like:

```
=== Algorithms Performance Benchmark ===

Running sorting benchmarks...

Testing with 1000 elements...
Testing with 10000 elements...
Testing with 100000 elements...
Testing with 500000 elements...

Running searching benchmarks...

Testing search with 1000 elements...
Testing search with 10000 elements...
Testing search with 100000 elements...
Testing search with 500000 elements...

==========================================================================================
Algorithm             Type        Data Size   Time (ms)         Memory (KB)       Distribution
==========================================================================================
Quick Sort            sorting     1000        0.001234          976.00            random
Merge Sort            sorting     1000        0.002345          1952.00           random
...

==========================================================================================

Results exported to: data/benchmark_results.csv

Benchmark completed successfully!
```

## Generating Visualizations

After running the benchmark:

```bash
# Install Python dependencies
pip install pandas matplotlib seaborn

# Generate graphs
python visualize.py
```

This creates:
- `data/sorting_performance.png`
- `data/search_performance.png`
- `data/memory_usage.png`

## Troubleshooting

### CMake not found
- Windows: Ensure CMake is added to PATH. Download from https://cmake.org/download/
- Linux: Run `sudo apt-get install cmake`
- Mac: Run `brew install cmake`

### Compiler not found (Windows)
- Install Visual Studio Community with C++ development tools
- Or use `cmake .. -G "MinGW Makefiles"` if using MinGW

### Build fails
1. Delete the `build` directory
2. Run CMake configuration again
3. Check for C++17 compiler support

### "No such file or directory" in src/
This might be due to template instantiation. Ensure all source files are properly included in CMakeLists.txt.

## Customizing the Benchmark

Edit `src/main.cpp` to change:
- Test data sizes (line with `testSizes`)
- Number of search queries
- Test distributions
- Add new algorithms

Then rebuild using the build script or manual CMake commands above.

## Performance Optimization Tips

1. Build in Release mode (not Debug)
2. Use `-O3` optimization flags
3. Disable hyperthreading if comparing results
4. Close other applications
5. Run multiple times and average results
6. Use performance monitoring tools (perf, VTune, etc.)

## Next Steps

1. Run benchmark: `./benchmark` (or `benchmark.exe` on Windows)
2. Check results in `data/benchmark_results.csv`
3. Generate visualizations: `python visualize.py`
4. Analyze performance graphs in `data/*.png`
5. Customize and extend algorithms as needed
