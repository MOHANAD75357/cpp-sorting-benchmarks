# C++ sorting benchmarks

Compares four ways to sort numbers in C++: iterative merge sort, recursive merge sort, a binary search tree sort, and the standard library's `std::sort`.

![Benchmark output](screenshot.png)

## What I found

- `std::sort` was the fastest every time.
- The two merge sorts were nearly equal. Iterative was usually a few percent ahead, too little to matter in practice.
- On 100,000 random numbers, the tree sort took about four times as long as `std::sort`.

These are medians of 9 runs on one Windows laptop with g++ 8.1. Your numbers will differ.

## Technologies

C++17 and the standard library only. You need a C++17 compiler such as g++; there is nothing else to install.

## Build and run

```
git clone https://github.com/MOHANAD75357/cpp-sorting-benchmarks.git
cd cpp-sorting-benchmarks
g++ -std=c++17 -O2 benchmark.cpp -o benchmark
g++ -std=c++17 -O2 tests.cpp -o tests
```

`benchmark` also saves its numbers to `results.csv`. `tests` runs 77 checks.

## Files

| File | What it does |
|---|---|
| `merge_sort.h` | Both merge sorts |
| `bst.h` | Binary search tree with its own copy and move operations |
| `benchmark.cpp` | Creates the data, times each sort, checks the output is sorted |
| `tests.cpp` | Tests for the sorts and the tree |
| `original/` | The code as I submitted it for a course in 2025 |

## What changed since the original

- Timing moved from whole milliseconds, which mostly showed 0, to fractions of a millisecond.
- Each sort now runs several times, after a warm-up, and the median is reported.
- The tree works with any type that supports `<`, and tests were added.

I wrote the original code for coursework at Bishop's University. I made this revision with help from an AI assistant.

## Known limitations

- The tree does not balance itself, so it is very slow on data that is already sorted. The benchmark only runs it on random data.
- Very long sorted input can also overflow the call stack when the tree is read or deleted.
