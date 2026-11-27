---
title: Stoer-Wagner
documentation_of: ../../Graph/StoerWagner.hpp
---

The global minimum cut of an undirected graph: the minimum total weight of edges whose removal disconnects the graph.

```cpp
template<typename W>
std::pair<W, std::vector<bool>> stoer_wagner(const Graph<false, W> &g);
```

* Returns the weight and one side of a minimum cut; both sides are non-empty.
* Weights must be non-negative, and $n \ge 2$. A disconnected graph has a cut of weight $0$.
* $O(n^3)$ time and $O(n^2)$ memory, independent of the number of edges.

## Examples

### Example: the minimum cut and its edges from 1-indexed input

```cpp
int n, m;
std::cin >> n >> m;
Graph<false, long long> g(n);
for (int i = 0; i < m; i++) {
    int u, v;
    long long w;
    std::cin >> u >> v >> w;
    g.add_edge(u - 1, v - 1, w);
}
auto [weight, side] = stoer_wagner(g);
std::vector<int> cut_edges;
for (int i = 0; i < g.m(); i++)
    if (side[g.edges[i].from] != side[g.edges[i].to]) cut_edges.push_back(i);
```
