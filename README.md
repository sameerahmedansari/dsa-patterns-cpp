# ⚡ C++ Data Structures & Algorithmic Patterns

> **Author:** Sameer Ahmed Ansari ([@sameerahmedansari](https://github.com/sameerahmedansari))

Comprehensive C++17 implementations of core algorithmic patterns with complexity analysis and `std::chrono` micro-benchmarks — **Built by Sameer Ahmed Ansari**.

---

## 📊 Pattern Matrix & Complexity

| Pattern | Source File | Key Algorithms | Time Complexity | Space Complexity |
|---|---|---|---|---|
| **Sliding Window** | `src/sliding_window.cpp` | Fixed-K Max Sum, Longest Unique Substring, Min Window Substring | `O(N)` | `O(K)` / `O(Σ)` |
| **Two Pointers** | `src/two_pointers.cpp` | 3Sum, Container With Most Water, Trapping Rain Water, Dutch Flag | `O(N)` – `O(N²)` | `O(1)` |
| **Binary Search** | `src/binary_search.cpp` | Lower/Upper Bound, Rotated Array Search, Binary Search on Answer | `O(log N)` – `O(N log M)` | `O(1)` |
| **Graph Traversal** | `src/graph_traversal.cpp` | BFS Shortest Path, Kahn's Topological Sort, Dijkstra SSSP | `O(V + E)` / `O((V+E) log V)` | `O(V + E)` |

---

## 🛠️ Build & Run Benchmarks

Requires any C++17-compatible compiler (`g++`, `clang++`, or MSVC):

```bash
# Compile and run Sliding Window benchmarks
g++ -std=c++17 -O2 src/sliding_window.cpp -o build_sw && ./build_sw

# Compile and run Two Pointers benchmarks
g++ -std=c++17 -O2 src/two_pointers.cpp -o build_tp && ./build_tp

# Compile and run Binary Search benchmarks
g++ -std=c++17 -O2 src/binary_search.cpp -o build_bs && ./build_bs

# Compile and run Graph Traversal benchmarks
g++ -std=c++17 -O2 src/graph_traversal.cpp -o build_gt && ./build_gt
```

---

## 📁 Repository Structure

```
dsa-patterns-cpp/
├── src/
│   ├── sliding_window.cpp    # Fixed & dynamic window patterns + benchmarks
│   ├── two_pointers.cpp      # Converging & partition pointers + benchmarks
│   ├── binary_search.cpp     # Search space reduction patterns + benchmarks
│   └── graph_traversal.cpp   # BFS, Topological Sort, Dijkstra + benchmarks
└── README.md
```

---
*Built by Sameer Ahmed Ansari*
