---
title: Gomory-Hu Tree
documentation_of: ../../Flow/GomoryHu.hpp
---

The Gomory-Hu tree (cut tree) of an undirected graph, which represents a minimum cut between every pair of vertices.

:::function[$n - 1$ max flows $+\ O(n^2)$]{name="gomory_hu"}

```cpp
template<typename Cap>
Graph<false, Cap> gomory_hu(const Graph<false, Cap> &g);
```

Returns a tree on the same vertices. Removing a tree edge $(u, v, c)$ leaves the two sides of a minimum cut between $u$ and $v$, whose capacity is $c$. Hence for any $u$ and $v$:

- the capacity of a minimum cut between them is the minimum weight on the tree path between them;
- removing an edge with that weight on the path gives the two sides of such a cut.

It uses Gusfield's algorithm with [Dinic](Dinic.hpp).

* `g`: an undirected [Graph](Graph/Graph.hpp) with nonnegative weights as capacities. It may be disconnected; its components are joined by edges of weight $0$.

> [!NOTE]
> Edge $i - 1$ of the result is $(i, p, c)$ for $i = 1, \dots, n - 1$, where $p$ is the parent of $i$ when the tree is rooted at $0$. $p < i$ does not hold in general, so do not process the vertices in the order of their indices as if parents came first; use the `order` of a [RootedTree](Graph/RootedTree.hpp).

:::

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
    hld.path(u, v, true, [&](int l, int r, bool) { res = std::min(res, st.query(l, r).second); });
    return res;
};
```

### Example: the sides of a minimum cut

```cpp
int n = 4, u = 0, v = 3;
Graph<false, int> g(n);
g.add_edge(0, 1, 2), g.add_edge(1, 2, 2), g.add_edge(3, 1, 3), g.add_edge(3, 2, 1), g.add_edge(0, 2, 1);
auto tr = gomory_hu(g);
RootedTree t(tr, u);
int x = v; // the lower end of the lightest edge on the path
for (int y = v; y != u; y = t.par[y])
    if (tr.edges[t.par_edge[y]].weight < tr.edges[t.par_edge[x]].weight) x = y;
std::vector<bool> side(n); // the side of v: the subtree of x
for (int y : t.order) side[y] = y == x || (y != u && side[t.par[y]]);
```
