---
title: Graph
documentation_of: ../../Graph/Graph.hpp
---

An adjacency list together with an edge list. Most graph algorithms in this library take a `Graph`.

```cpp
template<bool directed = true, typename EdgeWeight = void>
struct Graph;
```

* `g[v]` is a list of `(to, eid)`, where `eid` indexes `edges`. An undirected edge appears in the lists of both endpoints with the same `eid`.
* `edges[eid]` has `from`, `to` and `weight` (only if `EdgeWeight` is not `void`), and supports structured binding.
* Vertices are $0$-indexed. For $1$-indexed input, construct with `n + 1` vertices and leave vertex $0$ unused.

## Members

| Member | Description |
|---|---|
| `Graph(int n)` | $n$ vertices, no edges |
| `n()`, `m()` | numbers of vertices and edges |
| `add_edge(u, v)`, `add_edge(u, v, w)`, `add_edge(e)` | adds an edge and returns its id, which is the previous `m()` |
| `pop_edge()` | removes the last added edge |
| `g[v]`, `operator[](v)` | neighbors of $v$ as `(to, eid)` |
| `opposite(u, eid)` | the other endpoint of edge `eid` |
| `in_degree()`, `out_degree()` | degrees; for undirected graphs both are the degree |
| `reversed()` | the graph with every edge reversed |
| `oriented(rk)` | undirected only: a directed graph with every edge from the smaller `rk` to the larger |
| `induced(subset)` | the subgraph induced by `subset`, vertex `subset[i]` becomes `i` |

## Examples

### Example: weighted undirected graph from 1-indexed input

```cpp
int n, m;
std::cin >> n >> m;
Graph<false, long long> g(n + 1);
for (int i = 0; i < m; i++) {
    int u, v;
    long long w;
    std::cin >> u >> v >> w;
    g.add_edge(u, v, w);
}
long long sum = 0;
for (auto [to, eid] : g[1]) sum += g.edges[eid].weight;
for (auto [u, v, w] : g.edges) sum += w;
```

### Example: the edge used to reach a neighbor

Edge ids let algorithms report edges instead of vertices, e.g. to skip the parent edge rather than the parent vertex when there are multiple edges.

```cpp
Graph<false> g(3);
g.add_edge(0, 1), g.add_edge(0, 1), g.add_edge(1, 2);
std::vector<int> par_edge(3, -1), vis(3);
auto dfs = [&](auto self, int v) -> void {
    vis[v] = 1;
    for (auto [u, eid] : g[v])
        if (eid != par_edge[v] && !vis[u]) par_edge[u] = eid, self(self, u);
};
dfs(dfs, 0);
```
