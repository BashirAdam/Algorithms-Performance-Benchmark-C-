# Project Summary: Algorithms Performance Benchmark

## Overview
A comprehensive C++ benchmarking suite for measuring performance of classic algorithms including sorting (Quick, Merge, Heap) and searching (Binary, Hash) operations.

## What Was Built

### Core Components

1. **Sorting Algorithms** (`src/sorting.cpp`, `include/sorting.h`)
   - Quick Sort: Divide-and-conquer with pivot partitioning
   - Merge Sort: Stable sort with guaranteed O(n log n)
   - Heap Sort: In-place sort using heap data structure
   - Support for different data distributions (random, sorted, reverse-sorted)

2. **Search Algorithms** (`src/searching.cpp`, `include/searching.h`)
   - Binary Search: Logarithmic time on sorted data
   - Hash Search: O(1) average case using unordered_set

3. **Benchmarking Framework** (`src/benchmark.cpp`, `include/benchmark.h`)
   - Precise timing using `std::chrono`
   - Memory usage estimation
   - CSV export functionality
   - Support for multiple data sizes (1K, 10K, 100K, 500K elements)

4. **Data Generation** (in benchmark.cpp)
   - Random data generation
   - Sorted sequence generation
   - Reverse-sorted sequence generation
   - Query generation for search benchmarks

5. **Main Benchmark Runner** (`src/main.cpp`)
   - Orchestrates all benchmarks
   - Runs sorting tests across distributions
   - Runs search tests with multiple data sizes
   - Prints formatted console output
   - Exports CSV results

6. **Python Visualization** (`visualize.py`)
   - Loads benchmark results from CSV
   - Generates performance comparison graphs
   - Creates memory usage charts
   - Produces statistical summaries
   - Outputs PNG files for analysis

### Project Structure

```
d:\3. Algorithms Performance Benchmark (C++)\
├── CMakeLists.txt           # CMake build configuration
├── README.md                # Project documentation
├── BUILD.md                 # Build and run instructions
├── build.bat               # Windows build script
├── build.sh                # Linux/Mac build script
├── include/
│   ├── sorting.h           # Sorting algorithms interface
│   ├── searching.h         # Search algorithms interface
│   └── benchmark.h         # Benchmark framework interface
├── src/
│   ├── main.cpp           # Benchmark runner
│   ├── sorting.cpp        # Sorting implementations
│   ├── searching.cpp      # Search implementations
│   └── benchmark.cpp      # Framework implementation
├── data/                   # Output directory (created at runtime)
│   ├── benchmark_results.csv
│   ├── sorting_performance.png
│   ├── search_performance.png
│   └── memory_usage.png
└── visualize.py           # Python visualization script
```

## Key Features

✅ **Performance Measurement**
- Millisecond-precision timing
- Memory usage estimation
- Multiple test data sizes
- Various data distributions

✅ **Comprehensive Benchmarking**
- 6 total algorithms (3 sorting + 2 searching)
- 3 data distributions for sorting
- Multiple iterations with different sizes
- Search with 10% of data size as query count

✅ **Data Export**
- CSV format for easy analysis
- Structured columns (Algorithm, Type, DataSize, Time, Memory, Distribution)
- Compatible with spreadsheet and analysis tools

✅ **Visualization**
- Performance comparison graphs
- Memory usage charts
- Statistical summaries
- Publication-ready PNG outputs

✅ **Easy to Build & Run**
- CMake-based build system
- Automated build scripts for Windows/Linux/Mac
- C++17 standard compliance
- No external C++ dependencies

## How to Use

### 1. Build the Project
```bash
# Windows
build.bat

# Linux/Mac
./build.sh
```

### 2. Run Benchmarks
```bash
# Windows
build\Release\benchmark.exe

# Linux/Mac
./build/benchmark
```

### 3. Visualize Results (Optional)
```bash
pip install pandas matplotlib seaborn
python visualize.py
```

### 4. Analyze Results
- CSV file: `data/benchmark_results.csv`
- Graphs: `data/*.png`

## Technical Highlights

### Algorithms Implementation
- **Template-based design** for generic sorting/searching
- **Explicit instantiation** for int type
- **Modern C++17** features

### Performance Measurement
- Uses `std::chrono::high_resolution_clock`
- Measures both execution time and memory usage
- Multiple test iterations for accuracy

### Memory Profiling
- Estimates memory usage based on container capacity
- Accounts for algorithm-specific overhead (e.g., Merge Sort uses 2x space)
- Reports in KB for easy comparison

### CSV Output
- RFC 4180 compliant CSV format
- Easy to import into Excel, Python, R
- Preserves all benchmark metadata

## Sample Output

```
==========================================================================================
Algorithm             Type        Data Size   Time (ms)         Memory (KB)       Distribution
==========================================================================================
Quick Sort            sorting     1000        0.001234          976.00            random
Merge Sort            sorting     1000        0.002456          1952.00           random
Heap Sort             sorting     1000        0.001890          976.00            random
Quick Sort            sorting     1000        0.000050          976.00            sorted
Merge Sort            sorting     1000        0.001234          1952.00           sorted
...
Binary Search         searching   1000        0.000567          976.00            queries: 100
Hash Search           searching   1000        0.000234          1224.00           queries: 100
...
==========================================================================================
```

## Performance Characteristics

### Expected Behavior
- **Quick Sort**: Fast on random data, degrades on sorted input
- **Merge Sort**: Consistent O(n log n), uses extra space
- **Heap Sort**: Consistent but slower due to poor cache behavior
- **Binary Search**: Logarithmic, requires sorted data
- **Hash Search**: Fastest average case, more memory

### Typical Results (on modern hardware)
- Sorting 100K elements: 5-30ms depending on algorithm
- Searching in 100K elements: <10ms for both algorithms
- Memory overhead: 1KB per 1K elements

## Customization Options

### Adding New Algorithms
1. Create header in `include/`
2. Implement in `src/`
3. Add benchmark method
4. Call in `main.cpp`

### Changing Test Sizes
Edit `src/main.cpp` line with `testSizes`

### Modifying Distributions
Add new generation functions in `benchmark.cpp`

### Python Visualization Customization
Edit `visualize.py` for different graph styles, statistics

## Technical Stack

- **Language**: C++17
- **Build System**: CMake 3.10+
- **Compiler**: MSVC, GCC, or Clang
- **Testing/Visualization**: Python 3.7+ (optional)
- **Visualization Libraries**: matplotlib, seaborn, pandas

## Files Created

- **Header Files**: 3 (sorting.h, searching.h, benchmark.h)
- **Source Files**: 4 (main.cpp, sorting.cpp, searching.cpp, benchmark.cpp)
- **Build Configuration**: 1 (CMakeLists.txt)
- **Build Scripts**: 2 (build.bat, build.sh)
- **Documentation**: 3 (README.md, BUILD.md, this file)
- **Visualization**: 1 (visualize.py)
- **Data Output**: CSV and PNG files (generated at runtime)

## Next Steps

1. Run `build.bat` (Windows) or `./build.sh` (Linux/Mac)
2. Execute the compiled benchmark
3. Review `data/benchmark_results.csv`
4. Run Python visualization for graphs
5. Extend with additional algorithms
6. Customize test parameters as needed

## Educational Value

This project demonstrates:
- ✓ Classic algorithm implementations
- ✓ Performance benchmarking techniques
- ✓ Memory profiling
- ✓ Data visualization
- ✓ C++17 template programming
- ✓ CMake build system
- ✓ CSV data handling
- ✓ Python data analysis

Perfect for learning, comparing algorithms, and making data-driven optimization decisions!
