---
title: Johnson
documentation_of: ../../Graph/Johnson.hpp
---

All-pairs shortest paths with negative weights, by one Bellman-Ford for potentials and $n$ runs of Dijkstra.

```cpp
template<typename T, bool D, typename EW, std::invocable<int, const ShortestPaths<T> &> F>
bool johnson(const Graph<D, EW> &g, F f);
template<typename T, bool D, typename EW>
std::optional<std::vector<std::vector<T>>> johnson_dist(const Graph<D, EW> &g, T inf);
```

* `johnson` calls `f(s, sp)` for each source $s$ in increasing order with the usual [ShortestPaths](ShortestPaths.hpp.html), whose `parent_edge` refers to the edges of `g`. Only $O(n + m)$ memory is used, so prefer it when the whole matrix is not needed. It returns `false` without calling `f` if there is a negative cycle.
* `johnson_dist` returns the distance matrix, `inf` where unreachable, or `nullopt` if there is a negative cycle.
* $O(nm \log m)$ time
* There is no information about $-\infty$ distances; run `bellman_ford` from each source for that.

## Examples

### Example: the sum of all distances without storing the matrix

```cpp
Graph<true, int> g(3);
g.add_edge(0, 1, 2), g.add_edge(1, 2, -1), g.add_edge(2, 0, 3);
long long sum = 0;
bool ok = johnson<long long>(g, [&](int, const ShortestPaths<long long> &sp) {
    for (int v = 0; v < g.n(); v++) if (sp.reachable[v]) sum += sp.dis[v];
});
```
