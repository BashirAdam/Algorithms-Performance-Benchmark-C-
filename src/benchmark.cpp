#include "benchmark.h"
#include "sorting.h"
#include "searching.h"
#include <chrono>
#include <random>
#include <algorithm>
#include <fstream>
#include <iostream>
#include <iomanip>

// ============= DATA GENERATION =============
std::vector<int> generateRandomData(size_t size) {
    std::vector<int> data(size);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 1000000);
    
    for (size_t i = 0; i < size; i++) {
        data[i] = dis(gen);
    }
    return data;
}

std::vector<int> generateSortedData(size_t size) {
    std::vector<int> data(size);
    for (size_t i = 0; i < size; i++) {
        data[i] = i;
    }
    return data;
}

std::vector<int> generateReverseSortedData(size_t size) {
    std::vector<int> data(size);
    for (size_t i = 0; i < size; i++) {
        data[i] = size - i;
    }
    return data;
}

std::vector<int> generateSearchQueries(size_t count, size_t maxValue) {
    std::vector<int> queries(count);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, maxValue);
    
    for (size_t i = 0; i < count; i++) {
        queries[i] = dis(gen);
    }
    return queries;
}

// ============= BENCHMARK IMPLEMENTATION =============
void Benchmark::addResult(const BenchmarkResult& result) {
    results.push_back(result);
}

void Benchmark::benchmarkQuickSort(const std::vector<int>& data, const std::string& distribution) {
    std::vector<int> testData = data;
    size_t initialMemory = testData.capacity() * sizeof(int);
    
    auto start = std::chrono::high_resolution_clock::now();
    Sorting::quickSort(testData);
    auto end = std::chrono::high_resolution_clock::now();
    
    double executionTime = std::chrono::duration<double, std::milli>(end - start).count();
    double memoryUsage = initialMemory / 1024.0;  // KB
    
    addResult(BenchmarkResult("Quick Sort", "sorting", data.size(), executionTime, memoryUsage, distribution));
}

void Benchmark::benchmarkMergeSort(const std::vector<int>& data, const std::string& distribution) {
    std::vector<int> testData = data;
    size_t initialMemory = testData.capacity() * sizeof(int) * 2;  // Merge sort uses extra space
    
    auto start = std::chrono::high_resolution_clock::now();
    Sorting::mergeSort(testData);
    auto end = std::chrono::high_resolution_clock::now();
    
    double executionTime = std::chrono::duration<double, std::milli>(end - start).count();
    double memoryUsage = initialMemory / 1024.0;  // KB
    
    addResult(BenchmarkResult("Merge Sort", "sorting", data.size(), executionTime, memoryUsage, distribution));
}

void Benchmark::benchmarkHeapSort(const std::vector<int>& data, const std::string& distribution) {
    std::vector<int> testData = data;
    size_t initialMemory = testData.capacity() * sizeof(int);
    
    auto start = std::chrono::high_resolution_clock::now();
    Sorting::heapSort(testData);
    auto end = std::chrono::high_resolution_clock::now();
    
    double executionTime = std::chrono::duration<double, std::milli>(end - start).count();
    double memoryUsage = initialMemory / 1024.0;  // KB
    
    addResult(BenchmarkResult("Heap Sort", "sorting", data.size(), executionTime, memoryUsage, distribution));
}

void Benchmark::benchmarkBinarySearch(const std::vector<int>& data, const std::vector<int>& queries) {
    // Binary search requires sorted data
    std::vector<int> sortedData = data;
    std::sort(sortedData.begin(), sortedData.end());
    
    size_t initialMemory = sortedData.capacity() * sizeof(int);
    
    auto start = std::chrono::high_resolution_clock::now();
    int foundCount = 0;
    for (int query : queries) {
        if (Searching::binarySearch(sortedData, query)) {
            foundCount++;
        }
    }
    auto end = std::chrono::high_resolution_clock::now();
    
    double executionTime = std::chrono::duration<double, std::milli>(end - start).count();
    double memoryUsage = initialMemory / 1024.0;  // KB
    
    addResult(BenchmarkResult("Binary Search", "searching", data.size(), executionTime, memoryUsage, "queries: " + std::to_string(queries.size())));
}

void Benchmark::benchmarkHashSearch(const std::vector<int>& data, const std::vector<int>& queries) {
    size_t initialMemory = (data.capacity() * sizeof(int)) + (data.size() * 24);  // Hash table overhead
    
    Searching::HashSearch hs;
    
    auto buildStart = std::chrono::high_resolution_clock::now();
    hs.build(data);
    auto buildEnd = std::chrono::high_resolution_clock::now();
    
    auto searchStart = std::chrono::high_resolution_clock::now();
    int foundCount = 0;
    for (int query : queries) {
        if (hs.search(query)) {
            foundCount++;
        }
    }
    auto searchEnd = std::chrono::high_resolution_clock::now();
    
    double executionTime = std::chrono::duration<double, std::milli>(buildEnd - buildStart).count() +
                          std::chrono::duration<double, std::milli>(searchEnd - searchStart).count();
    double memoryUsage = initialMemory / 1024.0;  // KB
    
    addResult(BenchmarkResult("Hash Search", "searching", data.size(), executionTime, memoryUsage, "queries: " + std::to_string(queries.size())));
}

void Benchmark::exportToCSV(const std::string& filename) {
    std::ofstream file(filename);
    
    // Write header
    file << "Algorithm,Type,DataSize,ExecutionTime(ms),MemoryUsage(KB),Distribution\n";
    
    // Write results
    for (const auto& result : results) {
        file << result.algorithm << ","
             << result.type << ","
             << result.dataSize << ","
             << std::fixed << std::setprecision(6) << result.executionTime << ","
             << std::fixed << std::setprecision(2) << result.memoryUsage << ","
             << result.distribution << "\n";
    }
    
    file.close();
    std::cout << "Results exported to: " << filename << std::endl;
}
