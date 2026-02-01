# Algorithms Performance Benchmark (C++)

A comprehensive benchmarking suite for classic algorithms with performance measurement and visualization.

## Features

- **Sorting Algorithms**: Quick Sort, Merge Sort, Heap Sort
- **Search Algorithms**: Binary Search, Hash-based Search
- **Measurements**: 
  - Execution time (milliseconds)
  - Memory usage (KB)
  - Multiple data distributions (random, sorted, reverse-sorted)
- **Output**: CSV results with optional Python visualization
- **Graphs**: Performance comparison charts for all algorithms

## Project Structure

```
.
├── CMakeLists.txt          # Build configuration
├── include/
│   ├── sorting.h           # Sorting algorithms interface
│   ├── searching.h         # Search algorithms interface
│   └── benchmark.h         # Benchmarking framework
├── src/
│   ├── main.cpp           # Main benchmark runner
│   ├── sorting.cpp        # Sorting implementations
│   ├── searching.cpp      # Search implementations
│   └── benchmark.cpp      # Benchmark framework implementation
├── data/                   # Output directory for CSV and graphs
├── visualize.py           # Python visualization script
└── README.md              # This file
```

## Building

### Prerequisites
- C++17 compiler (MSVC, GCC, or Clang)
- CMake 3.10 or higher
- Python 3.7+ (for visualization, optional)

### Compilation

```bash
# Create build directory
mkdir build
cd build

# Generate build files
cmake ..

# Build the project
cmake --build . --config Release
```

### On Windows
```bash
cmake --build . --config Release --parallel
```

## Running Benchmarks

```bash
# From build directory (after compilation)
./benchmark          # Linux/Mac
benchmark.exe        # Windows
```

The program will:
1. Test sorting algorithms with 1K, 10K, 100K, and 500K elements
2. Test search algorithms with the same data sizes
3. Export results to `data/benchmark_results.csv`
4. Display results in the console

## Visualization (Optional)

To generate performance graphs:

```bash
# Install required Python packages
pip install pandas matplotlib seaborn

# Run visualization script
python visualize.py
```

This generates:
- `data/sorting_performance.png` - Sorting algorithm performance
- `data/search_performance.png` - Search algorithm performance
- `data/memory_usage.png` - Memory usage comparison

## CSV Output Format

The `benchmark_results.csv` contains:

```
Algorithm,Type,DataSize,ExecutionTime(ms),MemoryUsage(KB),Distribution
Quick Sort,sorting,1000,0.123456,976.00,random
Merge Sort,sorting,1000,0.234567,1952.00,random
Heap Sort,sorting,1000,0.089123,976.00,random
...
```

## Algorithm Details

### Sorting Algorithms

**Quick Sort**
- Average Time Complexity: O(n log n)
- Worst Time Complexity: O(n²)
- Space Complexity: O(log n)
- In-place sorting with good cache locality

**Merge Sort**
- Time Complexity: O(n log n) guaranteed
- Space Complexity: O(n)
- Stable sorting, consistent performance
- Requires extra space for merging

**Heap Sort**
- Time Complexity: O(n log n) guaranteed
- Space Complexity: O(1)
- In-place sorting
- Slower practical performance due to poor cache behavior

### Search Algorithms

**Binary Search**
- Time Complexity: O(log n)
- Space Complexity: O(log n) for recursive implementation
- Requires sorted data
- Efficient for large datasets

**Hash Search**
- Average Time Complexity: O(1)
- Space Complexity: O(n)
- Best for point lookups
- Fastest average case, but uses more memory

## Sample Results

Typical performance on modern hardware (results will vary):

```
Sorting with 100K elements (random):
  Quick Sort:   ~10-15 ms
  Merge Sort:   ~15-20 ms
  Heap Sort:    ~20-25 ms

Search in 100K elements (10K queries):
  Binary Search: ~5-8 ms
  Hash Search:   ~2-3 ms
```

## Customization

### Modifying Test Sizes

Edit `src/main.cpp`:

```cpp
std::vector<int> testSizes = {1000, 10000, 100000, 500000};
```

### Adding New Algorithms

1. Add algorithm header to `include/`
2. Implement algorithm in `src/`
3. Add benchmark method in `benchmark.h` and `benchmark.cpp`
4. Call benchmark in `main.cpp`

### Modifying Python Visualization

Edit `visualize.py` to:
- Change plot styles and colors
- Add additional statistics
- Generate different graph types

## Performance Tips

1. **Build in Release mode** for accurate benchmarking
2. **Close other applications** to reduce system interference
3. **Run multiple times** for consistent results
4. **Use larger datasets** (100K+) for more meaningful comparisons
5. **Consider CPU scaling** - disable dynamic CPU frequency for consistent results

## Limitations

- Memory usage is estimated; actual usage may vary
- Single-threaded benchmarks
- No SIMD optimizations
- Results depend heavily on system configuration and load

## Future Enhancements

- [ ] Parallel sorting (OpenMP/TBB)
- [ ] SIMD optimizations
- [ ] More search algorithms (Radix Search, etc.)
- [ ] More sorting algorithms (Shell Sort, Insertion Sort, etc.)
- [ ] JSON output format
- [ ] Web-based visualization dashboard
- [ ] Statistical analysis (confidence intervals, etc.)

## References

- [Big O Notation](https://en.wikipedia.org/wiki/Big_O_notation)
- [Sorting Algorithms Comparison](https://en.wikipedia.org/wiki/Comparison_sort)
- [Search Algorithms](https://en.wikipedia.org/wiki/Search_algorithm)

## License

MIT License - Feel free to use for educational purposes.

## Author

Algorithm Performance Benchmark Suite
