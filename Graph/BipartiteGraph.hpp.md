---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Basic/Type.hpp
    title: Basic/Type.hpp
  - icon: ':heavy_check_mark:'
    path: Graph/Graph.hpp
    title: Graph
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: Graph/BipartiteMatching.hpp
    title: Bipartite Matching
  - icon: ':heavy_check_mark:'
    path: Graph/KuhnMunkres.hpp
    title: Kuhn-Munkres (weighted bipartite matching)
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/aoj/GRL_7_A_bipartite_matching.test.cpp
    title: test/aoj/GRL_7_A_bipartite_matching.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/graph/assignment.test.cpp
    title: test/library_checker/graph/assignment.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/graph/bipartitematching.test.cpp
    title: test/library_checker/graph/bipartitematching.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Graph/BipartiteGraph.hpp\"\n\n#line 2 \"Graph/Graph.hpp\"\
    \n\n#line 2 \"Basic/Type.hpp\"\n\nstruct Empty {};\n#line 4 \"Graph/Graph.hpp\"\
    \n\ntemplate<typename EdgeWeight = void>\nstruct GraphEdge {\n    static constexpr\
    \ bool has_edge_weight = !std::is_void_v<EdgeWeight>;\n    int from, to;\n   \
    \ [[no_unique_address]] std::conditional_t<has_edge_weight, EdgeWeight, Empty>\
    \ weight;\n    GraphEdge() {}\n    GraphEdge(int u, int v): from(u), to(v) {}\n\
    \    GraphEdge(int u, int v, const auto &w) requires has_edge_weight : from(u),\
    \ to(v), weight(w) {}\n    GraphEdge reversed() const {\n        GraphEdge res\
    \ = *this;\n        std::swap(res.from, res.to);\n        return res;\n    }\n\
    \    template<std::size_t I>\n    decltype(auto) get() const {\n        if constexpr\
    \ (I == 0) return from;\n        else if constexpr (I == 1) return to;\n     \
    \   else return weight;\n    }\n    friend std::ostream &operator<<(std::ostream\
    \ &o, const GraphEdge &e) {\n        if constexpr (has_edge_weight) return o <<\
    \ '(' << e.from << ',' << e.to << ',' << e.weight << ')';\n        else return\
    \ o << '(' << e.from << ',' << e.to << ')';\n    }\n};\n\nnamespace std { // for\
    \ structured binding only\n    template<typename EW>\n    struct tuple_size<GraphEdge<EW>>\
    \ \n        : integral_constant<size_t, GraphEdge<EW>::has_edge_weight ? 3 : 2>\
    \ {};\n\n    template<size_t I, typename EW>\n    struct tuple_element<I, GraphEdge<EW>>\
    \ {\n        using type = conditional_t<I == 2, EW, int>;\n    };\n}\n\ntemplate<bool\
    \ directed = true, typename EdgeWeight = void>\nstruct Graph {\n    static constexpr\
    \ bool has_edge_weight = !std::is_void_v<EdgeWeight>;\n    using Edge = GraphEdge<EdgeWeight>;\n\
    \n    std::vector<std::vector<std::pair<int, int>>> g;\n    std::vector<Edge>\
    \ edges;\n    Graph(int _n = 0): g(_n) {}\n    int n() const { return g.size();\
    \ }\n    int m() const { return edges.size(); }\n    int opposite(int u, int eid)\
    \ const { return edges[eid].from ^ edges[eid].to ^ u; }\n\n    const Edge &get_edge(int\
    \ eid) const { return edges[eid]; }\n\n    // returns the edge id\n    int add_edge(int\
    \ from, int to) {\n        g[from].emplace_back(to, edges.size());\n        if\
    \ constexpr (!directed) g[to].emplace_back(from, edges.size());\n        edges.emplace_back(from,\
    \ to);\n        return m() - 1;\n    }\n    int add_edge(int from, int to, const\
    \ auto &w) requires (has_edge_weight) {\n        g[from].emplace_back(to, edges.size());\n\
    \        if constexpr (!directed) g[to].emplace_back(from, edges.size());\n  \
    \      edges.emplace_back(from, to, w);\n        return m() - 1;\n    }\n    int\
    \ add_edge(const Edge &e) {\n        if constexpr (has_edge_weight) return add_edge(e.from,\
    \ e.to, e.weight);\n        else return add_edge(e.from, e.to);\n    }\n    void\
    \ pop_edge() {\n        g[edges.back().from].pop_back();\n        if constexpr\
    \ (!directed) g[edges.back().to].pop_back();\n        edges.pop_back();\n    }\n\
    \n    const std::vector<std::pair<int, int>> &operator[](int v) const {\n    \
    \    return g[v];\n    }\n\n    std::vector<int> in_degree() const {\n       \
    \ std::vector<int> res(n());\n        for (auto &e : edges) {\n            if\
    \ constexpr (!directed) res[e.from]++;\n            res[e.to]++;\n        }\n\
    \        return res;\n    }\n    std::vector<int> out_degree() const {\n     \
    \   std::vector<int> res(n());\n        for (auto &e : edges) {\n            if\
    \ constexpr (!directed) res[e.to]++;\n            res[e.from]++;\n        }\n\
    \        return res;\n    }\n    \n    Graph reversed() const {\n        Graph\
    \ res(n());\n        for (auto &e : edges)\n            res.add_edge(e.reversed());\n\
    \        return res;\n    }\n\n    Graph<true, EdgeWeight> oriented(const std::vector<int>\
    \ &rk) const requires (!directed) {\n        Graph<true, EdgeWeight> res(n());\n\
    \        for (auto &e : edges)\n            if (rk[e.from] < rk[e.to]) res.add_edge(e);\n\
    \            else res.add_edge(e.reversed());\n        return res;\n    }\n\n\
    \    Graph induced(const std::vector<int> &subset) const {\n        std::vector<int>\
    \ idx(n(), -1);\n        for (int cnt = 0; int i : subset) idx[i] = cnt++;\n \
    \       Graph res(std::ssize(subset));\n        for (auto e : edges) {\n     \
    \       e.from = idx[e.from], e.to = idx[e.to];\n            if (e.to == -1 ||\
    \ e.from == -1) continue;\n            res.add_edge(e);\n        }\n        return\
    \ res;\n    }\n};\n#line 4 \"Graph/BipartiteGraph.hpp\"\n\n// nl left and nr right\
    \ vertices, both 0-indexed; edges go between the two sides\ntemplate<typename\
    \ EdgeWeight = void>\nstruct BipartiteGraph {\n    static constexpr bool has_edge_weight\
    \ = !std::is_void_v<EdgeWeight>;\n    using Edge = GraphEdge<EdgeWeight>;\n  \
    \  int nl, nr;\n    // g[l]: (r, eid)\n    std::vector<std::vector<std::pair<int,\
    \ int>>> g;\n    // edges[eid]: from is the left vertex and to the right one\n\
    \    std::vector<Edge> edges;\n\n    BipartiteGraph(int _nl, int _nr): nl(_nl),\
    \ nr(_nr), g(nl) {}\n    int m() const { return std::ssize(edges); }\n    // returns\
    \ the edge id\n    int add_edge(int l, int r) {\n        g[l].emplace_back(r,\
    \ m());\n        edges.emplace_back(l, r);\n        return m() - 1;\n    }\n \
    \   int add_edge(int l, int r, const auto &w) requires (has_edge_weight) {\n \
    \       g[l].emplace_back(r, m());\n        edges.emplace_back(l, r, w);\n   \
    \     return m() - 1;\n    }\n\n    // right vertex r becomes nl + r, edge ids\
    \ are kept\n    Graph<false, EdgeWeight> to_graph() const {\n        Graph<false,\
    \ EdgeWeight> res(nl + nr);\n        for (auto e : edges) e.to += nl, res.add_edge(e);\n\
    \        return res;\n    }\n};\n\n// vertex v of the original graph becomes index[v]\
    \ on the right if right[v], on the left otherwise\ntemplate<typename EW>\nstruct\
    \ Bipartition {\n    BipartiteGraph<EW> g;\n    std::vector<bool> right;\n   \
    \ std::vector<int> index;\n};\n\n// by 2-coloring, nullopt if g is not bipartite;\
    \ edge ids and weights are kept\ntemplate<typename EW>\nstd::optional<Bipartition<EW>>\
    \ bipartition(const Graph<false, EW> &g) {\n    int n = g.n();\n    std::vector<int>\
    \ color(n, -1);\n    for (int s = 0; s < n; s++) {\n        if (color[s] != -1)\
    \ continue;\n        std::vector<int> q{s};\n        color[s] = 0;\n        for\
    \ (int i = 0; i < std::ssize(q); i++)\n            for (auto [u, eid] : g[q[i]])\
    \ {\n                if (color[u] == color[q[i]]) return std::nullopt;\n     \
    \           if (color[u] == -1) color[u] = !color[q[i]], q.push_back(u);\n   \
    \         }\n    }\n    std::vector<bool> right(n);\n    std::vector<int> index(n),\
    \ cnt(2);\n    for (int v = 0; v < n; v++) right[v] = color[v], index[v] = cnt[color[v]]++;\n\
    \    BipartiteGraph<EW> res(cnt[0], cnt[1]);\n    for (auto e : g.edges) {\n \
    \       if (right[e.from]) std::swap(e.from, e.to);\n        e.from = index[e.from],\
    \ e.to = index[e.to];\n        res.g[e.from].emplace_back(e.to, res.m());\n  \
    \      res.edges.push_back(e);\n    }\n    return Bipartition<EW>{std::move(res),\
    \ std::move(right), std::move(index)};\n}\n"
  code: "#pragma once\n\n#include \"Graph.hpp\"\n\n// nl left and nr right vertices,\
    \ both 0-indexed; edges go between the two sides\ntemplate<typename EdgeWeight\
    \ = void>\nstruct BipartiteGraph {\n    static constexpr bool has_edge_weight\
    \ = !std::is_void_v<EdgeWeight>;\n    using Edge = GraphEdge<EdgeWeight>;\n  \
    \  int nl, nr;\n    // g[l]: (r, eid)\n    std::vector<std::vector<std::pair<int,\
    \ int>>> g;\n    // edges[eid]: from is the left vertex and to the right one\n\
    \    std::vector<Edge> edges;\n\n    BipartiteGraph(int _nl, int _nr): nl(_nl),\
    \ nr(_nr), g(nl) {}\n    int m() const { return std::ssize(edges); }\n    // returns\
    \ the edge id\n    int add_edge(int l, int r) {\n        g[l].emplace_back(r,\
    \ m());\n        edges.emplace_back(l, r);\n        return m() - 1;\n    }\n \
    \   int add_edge(int l, int r, const auto &w) requires (has_edge_weight) {\n \
    \       g[l].emplace_back(r, m());\n        edges.emplace_back(l, r, w);\n   \
    \     return m() - 1;\n    }\n\n    // right vertex r becomes nl + r, edge ids\
    \ are kept\n    Graph<false, EdgeWeight> to_graph() const {\n        Graph<false,\
    \ EdgeWeight> res(nl + nr);\n        for (auto e : edges) e.to += nl, res.add_edge(e);\n\
    \        return res;\n    }\n};\n\n// vertex v of the original graph becomes index[v]\
    \ on the right if right[v], on the left otherwise\ntemplate<typename EW>\nstruct\
    \ Bipartition {\n    BipartiteGraph<EW> g;\n    std::vector<bool> right;\n   \
    \ std::vector<int> index;\n};\n\n// by 2-coloring, nullopt if g is not bipartite;\
    \ edge ids and weights are kept\ntemplate<typename EW>\nstd::optional<Bipartition<EW>>\
    \ bipartition(const Graph<false, EW> &g) {\n    int n = g.n();\n    std::vector<int>\
    \ color(n, -1);\n    for (int s = 0; s < n; s++) {\n        if (color[s] != -1)\
    \ continue;\n        std::vector<int> q{s};\n        color[s] = 0;\n        for\
    \ (int i = 0; i < std::ssize(q); i++)\n            for (auto [u, eid] : g[q[i]])\
    \ {\n                if (color[u] == color[q[i]]) return std::nullopt;\n     \
    \           if (color[u] == -1) color[u] = !color[q[i]], q.push_back(u);\n   \
    \         }\n    }\n    std::vector<bool> right(n);\n    std::vector<int> index(n),\
    \ cnt(2);\n    for (int v = 0; v < n; v++) right[v] = color[v], index[v] = cnt[color[v]]++;\n\
    \    BipartiteGraph<EW> res(cnt[0], cnt[1]);\n    for (auto e : g.edges) {\n \
    \       if (right[e.from]) std::swap(e.from, e.to);\n        e.from = index[e.from],\
    \ e.to = index[e.to];\n        res.g[e.from].emplace_back(e.to, res.m());\n  \
    \      res.edges.push_back(e);\n    }\n    return Bipartition<EW>{std::move(res),\
    \ std::move(right), std::move(index)};\n}\n"
  dependsOn:
  - Graph/Graph.hpp
  - Basic/Type.hpp
  isVerificationFile: false
  path: Graph/BipartiteGraph.hpp
  requiredBy:
  - Graph/KuhnMunkres.hpp
  - Graph/BipartiteMatching.hpp
  timestamp: '2026-11-28 01:00:25+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/graph/assignment.test.cpp
  - test/library_checker/graph/bipartitematching.test.cpp
  - test/aoj/GRL_7_A_bipartite_matching.test.cpp
documentation_of: Graph/BipartiteGraph.hpp
layout: document
title: Bipartite Graph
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
