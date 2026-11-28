---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Basic/Type.hpp
    title: Basic/Type.hpp
  - icon: ':heavy_check_mark:'
    path: Graph/Graph.hpp
    title: Graph
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/luogu/P5632_stoer_wagner.test.cpp
    title: test/luogu/P5632_stoer_wagner.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Graph/StoerWagner.hpp\"\n\n#line 2 \"Graph/Graph.hpp\"\n\
    \n#line 2 \"Basic/Type.hpp\"\n\nstruct Empty {};\n#line 4 \"Graph/Graph.hpp\"\n\
    \ntemplate<typename EdgeWeight = void>\nstruct GraphEdge {\n    static constexpr\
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
    \ res;\n    }\n};\n#line 4 \"Graph/StoerWagner.hpp\"\n\n// returns the weight\
    \ and one side of a minimum cut\ntemplate<typename W>\nstd::pair<W, std::vector<bool>>\
    \ stoer_wagner(const Graph<false, W> &g) {\n    int n = g.n();\n    assert(n >=\
    \ 2);\n    std::vector<std::vector<W>> w(n, std::vector<W>(n));\n    for (auto\
    \ [u, v, x] : g.edges)\n        if (u != v) w[u][v] += x, w[v][u] += x;\n    //\
    \ group[v]: the original vertices merged into v\n    std::vector<std::vector<int>>\
    \ group(n);\n    for (int v = 0; v < n; v++) group[v] = {v};\n    std::vector<bool>\
    \ del(n), side;\n    W best{};\n    for (int phase = 0; phase < n - 1; phase++)\
    \ {\n        // maximum adjacency order, s and t are the last two\n        std::vector<W>\
    \ key(n);\n        std::vector<bool> vis(n);\n        int s = -1, t = -1;\n  \
    \      for (int i = 0; i < n - phase; i++) {\n            int cur = -1;\n    \
    \        for (int v = 0; v < n; v++)\n                if (!del[v] && !vis[v] &&\
    \ (cur == -1 || key[cur] < key[v])) cur = v;\n            vis[cur] = true, s =\
    \ t, t = cur;\n            for (int v = 0; v < n; v++)\n                if (!del[v]\
    \ && !vis[v]) key[v] += w[cur][v];\n        }\n        if (phase == 0 || key[t]\
    \ < best) {\n            best = key[t], side.assign(n, false);\n            for\
    \ (int v : group[t]) side[v] = true;\n        }\n        // merge t into s\n \
    \       group[s].insert(group[s].end(), group[t].begin(), group[t].end());\n \
    \       for (int v = 0; v < n; v++) w[s][v] = w[v][s] += w[t][v];\n        del[t]\
    \ = true;\n    }\n    return {best, side};\n}\n"
  code: "#pragma once\n\n#include \"Graph.hpp\"\n\n// returns the weight and one side\
    \ of a minimum cut\ntemplate<typename W>\nstd::pair<W, std::vector<bool>> stoer_wagner(const\
    \ Graph<false, W> &g) {\n    int n = g.n();\n    assert(n >= 2);\n    std::vector<std::vector<W>>\
    \ w(n, std::vector<W>(n));\n    for (auto [u, v, x] : g.edges)\n        if (u\
    \ != v) w[u][v] += x, w[v][u] += x;\n    // group[v]: the original vertices merged\
    \ into v\n    std::vector<std::vector<int>> group(n);\n    for (int v = 0; v <\
    \ n; v++) group[v] = {v};\n    std::vector<bool> del(n), side;\n    W best{};\n\
    \    for (int phase = 0; phase < n - 1; phase++) {\n        // maximum adjacency\
    \ order, s and t are the last two\n        std::vector<W> key(n);\n        std::vector<bool>\
    \ vis(n);\n        int s = -1, t = -1;\n        for (int i = 0; i < n - phase;\
    \ i++) {\n            int cur = -1;\n            for (int v = 0; v < n; v++)\n\
    \                if (!del[v] && !vis[v] && (cur == -1 || key[cur] < key[v])) cur\
    \ = v;\n            vis[cur] = true, s = t, t = cur;\n            for (int v =\
    \ 0; v < n; v++)\n                if (!del[v] && !vis[v]) key[v] += w[cur][v];\n\
    \        }\n        if (phase == 0 || key[t] < best) {\n            best = key[t],\
    \ side.assign(n, false);\n            for (int v : group[t]) side[v] = true;\n\
    \        }\n        // merge t into s\n        group[s].insert(group[s].end(),\
    \ group[t].begin(), group[t].end());\n        for (int v = 0; v < n; v++) w[s][v]\
    \ = w[v][s] += w[t][v];\n        del[t] = true;\n    }\n    return {best, side};\n\
    }\n"
  dependsOn:
  - Graph/Graph.hpp
  - Basic/Type.hpp
  isVerificationFile: false
  path: Graph/StoerWagner.hpp
  requiredBy: []
  timestamp: '2026-11-28 01:00:25+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/luogu/P5632_stoer_wagner.test.cpp
documentation_of: Graph/StoerWagner.hpp
layout: document
title: Stoer-Wagner
---

The global minimum cut of an undirected graph: the minimum total weight of edges whose removal disconnects the graph.

```cpp
template<typename W>
std::pair<W, std::vector<bool>> stoer_wagner(const Graph<false, W> &g);
```

* Returns the weight and one side of a minimum cut; both sides are non-empty.
* Weights must be non-negative, and $n \ge 2$. A disconnected graph has a cut of weight $0$.
* $O(n^3)$ time and $O(n^2)$ memory, independent of the number of edges.

## Examples

### Example: the minimum cut and its edges from 1-indexed input

```cpp
int n, m;
std::cin >> n >> m;
Graph<false, long long> g(n);
for (int i = 0; i < m; i++) {
    int u, v;
    long long w;
    std::cin >> u >> v >> w;
    g.add_edge(u - 1, v - 1, w);
}
auto [weight, side] = stoer_wagner(g);
std::vector<int> cut_edges;
for (int i = 0; i < g.m(); i++)
    if (side[g.edges[i].from] != side[g.edges[i].to]) cut_edges.push_back(i);
```
