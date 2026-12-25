#include <algorithm>
#include <iostream>
#include <random>
#include <string>
#include "bst.h"
#include "merge_sort.h"

int passed = 0, failed = 0;
void check(bool ok, const std::string& name) {
    ok ? ++passed : ++failed;
    if (!ok) std::cout << "FAILED: " << name << "\n";
}

template <typename T>
void checkSorts(const std::vector<T>& input, const std::string& name) {
    std::vector<T> expected = input, a = input, b = input;
    std::sort(expected.begin(), expected.end());
    iterativeMergeSort(a);
    recursiveMergeSort(b);
    check(a == expected, "iterative: " + name);
    check(b == expected, "recursive: " + name);
    check(treeSort(input) == expected, "tree: " + name);
}

int main() {
    checkSorts<int>({}, "empty");
    checkSorts<int>({5}, "one value");
    checkSorts<int>({3, 3, 1, 3, 1}, "duplicates");
    checkSorts<int>({-2, 7, 0, -9}, "negative numbers");
    checkSorts<std::string>({"pear", "apple", "fig"}, "words");
    std::mt19937 generator(1);
    for (int size = 2; size <= 200; size += 11) {
        std::vector<int> data(size);
        for (int& v : data) v = static_cast<int>(generator() % 100);
        checkSorts(data, "random, size " + std::to_string(size));
    }

    BST<int> tree;
    for (int v : {2, 1, 3}) tree.insert(v);
    const std::vector<int> three = {1, 2, 3};
    BST<int> copied(tree);
    copied.insert(4);
    check(tree.inOrder() == three && copied.inOrder().size() == 4, "copy is independent");
    BST<int> assigned;
    assigned.insert(9);
    assigned = tree;
    check(assigned.inOrder() == three, "copy assignment");
    assigned = *&assigned;
    check(assigned.inOrder() == three, "self assignment");
    BST<int> moved(std::move(assigned));
    check(moved.inOrder() == three && assigned.inOrder().empty(), "move constructor");
    BST<int> target;
    target = std::move(moved);
    check(target.inOrder() == three && moved.inOrder().empty(), "move assignment");

    std::cout << passed << " passed, " << failed << " failed\n";
    return failed != 0;
}
