---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Basic/Type.hpp
    title: Basic/Type.hpp
  - icon: ':heavy_check_mark:'
    path: Flow/Dinic.hpp
    title: Dinic
  - icon: ':heavy_check_mark:'
    path: Flow/FlowNetwork.hpp
    title: Flow Network Helpers
  - icon: ':heavy_check_mark:'
    path: Graph/Graph.hpp
    title: Graph
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/luogu/P4897_gomory_hu_tree.test.cpp
    title: test/luogu/P4897_gomory_hu_tree.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Flow/GomoryHu.hpp\"\n\n#line 2 \"Flow/Dinic.hpp\"\n\n#line\
    \ 2 \"Flow/FlowNetwork.hpp\"\n\n#line 2 \"Graph/Graph.hpp\"\n\n#line 2 \"Basic/Type.hpp\"\
    \n\nstruct Empty {};\n#line 4 \"Graph/Graph.hpp\"\n\ntemplate<typename EdgeWeight\
    \ = void>\nstruct GraphEdge {\n    static constexpr bool has_edge_weight = !std::is_void_v<EdgeWeight>;\n\
    \    int from, to;\n    [[no_unique_address]] std::conditional_t<has_edge_weight,\
    \ EdgeWeight, Empty> weight;\n    GraphEdge() {}\n    GraphEdge(int u, int v):\
    \ from(u), to(v) {}\n    GraphEdge(int u, int v, const auto &w) requires has_edge_weight\
    \ : from(u), to(v), weight(w) {}\n    GraphEdge reversed() const {\n        GraphEdge\
    \ res = *this;\n        std::swap(res.from, res.to);\n        return res;\n  \
    \  }\n    template<std::size_t I>\n    decltype(auto) get() const {\n        if\
    \ constexpr (I == 0) return from;\n        else if constexpr (I == 1) return to;\n\
    \        else return weight;\n    }\n    friend std::ostream &operator<<(std::ostream\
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
    \ vis[e.to] = true, q.push_back(e.to);\n    return vis;\n}\n#line 4 \"Flow/Dinic.hpp\"\
    \n\n// O(V^2 E), unit capacities: O(min(V^{2/3}, E^{1/2}) E), bipartite matching:\
    \ O(sqrt(V) E)\n// edges can be added after max_flow, and calling it again continues\
    \ from the current flow\ntemplate<typename Cap>\nstruct Dinic {\n    using cap_type\
    \ = Cap;\n    // for modeling, so that a few INF edges can be added together\n\
    \    static constexpr Cap INF = std::numeric_limits<Cap>::max() / 4;\n    struct\
    \ Edge { int to, rev; Cap cap, flow; };\n    int n;\n    std::vector<std::vector<Edge>>\
    \ g;\n    std::vector<std::pair<int, int>> pos;\n    std::vector<int> dis, it;\n\
    \n    explicit Dinic(int _n): n(_n), g(n) {}\n\n    // rcap is the capacity of\
    \ v -> u, e.g. cap for undirected edges; returns the edge id\n    int add_edge(int\
    \ u, int v, Cap cap, Cap rcap = 0) {\n        pos.emplace_back(u, std::ssize(g[u]));\n\
    \        g[u].push_back({v, int(std::ssize(g[v])) + (u == v), cap, 0});\n    \
    \    g[v].push_back({u, int(std::ssize(g[u])) - 1, rcap, 0});\n        return\
    \ std::ssize(pos) - 1;\n    }\n    // removes the last added edge, its flow is\
    \ not undone\n    void pop_edge() {\n        auto [u, i] = pos.back();\n     \
    \   g[g[u][i].to].pop_back(), g[u].pop_back(), pos.pop_back();\n    }\n    Edge\
    \ &edge(int id) { return g[pos[id].first][pos[id].second]; }\n    const Edge &edge(int\
    \ id) const { return g[pos[id].first][pos[id].second]; }\n    // negative if it\
    \ flows from v to u\n    Cap flow(int id) const { return edge(id).flow; }\n  \
    \  void reset() {\n        for (auto &v : g)\n            for (auto &e : v) e.flow\
    \ = 0;\n    }\n\n    // the additional flow from s to t, at most limit\n    Cap\
    \ max_flow(int s, int t, Cap limit = std::numeric_limits<Cap>::max()) {\n    \
    \    assert(s != t);\n        Cap res = 0;\n        while (res < limit && bfs(s,\
    \ t)) {\n            it.assign(n, 0);\n            while (res < limit) {\n   \
    \             Cap df = dfs(t, s, limit - res);\n                if (df == 0) break;\n\
    \                res += df;\n            }\n        }\n        return res;\n \
    \   }\n\nprivate:\n    bool bfs(int s, int t) {\n        dis.assign(n, -1);\n\
    \        std::vector<int> q{s};\n        dis[s] = 0;\n        for (int i = 0;\
    \ i < std::ssize(q) && dis[t] == -1; i++)\n            for (auto &e : g[q[i]])\n\
    \                if (dis[e.to] == -1 && e.flow < e.cap) dis[e.to] = dis[q[i]]\
    \ + 1, q.push_back(e.to);\n        return dis[t] != -1;\n    }\n    // from t\
    \ back to s along edges whose reverse has residual capacity\n    Cap dfs(int v,\
    \ int s, Cap up) {\n        if (v == s) return up;\n        Cap res = 0;\n   \
    \     for (int &i = it[v]; i < std::ssize(g[v]); i++) {\n            Edge &e =\
    \ g[v][i];\n            Edge &r = g[e.to][e.rev];\n            if (dis[e.to] ==\
    \ -1 || dis[v] <= dis[e.to] || r.flow == r.cap) continue;\n            Cap df\
    \ = dfs(e.to, s, std::min(up - res, r.cap - r.flow));\n            if (df == 0)\
    \ continue;\n            r.flow += df, e.flow -= df, res += df;\n            if\
    \ (res == up) return res;\n        }\n        dis[v] = -1;\n        return res;\n\
    \    }\n};\n#line 4 \"Flow/GomoryHu.hpp\"\n\n// n - 1 max flows on an undirected\
    \ graph\n// edge i - 1 of the result is (i, p, c) for i = 1 .. n - 1: the min\
    \ cut between u and v\n// is the minimum c on the tree path between them\ntemplate<typename\
    \ Cap>\nGraph<false, Cap> gomory_hu(const Graph<false, Cap> &g) {\n    int n =\
    \ g.n();\n    Dinic<Cap> d(n);\n    for (auto &e : g.edges) d.add_edge(e.from,\
    \ e.to, e.weight, e.weight);\n    std::vector<int> par(n);\n    Graph<false, Cap>\
    \ res(n);\n    for (int i = 1; i < n; i++) {\n        d.reset();\n        res.add_edge(i,\
    \ par[i], d.max_flow(i, par[i]));\n        auto cut = min_cut(d, i);\n       \
    \ for (int j = i + 1; j < n; j++)\n            if (par[j] == par[i] && cut[j])\
    \ par[j] = i;\n    }\n    return res;\n}\n"
  code: "#pragma once\n\n#include \"Dinic.hpp\"\n\n// n - 1 max flows on an undirected\
    \ graph\n// edge i - 1 of the result is (i, p, c) for i = 1 .. n - 1: the min\
    \ cut between u and v\n// is the minimum c on the tree path between them\ntemplate<typename\
    \ Cap>\nGraph<false, Cap> gomory_hu(const Graph<false, Cap> &g) {\n    int n =\
    \ g.n();\n    Dinic<Cap> d(n);\n    for (auto &e : g.edges) d.add_edge(e.from,\
    \ e.to, e.weight, e.weight);\n    std::vector<int> par(n);\n    Graph<false, Cap>\
    \ res(n);\n    for (int i = 1; i < n; i++) {\n        d.reset();\n        res.add_edge(i,\
    \ par[i], d.max_flow(i, par[i]));\n        auto cut = min_cut(d, i);\n       \
    \ for (int j = i + 1; j < n; j++)\n            if (par[j] == par[i] && cut[j])\
    \ par[j] = i;\n    }\n    return res;\n}\n"
  dependsOn:
  - Flow/Dinic.hpp
  - Flow/FlowNetwork.hpp
  - Graph/Graph.hpp
  - Basic/Type.hpp
  isVerificationFile: false
  path: Flow/GomoryHu.hpp
  requiredBy: []
  timestamp: '2026-11-28 01:00:25+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/luogu/P4897_gomory_hu_tree.test.cpp
documentation_of: Flow/GomoryHu.hpp
layout: document
title: Gomory-Hu Tree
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
    hld.path(u, v, true, [&](int l, int r, bool) { res = std::min(res, st.query(l, r).second); });
    return res;
};
```
