# Minimum Spanning Tree Blitz — Fastest Solver

Solution: `main.cpp` (C++17, single language repo).

## Build & run

```bash
make            # g++ -O3 -std=c++17 -march=native
./main < graph.txt
```

Input: first line `n m`, then `m` lines `u v w` (0-based endpoints).
Output: exact MST total weight, or `-1` if the graph is disconnected.

If `g++` is unavailable: `c++ -O3 -std=c++17 -o main main.cpp` also works
(drop `-march=native` if the CPU rejects it).

## Approach

- Fast input: `mmap` when stdin is a regular file, buffered `fread`
  otherwise; hand-rolled integer scanner (handles negative weights).
- Kruskal with 2-pass 16-bit radix sort for large edge counts
  (50k–15M edges), `std::sort` outside that range.
- Iterative DSU with path compression + union by size, early exit at
  `n-1` accepted edges, 64-bit total.

## Verification

- Correctness: 200 random small graphs vs a reference Kruskal, including
  negative weights, self-loops, disconnected graphs, `n=1`.
- Benchmarks (best of 3, this machine, includes process start):
  - sparse n=200k, m=2M (45 MB input): **0.245 s**
  - dense-ish n=5k, m=2M (39 MB input): **0.204 s**
  - equal weights n=100k, m=1M, w∈{1,2,3}: **0.082 s**
