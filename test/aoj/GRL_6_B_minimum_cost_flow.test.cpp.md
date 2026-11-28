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
    path: Flow/MCMF.hpp
    title: Min Cost Max Flow
  - icon: ':heavy_check_mark:'
    path: Graph/Graph.hpp
    title: Graph
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/6/GRL_6_B
    links:
    - https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/6/GRL_6_B
  bundledCode: "#line 1 \"test/aoj/GRL_6_B_minimum_cost_flow.test.cpp\"\n#define PROBLEM\
    \ \"https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/6/GRL_6_B\"\n\n#include\
    \ <cassert>\n#include <bits/stdc++.h>\n#line 2 \"Flow/MCMF.hpp\"\n\n#line 2 \"\
    Flow/FlowNetwork.hpp\"\n\n#line 2 \"Graph/Graph.hpp\"\n\n#line 2 \"Basic/Type.hpp\"\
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
    \ vis[e.to] = true, q.push_back(e.to);\n    return vis;\n}\n#line 4 \"Flow/MCMF.hpp\"\
    \n\n// successive shortest paths with Dijkstra on potentials, or SPFA which is\
    \ sometimes faster\n// negative costs are allowed but the residual network must\
    \ not have negative cycles\n// edges can be added after min_cost_flow, and calling\
    \ it again continues from the current flow\ntemplate<typename Cap, typename Cost>\n\
    struct MCMF {\n    using cap_type = Cap;\n    using cost_type = Cost;\n    //\
    \ for modeling, so that a few INF edges can be added together\n    static constexpr\
    \ Cap INF = std::numeric_limits<Cap>::max() / 4;\n    struct Edge { int to, rev;\
    \ Cap cap, flow; Cost cost; };\n    int n;\n    bool use_spfa;\n    std::vector<std::vector<Edge>>\
    \ g;\n    std::vector<std::pair<int, int>> pos;\n\n    explicit MCMF(int _n, bool\
    \ _use_spfa = false): n(_n), use_spfa(_use_spfa), g(n), pot(n), dis(n),\n    \
    \        prev(n), vis(n) {}\n\n    // returns the edge id\n    int add_edge(int\
    \ u, int v, Cap cap, Cost cost) {\n        if (cap > 0 && cost + pot[u] - pot[v]\
    \ < 0) stale = true;\n        pos.emplace_back(u, std::ssize(g[u]));\n       \
    \ g[u].push_back({v, int(std::ssize(g[v])) + (u == v), cap, 0, cost});\n     \
    \   g[v].push_back({u, int(std::ssize(g[u])) - 1, 0, 0, -cost});\n        return\
    \ std::ssize(pos) - 1;\n    }\n    // removes the last added edge, its flow is\
    \ not undone\n    void pop_edge() {\n        auto [u, i] = pos.back();\n     \
    \   g[g[u][i].to].pop_back(), g[u].pop_back(), pos.pop_back();\n    }\n    Edge\
    \ &edge(int id) { return g[pos[id].first][pos[id].second]; }\n    const Edge &edge(int\
    \ id) const { return g[pos[id].first][pos[id].second]; }\n    Cap flow(int id)\
    \ const { return edge(id).flow; }\n\n    // the additional {flow, cost} from s\
    \ to t: the min cost flow of value at most limit\n    // with only_negative, stops\
    \ once the cheapest path costs >= 0, i.e. the min cost flow of any value\n   \
    \ std::pair<Cap, Cost> min_cost_flow(int s, int t, Cap limit = std::numeric_limits<Cap>::max(),\n\
    \                                       bool only_negative = false) {\n      \
    \  assert(s != t);\n        if (!use_spfa && stale) {\n            std::vector<int>\
    \ all(n);\n            std::iota(all.begin(), all.end(), 0);\n            spfa(all);\n\
    \            for (int v = 0; v < n; v++) pot[v] += dis[v];\n            stale\
    \ = false;\n        }\n        Cap flow = 0;\n        Cost cost = 0;\n       \
    \ while (flow < limit) {\n            if (use_spfa) spfa({s});\n            else\
    \ dijkstra(s, t);\n            if (!vis[t]) break;\n            Cost path = dis[t]\
    \ + pot[t] - pot[s];\n            if (only_negative && !(path < 0)) break;\n \
    \           if (!use_spfa) {\n                // keeps reduced costs non-negative,\
    \ see the atcoder library\n                for (int v = 0; v < n; v++) pot[v]\
    \ += vis[v] ? dis[v] : dis[t];\n            }\n            Cap df = limit - flow;\n\
    \            for (int v = t; v != s; v = g[v][prev[v]].to) {\n               \
    \ auto &e = g[v][prev[v]];\n                df = std::min(df, g[e.to][e.rev].cap\
    \ - g[e.to][e.rev].flow);\n            }\n            for (int v = t; v != s;\
    \ v = g[v][prev[v]].to) {\n                auto &e = g[v][prev[v]];\n        \
    \        g[e.to][e.rev].flow += df, e.flow -= df;\n            }\n           \
    \ flow += df, cost += Cost(df) * path;\n        }\n        return {flow, cost};\n\
    \    }\n\nprivate:\n    std::vector<Cost> pot, dis;\n    // prev[v]: index in\
    \ g[v] of the reverse of the edge used to reach v\n    std::vector<int> prev;\n\
    \    std::vector<bool> vis;\n    bool stale = false;\n\n    Cost reduced(int u,\
    \ const Edge &e) const { return e.cost + pot[u] - pot[e.to]; }\n    // vis[v]:\
    \ dis[v] is final (Dijkstra stops at t), the others are at least dis[t]\n    void\
    \ dijkstra(int s, int t) {\n        std::ranges::fill(vis, false);\n        std::vector<bool>\
    \ seen(n);\n        std::priority_queue<std::pair<Cost, int>, std::vector<std::pair<Cost,\
    \ int>>, std::greater<>> pq;\n        dis[s] = 0, seen[s] = true, pq.emplace(0,\
    \ s);\n        while (!pq.empty()) {\n            auto [d, u] = pq.top();\n  \
    \          pq.pop();\n            if (vis[u]) continue;\n            vis[u] =\
    \ true;\n            if (u == t) break;\n            for (auto &e : g[u]) {\n\
    \                if (e.flow == e.cap) continue;\n                Cost nd = d +\
    \ reduced(u, e);\n                if (!seen[e.to] || nd < dis[e.to])\n       \
    \             seen[e.to] = true, dis[e.to] = nd, prev[e.to] = e.rev, pq.emplace(nd,\
    \ e.to);\n            }\n        }\n    }\n    // vis[v]: reachable from the sources\n\
    \    void spfa(const std::vector<int> &src) {\n        std::ranges::fill(vis,\
    \ false);\n        std::vector<bool> inq(n);\n        std::deque<int> q;\n   \
    \     for (int v : src) dis[v] = 0, vis[v] = inq[v] = true, q.push_back(v);\n\
    \        while (!q.empty()) {\n            int u = q.front();\n            q.pop_front(),\
    \ inq[u] = false;\n            for (auto &e : g[u]) {\n                if (e.flow\
    \ == e.cap) continue;\n                Cost nd = dis[u] + reduced(u, e);\n   \
    \             if (vis[e.to] && !(nd < dis[e.to])) continue;\n                vis[e.to]\
    \ = true, dis[e.to] = nd, prev[e.to] = e.rev;\n                if (!inq[e.to])\
    \ inq[e.to] = true, q.push_back(e.to);\n            }\n        }\n    }\n};\n\
    #line 6 \"test/aoj/GRL_6_B_minimum_cost_flow.test.cpp\"\n\nint main() {\n    int\
    \ n, m, k;\n    std::cin >> n >> m >> k;\n    MCMF<int, int> dij(n), spfa(n, true);\n\
    \    for (int i = 0; i < m; i++) {\n        int u, v, c, d;\n        std::cin\
    \ >> u >> v >> c >> d;\n        dij.add_edge(u, v, c, d), spfa.add_edge(u, v,\
    \ c, d);\n    }\n    auto res = dij.min_cost_flow(0, n - 1, k);\n    assert(res\
    \ == spfa.min_cost_flow(0, n - 1, k));\n    std::cout << (res.first == k ? res.second\
    \ : -1) << \"\\n\";\n}\n"
  code: "#define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/6/GRL_6_B\"\
    \n\n#include <cassert>\n#include <bits/stdc++.h>\n#include \"Flow/MCMF.hpp\"\n\
    \nint main() {\n    int n, m, k;\n    std::cin >> n >> m >> k;\n    MCMF<int,\
    \ int> dij(n), spfa(n, true);\n    for (int i = 0; i < m; i++) {\n        int\
    \ u, v, c, d;\n        std::cin >> u >> v >> c >> d;\n        dij.add_edge(u,\
    \ v, c, d), spfa.add_edge(u, v, c, d);\n    }\n    auto res = dij.min_cost_flow(0,\
    \ n - 1, k);\n    assert(res == spfa.min_cost_flow(0, n - 1, k));\n    std::cout\
    \ << (res.first == k ? res.second : -1) << \"\\n\";\n}\n"
  dependsOn:
  - Flow/MCMF.hpp
  - Flow/FlowNetwork.hpp
  - Graph/Graph.hpp
  - Basic/Type.hpp
  isVerificationFile: true
  path: test/aoj/GRL_6_B_minimum_cost_flow.test.cpp
  requiredBy: []
  timestamp: '2026-11-28 01:00:25+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/aoj/GRL_6_B_minimum_cost_flow.test.cpp
layout: document
redirect_from:
- /verify/test/aoj/GRL_6_B_minimum_cost_flow.test.cpp
- /verify/test/aoj/GRL_6_B_minimum_cost_flow.test.cpp.html
title: test/aoj/GRL_6_B_minimum_cost_flow.test.cpp
---
