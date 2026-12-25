#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include "BST.h"

// TreeSort using correct in-order traversal
template<typename T>
std::vector<T> treeSort(std::vector<T>& arr) {
    BST<T> tree;
    for (const T& val : arr) {
        tree.insert(val);
    }
    return tree.inOrderTraversal();  // Correctly sorted
}

int main() {
    const int SIZE = 10000;
    std::vector<int> data(SIZE);

    // Fill with random values
    for (int& val : data) {
        val = rand() % 10000;
    }

    // TreeSort performance
    auto treeData = data;
    auto start = std::chrono::high_resolution_clock::now();
    std::vector<int> treeSorted = treeSort(treeData);
    auto end = std::chrono::high_resolution_clock::now();
    std::cout << "TreeSort Time: "
              << std::chrono::duration<double, std::milli>(end - start).count()
              << " ms\n";

    // std::sort performance
    auto stdData = data;
    start = std::chrono::high_resolution_clock::now();
    std::sort(stdData.begin(), stdData.end());
    end = std::chrono::high_resolution_clock::now();
    std::cout << "std::sort Time: "
              << std::chrono::duration<double, std::milli>(end - start).count()
              << " ms\n";

    return 0;
}
