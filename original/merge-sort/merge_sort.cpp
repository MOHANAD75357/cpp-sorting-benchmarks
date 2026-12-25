#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>
#include <fstream>

using namespace std;
using namespace std::chrono;

// Merging function for Bottom-Up MergeSort
void merge(vector<int>& arr, int left, int mid, int right) {
    int i = left, j = mid + 1, k = 0;
    vector<int> temp(right - left + 1);
    
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j])
            temp[k++] = arr[i++];
        else
            temp[k++] = arr[j++];
    }
    
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];
    
    for (int i = left, k = 0; i <= right; ++i, ++k)
        arr[i] = temp[k];
}

// Bottom-Up Iterative MergeSort
void iterativeMergeSort(vector<int>& arr) {
    int n = arr.size();
    for (int currSize = 1; currSize < n; currSize *= 2) {
        for (int left = 0; left < n - 1; left += 2 * currSize) {
            int mid = min(left + currSize - 1, n - 1);
            int right = min(left + 2 * currSize - 1, n - 1);
            merge(arr, left, mid, right);
        }
    }
}

// Recursive MergeSort
void recursiveMergeSort(vector<int>& arr, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    recursiveMergeSort(arr, left, mid);
    recursiveMergeSort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

// Function to generate different datasets
vector<int> generateData(int size, string type) {
    vector<int> arr(size);
    if (type == "random") {
        for (int& num : arr) num = rand() % 10000;
    } else if (type == "nearly_sorted") {
        for (int i = 0; i < size; ++i) arr[i] = i + (rand() % 5);
    } else if (type == "reversed") {
        for (int i = 0; i < size; ++i) arr[i] = size - i;
    }
    return arr;
}

// Function to measure execution time and write to CSV
void measurePerformance(vector<int> sizes, string type) {
    ofstream file("execution_times_" + type + ".csv");
    file << "Input Size,Iterative MergeSort,Recursive MergeSort\n";
    
    for (int size : sizes) {
        vector<int> arr1 = generateData(size, type);
        vector<int> arr2 = arr1;
        
        auto start = high_resolution_clock::now();
        iterativeMergeSort(arr1);
        auto stop = high_resolution_clock::now();
        double iterativeTime = duration_cast<milliseconds>(stop - start).count();
        
        start = high_resolution_clock::now();
        recursiveMergeSort(arr2, 0, size - 1);
        stop = high_resolution_clock::now();
        double recursiveTime = duration_cast<milliseconds>(stop - start).count();

        file << size << "," << iterativeTime << "," << recursiveTime << "\n";
    }
    
    file.close();
}

int main() {
    srand(time(0));
    vector<int> sizes = {1000, 5000, 10000, 20000};
    
    cout << "Comparing Iterative vs Recursive MergeSort:\n";
    measurePerformance(sizes, "random");
    measurePerformance(sizes, "nearly_sorted");
    measurePerformance(sizes, "reversed");
    
    cout << "Execution times saved in CSV files.\n";
    return 0;
}
