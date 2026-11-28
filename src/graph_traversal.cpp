/**
 * @file graph_traversal.cpp
 * @author Sameer Ahmed Ansari (@sameerahmedansari)
 * @brief BFS Shortest Path, Kahn's Topological Sort, and Dijkstra SSSP in C++17
 *        with verification tests and std::chrono benchmarks.
 */

#include <cassert>
#include <chrono>
#include <iostream>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

namespace dsa::graph {

struct Edge {
    int to;
    int weight;
};

// 1. Breadth-First Search (Unweighted shortest path distances)
// Time: O(V + E) | Space: O(V)
std::vector<int> bfsShortestPath(int n, const std::vector<std::vector<int>>& adj, int src) {
    std::vector<int> dist(n, -1);
    std::queue<int> q;
    dist[src] = 0;
    q.push(src);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return dist;
}

// 2. Kahn's Topological Sort (returns empty if DAG has a cycle)
// Time: O(V + E) | Space: O(V)
std::vector<int> topologicalSort(int n, const std::vector<std::vector<int>>& adj) {
    std::vector<int> indeg(n, 0);
    for (int u = 0; u < n; ++u) {
        for (int v : adj[u]) ++indeg[v];
    }
    std::queue<int> q;
    for (int i = 0; i < n; ++i) {
        if (indeg[i] == 0) q.push(i);
    }
    std::vector<int> order;
    order.reserve(n);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            if (--indeg[v] == 0) q.push(v);
        }
    }
    return static_cast<int>(order.size()) == n ? order : std::vector<int>{};
}

// 3. Dijkstra's Single-Source Shortest Path (non-negative weights)
// Time: O((V + E) log V) | Space: O(V)
std::vector<long long> dijkstra(int n, const std::vector<std::vector<Edge>>& adj, int src) {
    constexpr long long INF = std::numeric_limits<long long>::max() / 4;
    std::vector<long long> dist(n, INF);
    using Node = std::pair<long long, int>;
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq;

    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        for (const auto& e : adj[u]) {
            if (dist[u] + e.weight < dist[e.to]) {
                dist[e.to] = dist[u] + e.weight;
                pq.push({dist[e.to], e.to});
            }
        }
    }
    return dist;
}

}  // namespace dsa::graph

int main() {
    using namespace dsa::graph;

    std::vector<std::vector<int>> dag{{1, 2}, {3}, {3}, {}};
    auto bfs = bfsShortestPath(4, dag, 0);
    assert((bfs == std::vector<int>{0, 1, 1, 2}));
    assert(topologicalSort(4, dag).size() == 4);

    std::vector<std::vector<Edge>> wadj(4);
    wadj[0].push_back({1, 4});
    wadj[0].push_back({2, 1});
    wadj[2].push_back({1, 2});
    wadj[1].push_back({3, 1});
    auto sp = dijkstra(4, wadj, 0);
    assert(sp[3] == 4);

    // Benchmark Dijkstra on a 50,000-node sparse graph
    constexpr int V = 50'000;
    std::vector<std::vector<Edge>> benchAdj(V);
    for (int i = 0; i + 1 < V; ++i) {
        benchAdj[i].push_back({i + 1, (i % 7) + 1});
        if (i + 5 < V) benchAdj[i].push_back({i + 5, 3});
    }

    auto t0 = std::chrono::steady_clock::now();
    auto res = dijkstra(V, benchAdj, 0);
    auto t1 = std::chrono::steady_clock::now();

    auto us = std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();
    std::cout << "[Graph Traversal] V=" << V << " dist[V-1]=" << res[V - 1] << " time=" << us << " us\n";
    return 0;
}
