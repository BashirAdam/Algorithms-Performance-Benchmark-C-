#include <iostream>
#include <vector>
#include <iomanip>
#include "benchmark.h"
#include "sorting.h"
#include "searching.h"

void printResults(const Benchmark& benchmark) {
    std::cout << "\n" << std::string(90, '=') << std::endl;
    std::cout << std::left << std::setw(20) << "Algorithm"
              << std::setw(12) << "Type"
              << std::setw(12) << "Data Size"
              << std::setw(18) << "Time (ms)"
              << std::setw(18) << "Memory (KB)"
              << std::setw(20) << "Distribution" << std::endl;
    std::cout << std::string(90, '-') << std::endl;
    
    for (const auto& result : benchmark.getResults()) {
        std::cout << std::left << std::setw(20) << result.algorithm
                  << std::setw(12) << result.type
                  << std::setw(12) << result.dataSize
                  << std::setw(18) << std::fixed << std::setprecision(6) << result.executionTime
                  << std::setw(18) << std::fixed << std::setprecision(2) << result.memoryUsage
                  << std::setw(20) << result.distribution << std::endl;
    }
    std::cout << std::string(90, '=') << std::endl;
}

int main() {
    std::cout << "=== Algorithms Performance Benchmark ===" << std::endl;
    
    Benchmark benchmark;
    
    // Test sizes
    std::vector<int> testSizes = {1000, 10000, 100000, 500000};
    
    std::cout << "\nRunning sorting benchmarks...\n" << std::endl;
    
    for (int size : testSizes) {
        std::cout << "Testing with " << size << " elements..." << std::endl;
        
        // Random distribution
        auto randomData = generateRandomData(size);
        benchmark.benchmarkQuickSort(randomData, "random");
        benchmark.benchmarkMergeSort(randomData, "random");
        benchmark.benchmarkHeapSort(randomData, "random");
        
        // Sorted distribution
        auto sortedData = generateSortedData(size);
        benchmark.benchmarkQuickSort(sortedData, "sorted");
        benchmark.benchmarkMergeSort(sortedData, "sorted");
        benchmark.benchmarkHeapSort(sortedData, "sorted");
        
        // Reverse sorted distribution
        auto reverseSortedData = generateReverseSortedData(size);
        benchmark.benchmarkQuickSort(reverseSortedData, "reverse_sorted");
        benchmark.benchmarkMergeSort(reverseSortedData, "reverse_sorted");
        benchmark.benchmarkHeapSort(reverseSortedData, "reverse_sorted");
    }
    
    std::cout << "\nRunning searching benchmarks...\n" << std::endl;
    
    // Search benchmarks
    for (int size : testSizes) {
        std::cout << "Testing search with " << size << " elements..." << std::endl;
        
        auto data = generateRandomData(size);
        auto queries = generateSearchQueries(size / 10, 1000000);
        
        benchmark.benchmarkBinarySearch(data, queries);
        benchmark.benchmarkHashSearch(data, queries);
    }
    
    // Print and export results
    printResults(benchmark);
    benchmark.exportToCSV("data/benchmark_results.csv");
    
    std::cout << "\nBenchmark completed successfully!" << std::endl;
    
    return 0;
}
