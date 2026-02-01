#pragma once

#include <string>
#include <vector>
#include <chrono>
#include <memory>

struct BenchmarkResult {
    std::string algorithm;
    std::string type;  // sorting or searching
    int dataSize;
    double executionTime;  // in milliseconds
    double memoryUsage;    // estimated in KB
    std::string distribution; // random, sorted, reverse_sorted
    
    BenchmarkResult(const std::string& alg, const std::string& t, int size,
                    double time, double memory, const std::string& dist)
        : algorithm(alg), type(t), dataSize(size), executionTime(time),
          memoryUsage(memory), distribution(dist) {}
};

class Benchmark {
private:
    std::vector<BenchmarkResult> results;
    
public:
    // Sorting benchmarks
    void benchmarkQuickSort(const std::vector<int>& data, const std::string& distribution);
    void benchmarkMergeSort(const std::vector<int>& data, const std::string& distribution);
    void benchmarkHeapSort(const std::vector<int>& data, const std::string& distribution);
    
    // Searching benchmarks
    void benchmarkBinarySearch(const std::vector<int>& data, const std::vector<int>& queries);
    void benchmarkHashSearch(const std::vector<int>& data, const std::vector<int>& queries);
    
    // Utilities
    void exportToCSV(const std::string& filename);
    const std::vector<BenchmarkResult>& getResults() const { return results; }
    
private:
    void addResult(const BenchmarkResult& result);
};

// Data generation
std::vector<int> generateRandomData(size_t size);
std::vector<int> generateSortedData(size_t size);
std::vector<int> generateReverseSortedData(size_t size);
std::vector<int> generateSearchQueries(size_t count, size_t maxValue);
