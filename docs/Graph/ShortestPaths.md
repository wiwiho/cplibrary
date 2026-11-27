---
title: Shortest Paths (result)
documentation_of: ../../Graph/ShortestPaths.hpp
---

The result shared by the single-source shortest path algorithms `dijkstra`, `bfs`, `zero_one_bfs` and `bellman_ford`.

```cpp
template<typename T>
struct ShortestPaths;
```

| Member | Description |
|---|---|
| `reachable[v]` | whether $v$ is reachable from the source |
| `dis[v]` | the distance, meaningful only if `reachable[v]` and not `neg_inf[v]` |
| `parent[v]`, `parent_edge[v]` | the previous vertex and the edge id on a shortest path; $-1$ for the source, unreachable vertices and `neg_inf` vertices |
| `neg_inf[v]` | the distance is $-\infty$ because a negative cycle reaches $v$; set only by `bellman_ford` |
| `relax(v, d, from, eid)` | sets the distance of $v$ to $d$ if it is smaller (or $v$ is unreached), returns whether it changed; for writing other algorithms |
| `path(v)` | vertices from the source to $v$, $O(\text{length})$ |
| `to_tree()` | the shortest path tree as a `RootedTree`, with `par_edge` from `parent_edge` |

## Examples

### Example: restoring a shortest path

```cpp
Graph<true, int> g(3);
g.add_edge(0, 1, 2), g.add_edge(1, 2, 2), g.add_edge(0, 2, 5);
auto sp = dijkstra<long long>(g, 0);
if (sp.reachable[2]) {
    auto p = sp.path(2);                     // {0, 1, 2}
    std::vector<int> es;                     // edges on the path
    for (int v : p) if (sp.parent_edge[v] != -1) es.push_back(sp.parent_edge[v]);
}
```

### Example: working on the shortest path tree

```cpp
Graph<true, int> g(3);
g.add_edge(0, 1, 2), g.add_edge(1, 2, 2);
auto sp = dijkstra<long long>(g, 0);
RootedTree t = sp.to_tree();
// e.g. the number of vertices whose shortest path goes through 1
int cnt = t.sz[1];
```
