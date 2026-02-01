#include "sorting.h"

namespace Sorting {

// Helper: Swap function
template<typename T>
void swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// ============= QUICK SORT =============
template<typename T>
void quickSort(std::vector<T>& arr) {
    if (arr.empty()) return;
    quickSortHelper(arr, 0, arr.size() - 1);
}

template<typename T>
void quickSortHelper(std::vector<T>& arr, int low, int high) {
    if (low < high) {
        // Partition and get pivot index
        int pi = low;
        T pivot = arr[high];
        int i = low - 1;
        
        for (int j = low; j < high; j++) {
            if (arr[j] < pivot) {
                i++;
                swap(arr[i], arr[j]);
            }
        }
        swap(arr[i + 1], arr[high]);
        pi = i + 1;
        
        quickSortHelper(arr, low, pi - 1);
        quickSortHelper(arr, pi + 1, high);
    }
}

// ============= MERGE SORT =============
template<typename T>
void mergeSort(std::vector<T>& arr) {
    if (arr.empty()) return;
    mergeSortHelper(arr, 0, arr.size() - 1);
}

template<typename T>
void mergeSortHelper(std::vector<T>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        
        mergeSortHelper(arr, left, mid);
        mergeSortHelper(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

template<typename T>
void merge(std::vector<T>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    std::vector<T> leftArr(n1);
    std::vector<T> rightArr(n2);
    
    for (int i = 0; i < n1; i++)
        leftArr[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        rightArr[j] = arr[mid + 1 + j];
    
    int i = 0, j = 0, k = left;
    
    while (i < n1 && j < n2) {
        if (leftArr[i] <= rightArr[j]) {
            arr[k++] = leftArr[i++];
        } else {
            arr[k++] = rightArr[j++];
        }
    }
    
    while (i < n1) {
        arr[k++] = leftArr[i++];
    }
    
    while (j < n2) {
        arr[k++] = rightArr[j++];
    }
}

// ============= HEAP SORT =============
template<typename T>
void heapSort(std::vector<T>& arr) {
    if (arr.empty()) return;
    
    int n = arr.size();
    
    // Build max heap
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);
    
    // Extract elements from heap one by one
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

template<typename T>
void heapify(std::vector<T>& arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    
    if (left < n && arr[left] > arr[largest])
        largest = left;
    
    if (right < n && arr[right] > arr[largest])
        largest = right;
    
    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

// Explicit instantiation for int
template void quickSort<int>(std::vector<int>&);
template void quickSortHelper<int>(std::vector<int>&, int, int);
template void mergeSort<int>(std::vector<int>&);
template void mergeSortHelper<int>(std::vector<int>&, int, int);
template void merge<int>(std::vector<int>&, int, int, int);
template void heapSort<int>(std::vector<int>&);
template void heapify<int>(std::vector<int>&, int, int);
template void swap<int>(int&, int&);

} // namespace Sorting
