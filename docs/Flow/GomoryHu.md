---
title: Gomory-Hu Tree
documentation_of: ../../Flow/GomoryHu.hpp
---

```cpp
template<typename Cap>
Graph<false, Cap> gomory_hu(const Graph<false, Cap> &g);
```

* For an undirected graph, returns a tree on the same vertices such that the minimum cut between $u$ and $v$ is the minimum weight on the tree path between them. Edge $i - 1$ is $(i, p, c)$ for $i = 1, \dots, n - 1$.
* The graph may be disconnected; components are joined by edges of weight $0$.
* $n - 1$ max flows (Gusfield's algorithm).

## Examples

### Example: minimum cut queries

```cpp
int n = 4;
Graph<false, int> g(n);
g.add_edge(0, 1, 2), g.add_edge(1, 2, 2), g.add_edge(3, 1, 3), g.add_edge(3, 2, 1), g.add_edge(0, 2, 1);
auto tr = gomory_hu(g);
RootedTree t(tr);
HLD hld(t);
std::vector<int> w(n, INT_MAX); // weight of the edge to the parent, at in[v]
for (int v = 0; v < n; v++)
    if (t.par[v] != -1) w[t.in[v]] = tr.edges[t.par_edge[v]].weight;
SparseTable<int> st(n, w);
auto cut = [&](int u, int v) {
    int res = INT_MAX;
    hld.path(u, v, true, [&](int l, int r, bool) { res = std::min(res, st.query(l, r - 1).second); });
    return res;
};
```
