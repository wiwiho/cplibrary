---
title: Strongly Connected Components
documentation_of: ../../Graph/SCC.hpp
---

Tarjan's algorithm.

```cpp
template<typename EW> SCC tarjan_SCC(const Graph<true, EW> &g);
```

* `scc[v]` (or `scc.scc[v]`) is the component of $v$, and `scc.cnt` the number of components.
* Components are numbered in **reverse topological order**: every edge goes from a larger or equal id to a smaller or equal one.
* `scc.components()` lists the vertices of each component.
* $O(n + m)$ time, recursive.

## Examples

### Example: the condensation DAG in topological order

```cpp
Graph<true> g(4);
g.add_edge(0, 1), g.add_edge(1, 0), g.add_edge(1, 2), g.add_edge(2, 3);
SCC scc = tarjan_SCC(g);
Graph<true> dag(scc.cnt);
for (auto [u, v] : g.edges)
    if (scc[u] != scc[v]) dag.add_edge(scc[u], scc[v]);
std::vector<int> topo(scc.cnt);
std::iota(topo.rbegin(), topo.rend(), 0); // scc.cnt - 1, ..., 0
```
