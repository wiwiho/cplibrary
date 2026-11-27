---
title: Bellman-Ford
documentation_of: ../../Graph/BellmanFord.hpp
---

```cpp
template<typename T, bool D, typename EW> requires std::convertible_to<EW, T>
ShortestPaths<T> bellman_ford(const Graph<D, EW> &g, int s);
```

* Negative weights are allowed. Vertices reachable from a negative cycle get `neg_inf`; their `parent` is $-1$, so `to_tree()` is always a tree.
* In an undirected graph a negative edge is a negative cycle.
* $O(nm)$ time
* Returns a [ShortestPaths](ShortestPaths.hpp.html).

## Examples

### Example: distances that may be $-\infty$

```cpp
Graph<true, int> g(4);
g.add_edge(0, 1, 1), g.add_edge(1, 2, -2), g.add_edge(2, 1, 1), g.add_edge(0, 3, 4);
auto sp = bellman_ford<long long>(g, 0);
for (int v = 0; v < 4; v++) {
    if (!sp.reachable[v]) std::cout << "INF\n";
    else if (sp.neg_inf[v]) std::cout << "-INF\n";
    else std::cout << sp.dis[v] << "\n";
}
```

### Example: whether there is a negative cycle reachable from s

```cpp
Graph<true, int> g(2);
g.add_edge(0, 1, -1), g.add_edge(1, 0, 0);
auto sp = bellman_ford<long long>(g, 0);
bool neg = std::ranges::any_of(sp.neg_inf, std::identity());
```
