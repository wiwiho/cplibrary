---
title: Bipartite Graph
documentation_of: ../../Graph/BipartiteGraph.hpp
---

A bipartite graph with the two sides given explicitly, optionally weighted, used by [BipartiteMatching](BipartiteMatching.hpp.html) and [KuhnMunkres](KuhnMunkres.hpp.html).

```cpp
template<typename EdgeWeight = void>
struct BipartiteGraph {
    BipartiteGraph(int nl, int nr);
    int add_edge(int l, int r);                // returns the edge id
    int add_edge(int l, int r, const auto &w); // weighted only
    Graph<false, EdgeWeight> to_graph() const;
};
template<typename EW> std::optional<Bipartition<EW>> bipartition(const Graph<false, EW> &g);
```

* Left vertices are $0, \dots, nl - 1$ and right vertices $0, \dots, nr - 1$, numbered separately.
* `g[l]` lists `(r, eid)`. `edges[eid]` is a `GraphEdge` like in [Graph](Graph.hpp.html): `from` is the left vertex, `to` the right one, and `weight` the weight; `auto [l, r] = edges[eid]` works for unweighted graphs and `auto [l, r, w] = edges[eid]` for weighted ones.
* `to_graph()` returns an undirected `Graph` where right vertex $r$ becomes $nl + r$; edge ids and weights are kept.
* `bipartition(g)` 2-colors `g` in $O(n + m)$, or returns `nullopt` if it is not bipartite. In the returned `Bipartition{g, right, index}`, vertex $v$ of the original graph is `index[v]` on the right side if `right[v]` and on the left side otherwise; edge ids and weights are kept.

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
auto res = bipartition(h);
if (!res) std::cout << "not bipartite\n";
else {
    auto &[g, right, index] = *res;
    // vertex 2 of h is index[2] on the side right[2]
}
```
