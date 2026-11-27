---
title: Bipartite Graph
documentation_of: ../../Graph/BipartiteGraph.hpp
---

A bipartite graph with the two sides given explicitly, used by [BipartiteMatching](BipartiteMatching.hpp.html).

```cpp
struct BipartiteGraph {
    BipartiteGraph(int nl, int nr);
    int add_edge(int l, int r);  // returns the edge id
    Graph<false> to_graph() const;
    template<typename EW> static std::optional<Bipartition> from_graph(const Graph<false, EW> &g);
};
```

* Left vertices are $0, \dots, nl - 1$ and right vertices $0, \dots, nr - 1$, numbered separately.
* `g[l]` lists `(r, eid)` and `edges[eid]` is `(l, r)`.
* `to_graph()` returns an undirected `Graph` where right vertex $r$ becomes $nl + r$; edge ids are kept.
* `from_graph(g)` 2-colors `g` in $O(n + m)$, or returns `nullopt` if it is not bipartite. In the returned `Bipartition{g, right, index}`, vertex $v$ of the original graph is `index[v]` on the right side if `right[v]` and on the left side otherwise; edge ids are kept.

## Examples

### Example: 1-indexed input

```cpp
int nl, nr, m;
std::cin >> nl >> nr >> m;
BipartiteGraph g(nl, nr);
for (int i = 0; i < m; i++) {
    int a, b;
    std::cin >> a >> b;
    g.add_edge(a - 1, b - 1);
}
```

### Example: from a general graph

```cpp
Graph<false> h(4);
h.add_edge(0, 1), h.add_edge(1, 2), h.add_edge(2, 3);
auto res = BipartiteGraph::from_graph(h);
if (!res) std::cout << "not bipartite\n";
else {
    auto &[g, right, index] = *res;
    // vertex 2 of h is index[2] on the side right[2]
}
```
