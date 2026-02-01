#include "searching.h"

namespace Searching {

// ============= BINARY SEARCH =============
template<typename T>
bool binarySearch(const std::vector<T>& arr, const T& target) {
    if (arr.empty()) return false;
    return binarySearchHelper(arr, 0, arr.size() - 1, target) != -1;
}

template<typename T>
int binarySearchHelper(const std::vector<T>& arr, int left, int right, const T& target) {
    if (left > right) return -1;
    
    int mid = left + (right - left) / 2;
    
    if (arr[mid] == target) {
        return mid;
    } else if (arr[mid] > target) {
        return binarySearchHelper(arr, left, mid - 1, target);
    } else {
        return binarySearchHelper(arr, mid + 1, right, target);
    }
}

// ============= HASH SEARCH =============
void HashSearch::build(const std::vector<int>& arr) {
    hashTable.clear();
    for (int val : arr) {
        hashTable.insert(val);
    }
}

bool HashSearch::search(int target) const {
    return hashTable.find(target) != hashTable.end();
}

void HashSearch::clear() {
    hashTable.clear();
}

// Explicit instantiation for int
template bool binarySearch<int>(const std::vector<int>&, const int&);
template int binarySearchHelper<int>(const std::vector<int>&, int, int, const int&);

} // namespace Searching
