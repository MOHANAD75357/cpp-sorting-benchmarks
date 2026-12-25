// Times each sort several times on the same data and reports the median.
#include <algorithm>
#include <chrono>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include "bst.h"
#include "merge_sort.h"

using Data = std::vector<int>;
const int REPEATS = 9;

Data makeData(int size, const std::string& type, std::mt19937& generator) {
    Data data(size);
    std::uniform_int_distribution<int> any(0, 1000000), small(0, 4);
    for (int i = 0; i < size; i++)
        data[i] = type == "random" ? any(generator) : type == "nearly_sorted" ? i + small(generator) : size - i;
    return data;
}

double medianMs(const Data& input, const std::function<void(Data&)>& sortFunction) {
    std::vector<double> times;
    for (int i = 0; i <= REPEATS; i++) {
        Data data = input;
        auto start = std::chrono::steady_clock::now();
        sortFunction(data);
        auto end = std::chrono::steady_clock::now();
        if (!std::is_sorted(data.begin(), data.end())) throw std::runtime_error("output is not sorted");
        if (i > 0) times.push_back(  // the first run is a warm-up
            std::chrono::duration<double, std::milli>(end - start).count());
    }
    std::sort(times.begin(), times.end());
    return times[REPEATS / 2];
}

int main() {
    std::mt19937 generator(42);
    std::ofstream csv("results.csv");
    csv << "data,size,iterative_ms,recursive_ms,tree_ms,std_sort_ms\n" << std::fixed << std::setprecision(3);
    std::cout << "Median of " << REPEATS << " runs, in milliseconds\n\n"
              << std::left << std::setw(15) << "Data" << std::right << std::setw(8) << "Size" << std::setw(11)
              << "Iterative" << std::setw(11) << "Recursive" << std::setw(11) << "Tree" << std::setw(11)
              << "std::sort" << "\n" << std::fixed << std::setprecision(2);

    for (std::string type : {"random", "nearly_sorted", "reversed"}) {
        for (int size : {10000, 100000}) {
            Data data = makeData(size, type, generator);
            double iterative = medianMs(data, [](Data& d) { iterativeMergeSort(d); });
            double recursive = medianMs(data, [](Data& d) { recursiveMergeSort(d); });
            double standard = medianMs(data, [](Data& d) { std::sort(d.begin(), d.end()); });
            // On ordered data the unbalanced tree becomes one long chain, so it is only run on random data.
            double tree = type == "random" ? medianMs(data, [](Data& d) { d = treeSort(d); }) : -1;

            csv << type << "," << size << "," << iterative << "," << recursive << ",";
            if (tree >= 0) csv << tree;
            csv << "," << standard << "\n";
            std::cout << std::left << std::setw(15) << type << std::right << std::setw(8) << size << std::setw(11)
                      << iterative << std::setw(11) << recursive << std::setw(11);
            if (tree >= 0) std::cout << tree; else std::cout << "-";
            std::cout << std::setw(11) << standard << "\n";
        }
    }
    std::cout << "\nSaved to results.csv\n";
    return 0;
}
