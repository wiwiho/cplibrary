---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Basic/Type.hpp
    title: Basic/Type.hpp
  - icon: ':heavy_check_mark:'
    path: Flow/FlowNetwork.hpp
    title: Flow Network Helpers
  - icon: ':heavy_check_mark:'
    path: Graph/Graph.hpp
    title: Graph
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/library_checker/graph/min_cost_b_flow.test.cpp
    title: test/library_checker/graph/min_cost_b_flow.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Flow/MinCostCirculation.hpp\"\n\n#line 2 \"Flow/FlowNetwork.hpp\"\
    \n\n#line 2 \"Graph/Graph.hpp\"\n\n#line 2 \"Basic/Type.hpp\"\n\nstruct Empty\
    \ {};\n#line 4 \"Graph/Graph.hpp\"\n\ntemplate<typename EdgeWeight = void>\nstruct\
    \ GraphEdge {\n    static constexpr bool has_edge_weight = !std::is_void_v<EdgeWeight>;\n\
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
    \ vis[e.to] = true, q.push_back(e.to);\n    return vis;\n}\n#line 4 \"Flow/MinCostCirculation.hpp\"\
    \n\n// min cost circulation by capacity scaling, negative cycles allowed, O(V\
    \ E^2 log C)\ntemplate<std::integral Cap, typename Cost>\nstruct MinCostCirculation\
    \ {\n    using cap_type = Cap;\n    using cost_type = Cost;\n    struct Edge {\
    \ int to, rev; Cap cap, flow; Cost cost; };\n    int n;\n    std::vector<std::vector<Edge>>\
    \ g;\n    std::vector<std::pair<int, int>> pos;\n    std::vector<Cap> full; //\
    \ capacities, cap of the edges is built up bit by bit in solve\n\n    explicit\
    \ MinCostCirculation(int _n): n(_n), g(n), dis(n), prev(n), vis(n) {}\n\n    //\
    \ returns the edge id\n    int add_edge(int u, int v, Cap cap, Cost cost) {\n\
    \        pos.emplace_back(u, std::ssize(g[u]));\n        g[u].push_back({v, int(std::ssize(g[v]))\
    \ + (u == v), 0, 0, cost});\n        g[v].push_back({u, int(std::ssize(g[u]))\
    \ - 1, 0, 0, -cost});\n        full.push_back(cap);\n        return std::ssize(pos)\
    \ - 1;\n    }\n    Edge &edge(int id) { return g[pos[id].first][pos[id].second];\
    \ }\n    const Edge &edge(int id) const { return g[pos[id].first][pos[id].second];\
    \ }\n    Cap flow(int id) const { return edge(id).flow; }\n\n    // call once,\
    \ returns the min cost and the circulation is given by flow(id)\n    Cost solve()\
    \ {\n        Cap mx = 0;\n        for (Cap c : full) mx = std::max(mx, c);\n \
    \       for (int b = std::bit_width(std::make_unsigned_t<Cap>(mx)) - 1; b >= 0;\
    \ b--) {\n            for (auto &v : g)\n                for (auto &e : v) e.cap\
    \ *= 2, e.flow *= 2;\n            for (int id = 0; id < std::ssize(pos); id++)\n\
    \                if (full[id] >> b & 1) add_one(id);\n        }\n        Cost\
    \ res = 0;\n        for (int id = 0; id < std::ssize(pos); id++) res += Cost(flow(id))\
    \ * edge(id).cost;\n        return res;\n    }\n    // p with cost + p[u] - p[v]\
    \ >= 0 on every residual arc u -> v, i.e. dual of the optimum, after solve\n \
    \   std::vector<Cost> potential() {\n        std::vector<int> all(n);\n      \
    \  std::iota(all.begin(), all.end(), 0);\n        spfa(all);\n        return dis;\n\
    \    }\n\nprivate:\n    std::vector<Cost> dis;\n    // prev[v]: index in g[v]\
    \ of the reverse of the edge used to reach v\n    std::vector<int> prev;\n   \
    \ std::vector<bool> vis;\n\n    // increases the capacity of edge id by one, cancelling\
    \ the negative cycle it may create\n    void add_one(int id) {\n        auto [u,\
    \ i] = pos[id];\n        Edge &e = g[u][i];\n        if (e.flow < e.cap) return\
    \ void(e.cap++);\n        spfa({e.to});\n        if (vis[u] && dis[u] + e.cost\
    \ < 0) {\n            e.flow++, g[e.to][e.rev].flow--;\n            for (int v\
    \ = u; v != e.to; v = g[v][prev[v]].to) {\n                auto &r = g[v][prev[v]];\n\
    \                g[r.to][r.rev].flow++, r.flow--;\n            }\n        }\n\
    \        e.cap++;\n    }\n    // shortest distances on the residual network, which\
    \ has no negative cycles\n    void spfa(const std::vector<int> &src) {\n     \
    \   std::ranges::fill(vis, false);\n        std::vector<bool> inq(n);\n      \
    \  std::deque<int> q;\n        for (int v : src) dis[v] = 0, vis[v] = inq[v] =\
    \ true, q.push_back(v);\n        while (!q.empty()) {\n            int u = q.front();\n\
    \            q.pop_front(), inq[u] = false;\n            for (auto &e : g[u])\
    \ {\n                if (e.flow == e.cap) continue;\n                Cost nd =\
    \ dis[u] + e.cost;\n                if (vis[e.to] && !(nd < dis[e.to])) continue;\n\
    \                vis[e.to] = true, dis[e.to] = nd, prev[e.to] = e.rev;\n     \
    \           if (!inq[e.to]) inq[e.to] = true, q.push_back(e.to);\n           \
    \ }\n        }\n    }\n};\n"
  code: "#pragma once\n\n#include \"FlowNetwork.hpp\"\n\n// min cost circulation by\
    \ capacity scaling, negative cycles allowed, O(V E^2 log C)\ntemplate<std::integral\
    \ Cap, typename Cost>\nstruct MinCostCirculation {\n    using cap_type = Cap;\n\
    \    using cost_type = Cost;\n    struct Edge { int to, rev; Cap cap, flow; Cost\
    \ cost; };\n    int n;\n    std::vector<std::vector<Edge>> g;\n    std::vector<std::pair<int,\
    \ int>> pos;\n    std::vector<Cap> full; // capacities, cap of the edges is built\
    \ up bit by bit in solve\n\n    explicit MinCostCirculation(int _n): n(_n), g(n),\
    \ dis(n), prev(n), vis(n) {}\n\n    // returns the edge id\n    int add_edge(int\
    \ u, int v, Cap cap, Cost cost) {\n        pos.emplace_back(u, std::ssize(g[u]));\n\
    \        g[u].push_back({v, int(std::ssize(g[v])) + (u == v), 0, 0, cost});\n\
    \        g[v].push_back({u, int(std::ssize(g[u])) - 1, 0, 0, -cost});\n      \
    \  full.push_back(cap);\n        return std::ssize(pos) - 1;\n    }\n    Edge\
    \ &edge(int id) { return g[pos[id].first][pos[id].second]; }\n    const Edge &edge(int\
    \ id) const { return g[pos[id].first][pos[id].second]; }\n    Cap flow(int id)\
    \ const { return edge(id).flow; }\n\n    // call once, returns the min cost and\
    \ the circulation is given by flow(id)\n    Cost solve() {\n        Cap mx = 0;\n\
    \        for (Cap c : full) mx = std::max(mx, c);\n        for (int b = std::bit_width(std::make_unsigned_t<Cap>(mx))\
    \ - 1; b >= 0; b--) {\n            for (auto &v : g)\n                for (auto\
    \ &e : v) e.cap *= 2, e.flow *= 2;\n            for (int id = 0; id < std::ssize(pos);\
    \ id++)\n                if (full[id] >> b & 1) add_one(id);\n        }\n    \
    \    Cost res = 0;\n        for (int id = 0; id < std::ssize(pos); id++) res +=\
    \ Cost(flow(id)) * edge(id).cost;\n        return res;\n    }\n    // p with cost\
    \ + p[u] - p[v] >= 0 on every residual arc u -> v, i.e. dual of the optimum, after\
    \ solve\n    std::vector<Cost> potential() {\n        std::vector<int> all(n);\n\
    \        std::iota(all.begin(), all.end(), 0);\n        spfa(all);\n        return\
    \ dis;\n    }\n\nprivate:\n    std::vector<Cost> dis;\n    // prev[v]: index in\
    \ g[v] of the reverse of the edge used to reach v\n    std::vector<int> prev;\n\
    \    std::vector<bool> vis;\n\n    // increases the capacity of edge id by one,\
    \ cancelling the negative cycle it may create\n    void add_one(int id) {\n  \
    \      auto [u, i] = pos[id];\n        Edge &e = g[u][i];\n        if (e.flow\
    \ < e.cap) return void(e.cap++);\n        spfa({e.to});\n        if (vis[u] &&\
    \ dis[u] + e.cost < 0) {\n            e.flow++, g[e.to][e.rev].flow--;\n     \
    \       for (int v = u; v != e.to; v = g[v][prev[v]].to) {\n                auto\
    \ &r = g[v][prev[v]];\n                g[r.to][r.rev].flow++, r.flow--;\n    \
    \        }\n        }\n        e.cap++;\n    }\n    // shortest distances on the\
    \ residual network, which has no negative cycles\n    void spfa(const std::vector<int>\
    \ &src) {\n        std::ranges::fill(vis, false);\n        std::vector<bool> inq(n);\n\
    \        std::deque<int> q;\n        for (int v : src) dis[v] = 0, vis[v] = inq[v]\
    \ = true, q.push_back(v);\n        while (!q.empty()) {\n            int u = q.front();\n\
    \            q.pop_front(), inq[u] = false;\n            for (auto &e : g[u])\
    \ {\n                if (e.flow == e.cap) continue;\n                Cost nd =\
    \ dis[u] + e.cost;\n                if (vis[e.to] && !(nd < dis[e.to])) continue;\n\
    \                vis[e.to] = true, dis[e.to] = nd, prev[e.to] = e.rev;\n     \
    \           if (!inq[e.to]) inq[e.to] = true, q.push_back(e.to);\n           \
    \ }\n        }\n    }\n};\n"
  dependsOn:
  - Flow/FlowNetwork.hpp
  - Graph/Graph.hpp
  - Basic/Type.hpp
  isVerificationFile: false
  path: Flow/MinCostCirculation.hpp
  requiredBy: []
  timestamp: '2026-11-28 01:00:25+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/graph/min_cost_b_flow.test.cpp
documentation_of: Flow/MinCostCirculation.hpp
layout: document
title: Min Cost Circulation
---

Minimum cost circulation by capacity scaling; unlike `MCMF`, negative cycles are allowed.

```cpp
template<std::integral Cap, typename Cost>
struct MinCostCirculation;
```

* $O(V E^2 \log C)$ in theory, much faster in practice.

## Members

| Member | Description |
|---|---|
| `MinCostCirculation(int n)` | |
| `add_edge(u, v, cap, cost)` | returns the edge id |
| `solve()` | call once; returns the minimum cost, and the circulation is given by `flow(id)` |
| `potential()` | after `solve`: $p$ with $\text{cost} + p_u - p_v \ge 0$ on every residual arc $u \to v$, i.e. an optimal dual |
| `flow(id)`, `edge(id)`, `full[id]` | the flow, the edge, and the capacity of an edge |
| `g`, `pos` | see [FlowNetwork](FlowNetwork.hpp.html) (`cap` there is only valid after `solve`) |

## Examples

### Example: min cost flow with negative cycles

Force as much flow as possible from $s$ to $t$ with an edge $t \to s$ of a very negative cost; `big` must exceed the cost of any path.

```cpp
int n = 4, s = 0, t = 3;
std::vector<std::tuple<int, int, int, long long>> es{ {0, 1, 2, 1}, {1, 2, 2, -3}, {2, 1, 1, 1}, {2, 3, 1, 2} };
MinCostCirculation<int, long long> mc(n);
long long big = 1;
for (auto [u, v, cap, cost] : es) mc.add_edge(u, v, cap, cost), big += std::abs(cost);
int back = mc.add_edge(t, s, 1 << 20, -big);
long long cost = mc.solve();
int flow = mc.flow(back);
cost += big * flow; // the min cost among max flows
```
