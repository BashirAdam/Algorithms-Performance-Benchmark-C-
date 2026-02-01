#pragma once

#include <vector>
#include <unordered_set>
#include <cstddef>

namespace Searching {

// Binary Search
template<typename T>
bool binarySearch(const std::vector<T>& arr, const T& target);

template<typename T>
int binarySearchHelper(const std::vector<T>& arr, int left, int right, const T& target);

// Hash-based Search
class HashSearch {
private:
    std::unordered_set<int> hashTable;

public:
    void build(const std::vector<int>& arr);
    bool search(int target) const;
    void clear();
};

} // namespace Searching

#include "../src/searching.cpp"
