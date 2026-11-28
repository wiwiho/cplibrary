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
  - icon: ':warning:'
    path: Flow/BoundedFlow.hpp
    title: Flow with Lower Bounds
  - icon: ':heavy_check_mark:'
    path: Flow/Dinic.hpp
    title: Dinic
  - icon: ':heavy_check_mark:'
    path: Flow/GomoryHu.hpp
    title: Gomory-Hu Tree
  - icon: ':heavy_check_mark:'
    path: Flow/MCMF.hpp
    title: Min Cost Max Flow
  - icon: ':heavy_check_mark:'
    path: Flow/MinCostCirculation.hpp
    title: Min Cost Circulation
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/aoj/GRL_6_A_maximum_flow.test.cpp
    title: test/aoj/GRL_6_A_maximum_flow.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/aoj/GRL_6_B_minimum_cost_flow.test.cpp
    title: test/aoj/GRL_6_B_minimum_cost_flow.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/graph/assignment.test.cpp
    title: test/library_checker/graph/assignment.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/graph/bipartitematching.test.cpp
    title: test/library_checker/graph/bipartitematching.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/graph/min_cost_b_flow.test.cpp
    title: test/library_checker/graph/min_cost_b_flow.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/luogu/P4897_gomory_hu_tree.test.cpp
    title: test/luogu/P4897_gomory_hu_tree.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Flow/FlowNetwork.hpp\"\n\n#line 2 \"Graph/Graph.hpp\"\n\n\
    #line 2 \"Basic/Type.hpp\"\n\nstruct Empty {};\n#line 4 \"Graph/Graph.hpp\"\n\n\
    template<typename EdgeWeight = void>\nstruct GraphEdge {\n    static constexpr\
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
    \ res;\n    }\n};\n#line 4 \"Flow/FlowNetwork.hpp\"\n\n// Dinic, MCMF and the\
    \ like: g[u] holds edges {to, rev, cap, flow, ...}, pos[id] = (u, index in g[u])\n\
    template<typename F>\nconcept FlowNetwork = requires(const F &f) {\n    typename\
    \ F::cap_type;\n    { f.g[0][0].to } -> std::convertible_to<int>;\n    { f.g[0][0].cap\
    \ } -> std::convertible_to<typename F::cap_type>;\n    { f.g[0][0].flow } -> std::convertible_to<typename\
    \ F::cap_type>;\n    { f.pos[0] } -> std::convertible_to<std::pair<int, int>>;\n\
    };\n\n// arcs with positive residual capacity, weighted by it\ntemplate<FlowNetwork\
    \ F>\nGraph<true, typename F::cap_type> residual_graph(const F &f) {\n    Graph<true,\
    \ typename F::cap_type> res(std::ssize(f.g));\n    for (int u = 0; u < std::ssize(f.g);\
    \ u++)\n        for (auto &e : f.g[u])\n            if (e.flow < e.cap) res.add_edge(u,\
    \ e.to, e.cap - e.flow);\n    return res;\n}\n// an arc for each edge with nonzero\
    \ flow, in the direction of the flow, weighted by it\ntemplate<FlowNetwork F>\n\
    Graph<true, typename F::cap_type> flow_graph(const F &f) {\n    Graph<true, typename\
    \ F::cap_type> res(std::ssize(f.g));\n    for (auto [u, i] : f.pos) {\n      \
    \  auto &e = f.g[u][i];\n        if (e.flow > 0) res.add_edge(u, e.to, e.flow);\n\
    \        else if (e.flow < 0) res.add_edge(e.to, u, -e.flow);\n    }\n    return\
    \ res;\n}\n// vertices reachable from s in the residual network, the s side of\
    \ a min cut after a max flow\ntemplate<FlowNetwork F>\nstd::vector<bool> min_cut(const\
    \ F &f, int s) {\n    std::vector<bool> vis(std::ssize(f.g));\n    std::vector<int>\
    \ q{s};\n    vis[s] = true;\n    for (int i = 0; i < std::ssize(q); i++)\n   \
    \     for (auto &e : f.g[q[i]])\n            if (e.flow < e.cap && !vis[e.to])\
    \ vis[e.to] = true, q.push_back(e.to);\n    return vis;\n}\n"
  code: "#pragma once\n\n#include \"Graph/Graph.hpp\"\n\n// Dinic, MCMF and the like:\
    \ g[u] holds edges {to, rev, cap, flow, ...}, pos[id] = (u, index in g[u])\ntemplate<typename\
    \ F>\nconcept FlowNetwork = requires(const F &f) {\n    typename F::cap_type;\n\
    \    { f.g[0][0].to } -> std::convertible_to<int>;\n    { f.g[0][0].cap } -> std::convertible_to<typename\
    \ F::cap_type>;\n    { f.g[0][0].flow } -> std::convertible_to<typename F::cap_type>;\n\
    \    { f.pos[0] } -> std::convertible_to<std::pair<int, int>>;\n};\n\n// arcs\
    \ with positive residual capacity, weighted by it\ntemplate<FlowNetwork F>\nGraph<true,\
    \ typename F::cap_type> residual_graph(const F &f) {\n    Graph<true, typename\
    \ F::cap_type> res(std::ssize(f.g));\n    for (int u = 0; u < std::ssize(f.g);\
    \ u++)\n        for (auto &e : f.g[u])\n            if (e.flow < e.cap) res.add_edge(u,\
    \ e.to, e.cap - e.flow);\n    return res;\n}\n// an arc for each edge with nonzero\
    \ flow, in the direction of the flow, weighted by it\ntemplate<FlowNetwork F>\n\
    Graph<true, typename F::cap_type> flow_graph(const F &f) {\n    Graph<true, typename\
    \ F::cap_type> res(std::ssize(f.g));\n    for (auto [u, i] : f.pos) {\n      \
    \  auto &e = f.g[u][i];\n        if (e.flow > 0) res.add_edge(u, e.to, e.flow);\n\
    \        else if (e.flow < 0) res.add_edge(e.to, u, -e.flow);\n    }\n    return\
    \ res;\n}\n// vertices reachable from s in the residual network, the s side of\
    \ a min cut after a max flow\ntemplate<FlowNetwork F>\nstd::vector<bool> min_cut(const\
    \ F &f, int s) {\n    std::vector<bool> vis(std::ssize(f.g));\n    std::vector<int>\
    \ q{s};\n    vis[s] = true;\n    for (int i = 0; i < std::ssize(q); i++)\n   \
    \     for (auto &e : f.g[q[i]])\n            if (e.flow < e.cap && !vis[e.to])\
    \ vis[e.to] = true, q.push_back(e.to);\n    return vis;\n}\n"
  dependsOn:
  - Graph/Graph.hpp
  - Basic/Type.hpp
  isVerificationFile: false
  path: Flow/FlowNetwork.hpp
  requiredBy:
  - Flow/MinCostCirculation.hpp
  - Flow/MCMF.hpp
  - Flow/GomoryHu.hpp
  - Flow/Dinic.hpp
  - Flow/BoundedFlow.hpp
  timestamp: '2026-11-28 01:00:25+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/graph/assignment.test.cpp
  - test/library_checker/graph/bipartitematching.test.cpp
  - test/library_checker/graph/min_cost_b_flow.test.cpp
  - test/aoj/GRL_6_B_minimum_cost_flow.test.cpp
  - test/aoj/GRL_6_A_maximum_flow.test.cpp
  - test/luogu/P4897_gomory_hu_tree.test.cpp
documentation_of: Flow/FlowNetwork.hpp
layout: document
title: Flow Network Helpers
---

Functions shared by `Dinic`, `MCMF`, `MinCostCirculation`, and `BoundedFlow::f`. They all store edges as `g[u]` holding `{to, rev, cap, flow, ...}` with a reverse edge for each, and `pos[id]` = `(u, index in g[u])` for the edge with id `id`.

```cpp
template<FlowNetwork F> Graph<true, typename F::cap_type> residual_graph(const F &f);
template<FlowNetwork F> Graph<true, typename F::cap_type> flow_graph(const F &f);
template<FlowNetwork F> std::vector<bool> min_cut(const F &f, int s);
```

* `residual_graph`: an arc for every (forward or reverse) edge with positive residual capacity, weighted by it.
* `flow_graph`: one arc for each edge with nonzero flow, in the direction of the flow, weighted by it.
* `min_cut`: the vertices reachable from $s$ in the residual network. After a max flow from $s$ to $t$, this is the $s$ side of a minimum cut.

## Examples

### Example: edges that are in every minimum cut

After a max flow, a saturated edge $u \to v$ is in every minimum cut iff $u$ is reachable from $s$ and $t$ is reachable from $v$ in the residual network; it is in some minimum cut iff $u$ and $v$ are in different SCCs of the residual network.

```cpp
Dinic<int> d(4);
std::vector<int> id{d.add_edge(0, 1, 1), d.add_edge(1, 3, 2), d.add_edge(0, 2, 2), d.add_edge(2, 3, 1)};
d.max_flow(0, 3);
auto rg = residual_graph(d);
SCC scc = tarjan_SCC(rg);
auto from_s = min_cut(d, 0);
auto to_t = bfs(rg.reversed(), 3);
for (int i : id) {
    auto [u, j] = d.pos[i];
    int v = d.g[u][j].to;
    bool saturated = d.flow(i) == d.g[u][j].cap;
    bool in_some = saturated && scc[u] != scc[v];
    bool in_every = saturated && from_s[u] && to_t.reachable[v];
}
```

### Example: decomposing a flow into paths

```cpp
Dinic<int> d(3);
d.add_edge(0, 1, 2), d.add_edge(1, 2, 2);
d.max_flow(0, 2);
auto fg = flow_graph(d);
std::vector<int> rest(fg.m());
for (int e = 0; e < fg.m(); e++) rest[e] = fg.edges[e].weight;
std::vector<int> it(fg.n());
std::vector<std::vector<int>> paths; // each carries one unit
auto walk = [&](int v, auto &path) {
    path.push_back(v);
    while (v != 2) {
        while (rest[fg[v][it[v]].second] == 0) it[v]++;
        auto [to, e] = fg[v][it[v]];
        rest[e]--, v = to, path.push_back(v);
    }
};
for (int k = 0; k < 2; k++) walk(0, paths.emplace_back());
```
