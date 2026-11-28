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
    path: Graph/2SAT.hpp
    title: 2-SAT
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/library_checker/graph/scc.test.cpp
    title: test/library_checker/graph/scc.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/other/two_sat.test.cpp
    title: test/library_checker/other/two_sat.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Graph/SCC.hpp\"\n\n#line 2 \"Graph/Graph.hpp\"\n\n#line\
    \ 2 \"Basic/Type.hpp\"\n\nstruct Empty {};\n#line 4 \"Graph/Graph.hpp\"\n\ntemplate<typename\
    \ EdgeWeight = void>\nstruct GraphEdge {\n    static constexpr bool has_edge_weight\
    \ = !std::is_void_v<EdgeWeight>;\n    int from, to;\n    [[no_unique_address]]\
    \ std::conditional_t<has_edge_weight, EdgeWeight, Empty> weight;\n    GraphEdge()\
    \ {}\n    GraphEdge(int u, int v): from(u), to(v) {}\n    GraphEdge(int u, int\
    \ v, const auto &w) requires has_edge_weight : from(u), to(v), weight(w) {}\n\
    \    GraphEdge reversed() const {\n        GraphEdge res = *this;\n        std::swap(res.from,\
    \ res.to);\n        return res;\n    }\n    template<std::size_t I>\n    decltype(auto)\
    \ get() const {\n        if constexpr (I == 0) return from;\n        else if constexpr\
    \ (I == 1) return to;\n        else return weight;\n    }\n    friend std::ostream\
    \ &operator<<(std::ostream &o, const GraphEdge &e) {\n        if constexpr (has_edge_weight)\
    \ return o << '(' << e.from << ',' << e.to << ',' << e.weight << ')';\n      \
    \  else return o << '(' << e.from << ',' << e.to << ')';\n    }\n};\n\nnamespace\
    \ std { // for structured binding only\n    template<typename EW>\n    struct\
    \ tuple_size<GraphEdge<EW>> \n        : integral_constant<size_t, GraphEdge<EW>::has_edge_weight\
    \ ? 3 : 2> {};\n\n    template<size_t I, typename EW>\n    struct tuple_element<I,\
    \ GraphEdge<EW>> {\n        using type = conditional_t<I == 2, EW, int>;\n   \
    \ };\n}\n\ntemplate<bool directed = true, typename EdgeWeight = void>\nstruct\
    \ Graph {\n    static constexpr bool has_edge_weight = !std::is_void_v<EdgeWeight>;\n\
    \    using Edge = GraphEdge<EdgeWeight>;\n\n    std::vector<std::vector<std::pair<int,\
    \ int>>> g;\n    std::vector<Edge> edges;\n    Graph(int _n = 0): g(_n) {}\n \
    \   int n() const { return g.size(); }\n    int m() const { return edges.size();\
    \ }\n    int opposite(int u, int eid) const { return edges[eid].from ^ edges[eid].to\
    \ ^ u; }\n\n    const Edge &get_edge(int eid) const { return edges[eid]; }\n\n\
    \    // returns the edge id\n    int add_edge(int from, int to) {\n        g[from].emplace_back(to,\
    \ edges.size());\n        if constexpr (!directed) g[to].emplace_back(from, edges.size());\n\
    \        edges.emplace_back(from, to);\n        return m() - 1;\n    }\n    int\
    \ add_edge(int from, int to, const auto &w) requires (has_edge_weight) {\n   \
    \     g[from].emplace_back(to, edges.size());\n        if constexpr (!directed)\
    \ g[to].emplace_back(from, edges.size());\n        edges.emplace_back(from, to,\
    \ w);\n        return m() - 1;\n    }\n    int add_edge(const Edge &e) {\n   \
    \     if constexpr (has_edge_weight) return add_edge(e.from, e.to, e.weight);\n\
    \        else return add_edge(e.from, e.to);\n    }\n    void pop_edge() {\n \
    \       g[edges.back().from].pop_back();\n        if constexpr (!directed) g[edges.back().to].pop_back();\n\
    \        edges.pop_back();\n    }\n\n    const std::vector<std::pair<int, int>>\
    \ &operator[](int v) const {\n        return g[v];\n    }\n\n    std::vector<int>\
    \ in_degree() const {\n        std::vector<int> res(n());\n        for (auto &e\
    \ : edges) {\n            if constexpr (!directed) res[e.from]++;\n          \
    \  res[e.to]++;\n        }\n        return res;\n    }\n    std::vector<int> out_degree()\
    \ const {\n        std::vector<int> res(n());\n        for (auto &e : edges) {\n\
    \            if constexpr (!directed) res[e.to]++;\n            res[e.from]++;\n\
    \        }\n        return res;\n    }\n    \n    Graph reversed() const {\n \
    \       Graph res(n());\n        for (auto &e : edges)\n            res.add_edge(e.reversed());\n\
    \        return res;\n    }\n\n    Graph<true, EdgeWeight> oriented(const std::vector<int>\
    \ &rk) const requires (!directed) {\n        Graph<true, EdgeWeight> res(n());\n\
    \        for (auto &e : edges)\n            if (rk[e.from] < rk[e.to]) res.add_edge(e);\n\
    \            else res.add_edge(e.reversed());\n        return res;\n    }\n\n\
    \    Graph induced(const std::vector<int> &subset) const {\n        std::vector<int>\
    \ idx(n(), -1);\n        for (int cnt = 0; int i : subset) idx[i] = cnt++;\n \
    \       Graph res(std::ssize(subset));\n        for (auto e : edges) {\n     \
    \       e.from = idx[e.from], e.to = idx[e.to];\n            if (e.to == -1 ||\
    \ e.from == -1) continue;\n            res.add_edge(e);\n        }\n        return\
    \ res;\n    }\n};\n#line 4 \"Graph/SCC.hpp\"\n\nstruct SCC { // index should be\
    \ in reversed topo order\n    int n, cnt = 0;\n    std::vector<int> scc;\n   \
    \ SCC(int _n = 0): n(_n), scc(n, -1) {}\n    int &operator[](int v) {\n      \
    \  return scc[v];\n    }\n    int operator[](int v) const {\n        return scc[v];\n\
    \    }\n    std::vector<std::vector<int>> components() {\n        std::vector<std::vector<int>>\
    \ res(cnt);\n        for (int i = 0; i < n; i++)\n            res[scc[i]].emplace_back(i);\n\
    \        return res;\n    }\n};\n\ntemplate<typename EW>\nSCC tarjan_SCC(const\
    \ Graph<true, EW> &g) {\n    int n = g.n();\n    std::vector<int> in(n, -1), low(n),\
    \ stk;\n    std::vector<bool> instk(n);\n    SCC scc(n);\n    int ts = 0, cnt\
    \ = 0;\n    auto dfs1 = [&](auto self, int now) -> void {\n        stk.emplace_back(now);\
    \ instk[now] = true;\n        in[now] = low[now] = ts++;\n        for (auto [i,\
    \ _] : g[now]) {\n            if (in[i] == -1)\n                self(self, i),\
    \ low[now] = std::min(low[now], low[i]);\n            else if (instk[i] && in[i]\
    \ < in[now])\n                low[now] = std::min(low[now], in[i]);\n        }\n\
    \        if (low[now] == in[now]) {\n            for (; stk.back() != now; stk.pop_back())\n\
    \                scc[stk.back()] = cnt, instk[stk.back()] = false;\n         \
    \   scc[now] = cnt++, instk[now] = false, stk.pop_back();\n        }\n    };\n\
    \    for (int i = 0; i < n; i++)\n        if (in[i] == -1) dfs1(dfs1, i);\n  \
    \  scc.cnt = cnt;\n    return scc;\n}\n"
  code: "#pragma once\n\n#include \"Graph.hpp\"\n\nstruct SCC { // index should be\
    \ in reversed topo order\n    int n, cnt = 0;\n    std::vector<int> scc;\n   \
    \ SCC(int _n = 0): n(_n), scc(n, -1) {}\n    int &operator[](int v) {\n      \
    \  return scc[v];\n    }\n    int operator[](int v) const {\n        return scc[v];\n\
    \    }\n    std::vector<std::vector<int>> components() {\n        std::vector<std::vector<int>>\
    \ res(cnt);\n        for (int i = 0; i < n; i++)\n            res[scc[i]].emplace_back(i);\n\
    \        return res;\n    }\n};\n\ntemplate<typename EW>\nSCC tarjan_SCC(const\
    \ Graph<true, EW> &g) {\n    int n = g.n();\n    std::vector<int> in(n, -1), low(n),\
    \ stk;\n    std::vector<bool> instk(n);\n    SCC scc(n);\n    int ts = 0, cnt\
    \ = 0;\n    auto dfs1 = [&](auto self, int now) -> void {\n        stk.emplace_back(now);\
    \ instk[now] = true;\n        in[now] = low[now] = ts++;\n        for (auto [i,\
    \ _] : g[now]) {\n            if (in[i] == -1)\n                self(self, i),\
    \ low[now] = std::min(low[now], low[i]);\n            else if (instk[i] && in[i]\
    \ < in[now])\n                low[now] = std::min(low[now], in[i]);\n        }\n\
    \        if (low[now] == in[now]) {\n            for (; stk.back() != now; stk.pop_back())\n\
    \                scc[stk.back()] = cnt, instk[stk.back()] = false;\n         \
    \   scc[now] = cnt++, instk[now] = false, stk.pop_back();\n        }\n    };\n\
    \    for (int i = 0; i < n; i++)\n        if (in[i] == -1) dfs1(dfs1, i);\n  \
    \  scc.cnt = cnt;\n    return scc;\n}\n"
  dependsOn:
  - Graph/Graph.hpp
  - Basic/Type.hpp
  isVerificationFile: false
  path: Graph/SCC.hpp
  requiredBy:
  - Graph/2SAT.hpp
  timestamp: '2026-11-28 01:00:25+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/other/two_sat.test.cpp
  - test/library_checker/graph/scc.test.cpp
documentation_of: Graph/SCC.hpp
layout: document
title: Strongly Connected Components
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
