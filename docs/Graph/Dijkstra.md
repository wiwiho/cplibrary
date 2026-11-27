---
title: Dijkstra
documentation_of: ../../Graph/Dijkstra.hpp
---

```cpp
template<typename T, bool D, typename EW> requires std::convertible_to<EW, T>
ShortestPaths<T> dijkstra(const Graph<D, EW> &g, int s);
```

* Weights must be non-negative; `T` is the distance type.
* $O(m \log m)$ time
* Returns a [ShortestPaths](ShortestPaths.hpp.html).

## Examples

### Example: distances from vertex 1 in a 1-indexed graph

```cpp
int n, m;
std::cin >> n >> m;
Graph<false, int> g(n + 1);
for (int i = 0; i < m; i++) {
    int u, v, w;
    std::cin >> u >> v >> w;
    g.add_edge(u, v, w);
}
auto sp = dijkstra<long long>(g, 1);
for (int v = 1; v <= n; v++) std::cout << (sp.reachable[v] ? sp.dis[v] : -1) << " \n"[v == n];
```

### Example: multiple sources

Add a virtual source connected to every source with weight $0$.

```cpp
int n = 5;
Graph<true, int> g(n + 1);
int src = n;
for (int s : {0, 3}) g.add_edge(src, s, 0);
auto sp = dijkstra<long long>(g, src);
```
