#pragma once

#include <vector>
#include <cstddef>

namespace Sorting {

// Quick Sort
template<typename T>
void quickSort(std::vector<T>& arr);

template<typename T>
void quickSortHelper(std::vector<T>& arr, int low, int high);

// Merge Sort
template<typename T>
void mergeSort(std::vector<T>& arr);

template<typename T>
void mergeSortHelper(std::vector<T>& arr, int left, int right);

template<typename T>
void merge(std::vector<T>& arr, int left, int mid, int right);

// Heap Sort
template<typename T>
void heapSort(std::vector<T>& arr);

template<typename T>
void heapify(std::vector<T>& arr, int n, int i);

// Helper function
template<typename T>
void swap(T& a, T& b);

} // namespace Sorting

#include "../src/sorting.cpp"
