// Two versions of merge sort: recursive (top-down) and iterative (bottom-up).
#ifndef MERGE_SORT_H
#define MERGE_SORT_H

#include <algorithm>
#include <vector>

// Merges the sorted ranges [left, mid] and [mid + 1, right].
template <typename T>
void merge(std::vector<T>& arr, int left, int mid, int right) {
    std::vector<T> temp;
    temp.reserve(right - left + 1);
    int i = left, j = mid + 1;
    while (i <= mid && j <= right) temp.push_back(arr[j] < arr[i] ? arr[j++] : arr[i++]);
    while (i <= mid) temp.push_back(arr[i++]);
    while (j <= right) temp.push_back(arr[j++]);
    std::copy(temp.begin(), temp.end(), arr.begin() + left);
}

template <typename T>
void iterativeMergeSort(std::vector<T>& arr) {
    int n = static_cast<int>(arr.size());
    for (int size = 1; size < n; size *= 2)
        for (int left = 0; left + size < n; left += 2 * size)
            merge(arr, left, left + size - 1, std::min(left + 2 * size - 1, n - 1));
}

template <typename T>
void recursiveMergeSort(std::vector<T>& arr, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    recursiveMergeSort(arr, left, mid);
    recursiveMergeSort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

template <typename T>
void recursiveMergeSort(std::vector<T>& arr) {
    recursiveMergeSort(arr, 0, static_cast<int>(arr.size()) - 1);
}

#endif
