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
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: Flow/GomoryHu.hpp
    title: Gomory-Hu Tree
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/aoj/GRL_6_A_maximum_flow.test.cpp
    title: test/aoj/GRL_6_A_maximum_flow.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/graph/bipartitematching.test.cpp
    title: test/library_checker/graph/bipartitematching.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/luogu/P4897_gomory_hu_tree.test.cpp
    title: test/luogu/P4897_gomory_hu_tree.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Flow/Dinic.hpp\"\n\n#line 2 \"Flow/FlowNetwork.hpp\"\n\n\
    #line 2 \"Graph/Graph.hpp\"\n\n#line 2 \"Basic/Type.hpp\"\n\nstruct Empty {};\n\
    #line 4 \"Graph/Graph.hpp\"\n\ntemplate<typename EdgeWeight = void>\nstruct GraphEdge\
    \ {\n    static constexpr bool has_edge_weight = !std::is_void_v<EdgeWeight>;\n\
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
    \    }\n};\n"
  code: "#pragma once\n\n#include \"FlowNetwork.hpp\"\n\n// O(V^2 E), unit capacities:\
    \ O(min(V^{2/3}, E^{1/2}) E), bipartite matching: O(sqrt(V) E)\n// edges can be\
    \ added after max_flow, and calling it again continues from the current flow\n\
    template<typename Cap>\nstruct Dinic {\n    using cap_type = Cap;\n    // for\
    \ modeling, so that a few INF edges can be added together\n    static constexpr\
    \ Cap INF = std::numeric_limits<Cap>::max() / 4;\n    struct Edge { int to, rev;\
    \ Cap cap, flow; };\n    int n;\n    std::vector<std::vector<Edge>> g;\n    std::vector<std::pair<int,\
    \ int>> pos;\n    std::vector<int> dis, it;\n\n    explicit Dinic(int _n): n(_n),\
    \ g(n) {}\n\n    // rcap is the capacity of v -> u, e.g. cap for undirected edges;\
    \ returns the edge id\n    int add_edge(int u, int v, Cap cap, Cap rcap = 0) {\n\
    \        pos.emplace_back(u, std::ssize(g[u]));\n        g[u].push_back({v, int(std::ssize(g[v]))\
    \ + (u == v), cap, 0});\n        g[v].push_back({u, int(std::ssize(g[u])) - 1,\
    \ rcap, 0});\n        return std::ssize(pos) - 1;\n    }\n    // removes the last\
    \ added edge, its flow is not undone\n    void pop_edge() {\n        auto [u,\
    \ i] = pos.back();\n        g[g[u][i].to].pop_back(), g[u].pop_back(), pos.pop_back();\n\
    \    }\n    Edge &edge(int id) { return g[pos[id].first][pos[id].second]; }\n\
    \    const Edge &edge(int id) const { return g[pos[id].first][pos[id].second];\
    \ }\n    // negative if it flows from v to u\n    Cap flow(int id) const { return\
    \ edge(id).flow; }\n    void reset() {\n        for (auto &v : g)\n          \
    \  for (auto &e : v) e.flow = 0;\n    }\n\n    // the additional flow from s to\
    \ t, at most limit\n    Cap max_flow(int s, int t, Cap limit = std::numeric_limits<Cap>::max())\
    \ {\n        assert(s != t);\n        Cap res = 0;\n        while (res < limit\
    \ && bfs(s, t)) {\n            it.assign(n, 0);\n            while (res < limit)\
    \ {\n                Cap df = dfs(t, s, limit - res);\n                if (df\
    \ == 0) break;\n                res += df;\n            }\n        }\n       \
    \ return res;\n    }\n\nprivate:\n    bool bfs(int s, int t) {\n        dis.assign(n,\
    \ -1);\n        std::vector<int> q{s};\n        dis[s] = 0;\n        for (int\
    \ i = 0; i < std::ssize(q) && dis[t] == -1; i++)\n            for (auto &e : g[q[i]])\n\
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
    \    }\n};\n"
  dependsOn:
  - Flow/FlowNetwork.hpp
  - Graph/Graph.hpp
  - Basic/Type.hpp
  isVerificationFile: false
  path: Flow/Dinic.hpp
  requiredBy:
  - Flow/GomoryHu.hpp
  timestamp: '2026-11-28 01:00:25+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/graph/bipartitematching.test.cpp
  - test/aoj/GRL_6_A_maximum_flow.test.cpp
  - test/luogu/P4897_gomory_hu_tree.test.cpp
documentation_of: Flow/Dinic.hpp
layout: document
title: Dinic
---

Maximum flow.

```cpp
template<typename Cap>
struct Dinic;
```

* $O(V^2 E)$; with unit capacities $O(\min(V^{2/3}, E^{1/2}) E)$; bipartite matching $O(\sqrt{V} E)$.
* Edges can be added after `max_flow`, and calling it again continues from the current flow, so incremental problems have the right complexity.

## Members

| Member | Description |
|---|---|
| `Dinic(int n)` | |
| `INF` | `std::numeric_limits<Cap>::max() / 4`, for infinite capacities in models |
| `add_edge(u, v, cap, rcap = 0)` | adds $u \to v$ with capacity `cap` and $v \to u$ with `rcap` (`cap` for an undirected edge), returns the edge id |
| `max_flow(s, t, limit = max)` | the additional flow from $s$ to $t$, at most `limit` |
| `flow(id)` | the flow on an edge, negative if it goes from $v$ to $u$ |
| `edge(id)` | the edge `{to, rev, cap, flow}` |
| `pop_edge()` | removes the last added edge, its flow is not undone |
| `reset()` | sets all flows to $0$ |
| `g`, `pos` | see [FlowNetwork](FlowNetwork.hpp.html), which also has `min_cut`, `residual_graph` and `flow_graph` |

## Examples

### Example: bipartite matching

```cpp
int l = 3, r = 3;
std::vector<std::pair<int, int>> es{ {0, 0}, {0, 1}, {1, 0}, {2, 2} };
int s = l + r, t = s + 1;
Dinic<int> d(l + r + 2);
std::vector<int> id;
for (auto [a, b] : es) id.push_back(d.add_edge(a, l + b, 1));
for (int i = 0; i < l; i++) d.add_edge(s, i, 1);
for (int i = 0; i < r; i++) d.add_edge(l + i, t, 1);
int k = d.max_flow(s, t);
for (int i = 0; i < std::ssize(es); i++)
    if (d.flow(id[i])) std::cout << es[i].first << " " << es[i].second << "\n";
```

### Example: project selection (minimum cut)

Choosing project $i$ gains $p_i$ (possibly negative); choosing $u$ requires choosing $v$. The chosen set is the $s$ side of the minimum cut.

```cpp
int n = 3;
std::vector<long long> p{5, -3, -1};
std::vector<std::pair<int, int>> req{ {0, 1} };
int s = n, t = n + 1;
Dinic<long long> d(n + 2);
long long total = 0;
for (int i = 0; i < n; i++) {
    if (p[i] > 0) d.add_edge(s, i, p[i]), total += p[i];
    else d.add_edge(i, t, -p[i]);
}
for (auto [u, v] : req) d.add_edge(u, v, Dinic<long long>::INF);
long long best = total - d.max_flow(s, t);
auto chosen = min_cut(d, s); // chosen[i] for i < n
```

### Example: incremental flow

E.g. binary search replaced by adding edges round by round: the total work is that of one max flow.

```cpp
int n = 4, s = 0, t = 3;
Dinic<int> d(n);
int flow = 0;
for (int round = 1; round <= 3; round++) {
    d.add_edge(s, round, 1), d.add_edge(round, t, round);
    flow += d.max_flow(s, t);
}
```
