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
    path: Graph/BipartiteGraph.hpp
    title: Bipartite Graph
  - icon: ':heavy_check_mark:'
    path: Graph/BipartiteMatching.hpp
    title: Bipartite Matching
  - icon: ':heavy_check_mark:'
    path: Graph/Graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: Graph/KuhnMunkres.hpp
    title: Kuhn-Munkres (weighted bipartite matching)
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/assignment
    links:
    - https://judge.yosupo.jp/problem/assignment
  bundledCode: "#line 1 \"test/library_checker/graph/assignment.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/assignment\"\n\n#include <cassert>\n\
    #include <bits/stdc++.h>\n#line 2 \"Flow/MCMF.hpp\"\n\n#line 2 \"Flow/FlowNetwork.hpp\"\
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
    #line 2 \"Graph/KuhnMunkres.hpp\"\n\n#line 2 \"Graph/BipartiteMatching.hpp\"\n\
    \n#line 2 \"Graph/BipartiteGraph.hpp\"\n\n#line 4 \"Graph/BipartiteGraph.hpp\"\
    \n\n// nl left and nr right vertices, both 0-indexed; edges go between the two\
    \ sides\ntemplate<typename EdgeWeight = void>\nstruct BipartiteGraph {\n    static\
    \ constexpr bool has_edge_weight = !std::is_void_v<EdgeWeight>;\n    using Edge\
    \ = GraphEdge<EdgeWeight>;\n    int nl, nr;\n    // g[l]: (r, eid)\n    std::vector<std::vector<std::pair<int,\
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
    \ std::move(right), std::move(index)};\n}\n#line 4 \"Graph/BipartiteMatching.hpp\"\
    \n\n// both algorithms continue from the current matching, so edges can be added\
    \ to g in between\n// weights of g are ignored\ntemplate<typename W>\nstruct BipartiteMatching\
    \ {\n    const BipartiteGraph<W> &g;\n    // partners, -1 if unmatched; mle[l]\
    \ is the id of the matched edge of l\n    std::vector<int> ml, mr, mle;\n    int\
    \ size = 0;\n\n    BipartiteMatching(const BipartiteGraph<W> &_g): g(_g), ml(g.nl,\
    \ -1), mr(g.nr, -1), mle(g.nl, -1),\n            vis(g.nr), dis(g.nl), it(g.nl)\
    \ {}\n    BipartiteMatching(const BipartiteGraph<W> &&) = delete;\n\n    void\
    \ reset() {\n        std::ranges::fill(ml, -1), std::ranges::fill(mr, -1), std::ranges::fill(mle,\
    \ -1);\n        size = 0;\n    }\n    bool is_matched(int eid) const { return\
    \ mle[g.edges[eid].from] == eid; }\n    // adds edge eid to the matching, its\
    \ endpoints must be unmatched\n    void match(int eid) {\n        int l = g.edges[eid].from,\
    \ r = g.edges[eid].to;\n        assert(ml[l] == -1 && mr[r] == -1);\n        ml[l]\
    \ = r, mr[r] = l, mle[l] = eid, size++;\n    }\n    // removes edge eid from the\
    \ matching, it must be matched\n    void unmatch(int eid) {\n        int l = g.edges[eid].from;\n\
    \        assert(mle[l] == eid);\n        mr[ml[l]] = -1, ml[l] = mle[l] = -1,\
    \ size--;\n    }\n    // one dfs from an unmatched l, O(V + E); returns whether\
    \ the matching grew\n    bool augment(int l) {\n        if (ml[l] != -1) return\
    \ false;\n        stamp++;\n        return dfs(l) && ++size;\n    }\n    // O(VE),\
    \ returns the size\n    int kuhn() {\n        // visited marks are shared within\
    \ a pass; repeat until a pass finds nothing\n        for (bool found = true; found;)\
    \ {\n            found = false, stamp++;\n            for (int l = 0; l < g.nl;\
    \ l++)\n                if (ml[l] == -1 && dfs(l)) size++, found = true;\n   \
    \     }\n        return size;\n    }\n    // O(E sqrt(V)), returns the size\n\
    \    int hopcroft_karp() {\n        while (bfs()) {\n            std::ranges::fill(it,\
    \ 0);\n            for (int l = 0; l < g.nl; l++)\n                if (ml[l] ==\
    \ -1 && layered_dfs(l)) size++;\n        }\n        return size;\n    }\n\n  \
    \  // left l is vertex l and right r is vertex nl + r; edge eid goes l -> r if\
    \ unmatched and\n    // r -> l if matched, so alternating paths from unmatched\
    \ left vertices are paths here\n    Graph<true> alternating_graph() const {\n\
    \        Graph<true> res(g.nl + g.nr);\n        for (int eid = 0; eid < g.m();\
    \ eid++) {\n            int l = g.edges[eid].from, r = g.edges[eid].to;\n    \
    \        if (is_matched(eid)) res.add_edge(g.nl + r, l);\n            else res.add_edge(l,\
    \ g.nl + r);\n        }\n        return res;\n    }\n    // {left, right} vertices\
    \ reachable by alternating paths from the unmatched left vertices\n    // (left\
    \ ones by even paths, right ones by odd paths); a right vertex reached is unmatched\n\
    \    // iff there is an augmenting path to it\n    std::pair<std::vector<bool>,\
    \ std::vector<bool>> alternating_reach() const {\n        std::vector<int> src;\n\
    \        for (int l = 0; l < g.nl; l++)\n            if (ml[l] == -1) src.push_back(l);\n\
    \        return reach_from(src);\n    }\n    // the same from one unmatched left\
    \ vertex s\n    std::pair<std::vector<bool>, std::vector<bool>> alternating_reach(int\
    \ s) const {\n        assert(ml[s] == -1);\n        return reach_from({s});\n\
    \    }\n    // for a maximum matching: {left, right} chosen vertices of a minimum\
    \ vertex cover (Konig)\n    std::pair<std::vector<bool>, std::vector<bool>> min_vertex_cover()\
    \ const {\n        auto [zl, zr] = alternating_reach();\n        std::vector<bool>\
    \ cl(g.nl), cr(g.nr);\n        for (int l = 0; l < g.nl; l++) cl[l] = !zl[l];\n\
    \        for (int r = 0; r < g.nr; r++) cr[r] = zr[r];\n        return {cl, cr};\n\
    \    }\n    // for a maximum matching: {left, right} chosen vertices of a maximum\
    \ independent set\n    std::pair<std::vector<bool>, std::vector<bool>> max_independent_set()\
    \ const {\n        auto [cl, cr] = min_vertex_cover();\n        cl.flip(), cr.flip();\n\
    \        return {cl, cr};\n    }\n\nprivate:\n    std::vector<int> vis, dis, it;\n\
    \    int stamp = 0;\n\n    bool dfs(int l) {\n        for (auto [r, eid] : g.g[l])\
    \ {\n            if (vis[r] == stamp) continue;\n            vis[r] = stamp;\n\
    \            if (mr[r] == -1 || dfs(mr[r])) {\n                ml[l] = r, mr[r]\
    \ = l, mle[l] = eid;\n                return true;\n            }\n        }\n\
    \        return false;\n    }\n    // layers of left vertices from the unmatched\
    \ ones, whether a free right vertex is reached\n    bool bfs() {\n        std::vector<int>\
    \ q;\n        for (int l = 0; l < g.nl; l++) {\n            dis[l] = ml[l] ==\
    \ -1 ? 0 : -1;\n            if (ml[l] == -1) q.push_back(l);\n        }\n    \
    \    bool found = false;\n        for (int i = 0; i < std::ssize(q); i++)\n  \
    \          for (auto [r, eid] : g.g[q[i]]) {\n                if (mr[r] == -1)\
    \ found = true;\n                else if (dis[mr[r]] == -1) dis[mr[r]] = dis[q[i]]\
    \ + 1, q.push_back(mr[r]);\n            }\n        return found;\n    }\n    bool\
    \ layered_dfs(int l) {\n        for (int &i = it[l]; i < std::ssize(g.g[l]); i++)\
    \ {\n            auto [r, eid] = g.g[l][i];\n            if (mr[r] == -1 || (dis[mr[r]]\
    \ == dis[l] + 1 && layered_dfs(mr[r]))) {\n                ml[l] = r, mr[r] =\
    \ l, mle[l] = eid;\n                return true;\n            }\n        }\n \
    \       dis[l] = -1;\n        return false;\n    }\n    std::pair<std::vector<bool>,\
    \ std::vector<bool>> reach_from(std::vector<int> q) const {\n        std::vector<bool>\
    \ zl(g.nl), zr(g.nr);\n        for (int l : q) zl[l] = true;\n        for (int\
    \ i = 0; i < std::ssize(q); i++)\n            for (auto [r, eid] : g.g[q[i]])\n\
    \                if (eid != mle[q[i]] && !zr[r]) {\n                    zr[r]\
    \ = true;\n                    if (mr[r] != -1 && !zl[mr[r]]) zl[mr[r]] = true,\
    \ q.push_back(mr[r]);\n                }\n        return {zl, zr};\n    }\n};\n\
    #line 4 \"Graph/KuhnMunkres.hpp\"\n\ntemplate<typename W>\nstruct WeightedMatching\
    \ {\n    W weight;\n    // partners, -1 if unmatched; mle[l] is the id of the\
    \ matched edge of l\n    std::vector<int> ml, mr, mle;\n};\n\n// maximum weight\
    \ matching, O(n^3) with n = max(nl, nr); negate the weights to minimize\n// with\
    \ perfect, every vertex of the smaller side is matched (nullopt if impossible);\n\
    // otherwise the matching may have any size, so negative edges are never used\n\
    template<typename W>\nstd::optional<WeightedMatching<W>> kuhn_munkres(const BipartiteGraph<W>\
    \ &g, bool perfect = false) {\n    int n = std::max(g.nl, g.nr);\n    // the heaviest\
    \ edge of each pair\n    std::vector<std::vector<int>> id(n, std::vector<int>(n,\
    \ -1));\n    W mx = 0;\n    for (int eid = 0; eid < g.m(); eid++) {\n        auto\
    \ &e = g.edges[eid];\n        if (id[e.from][e.to] == -1 || g.edges[id[e.from][e.to]].weight\
    \ < e.weight) id[e.from][e.to] = eid;\n        mx = std::max(mx, e.weight < 0\
    \ ? -e.weight : e.weight);\n    }\n    // a missing edge costs more than any perfect\
    \ matching without it can gain\n    W missing = 0;\n    if (perfect) {\n     \
    \   BipartiteMatching bm(g);\n        if (bm.hopcroft_karp() < std::min(g.nl,\
    \ g.nr)) return std::nullopt;\n        missing = -(W(2 * n) * mx + 1);\n    }\n\
    \    // padded to n x n, the padding is free\n    std::vector<std::vector<W>>\
    \ w(n, std::vector<W>(n, 0));\n    for (int x = 0; x < g.nl; x++)\n        for\
    \ (int y = 0; y < g.nr; y++) {\n            if (id[x][y] == -1) w[x][y] = missing;\n\
    \            else w[x][y] = perfect ? g.edges[id[x][y]].weight : std::max(W(0),\
    \ g.edges[id[x][y]].weight);\n        }\n\n    const W INF = std::numeric_limits<W>::max();\n\
    \    std::vector<W> hl(n), hr(n), slk(n);\n    std::vector<int> fl(n, -1), fr(n,\
    \ -1), pre(n), qu(n), vl(n), vr(n);\n    for (int x = 0; x < n; x++) hl[x] = *std::ranges::max_element(w[x]);\n\
    \    int ql, qr;\n    // x is reached; returns false if an augmenting path ends\
    \ at x (and applies it)\n    auto check = [&](int x) {\n        vl[x] = 1;\n \
    \       if (fl[x] != -1) {\n            vr[fl[x]] = 1, qu[qr++] = fl[x];\n   \
    \         return true;\n        }\n        while (x != -1) std::swap(x, fr[fl[x]\
    \ = pre[x]]);\n        return false;\n    };\n    auto bfs = [&](int s) {\n  \
    \      std::ranges::fill(slk, INF), std::ranges::fill(vl, 0), std::ranges::fill(vr,\
    \ 0);\n        ql = qr = 0, qu[qr++] = s, vr[s] = 1;\n        while (true) {\n\
    \            while (ql < qr)\n                for (int x = 0, y = qu[ql++]; x\
    \ < n; x++) {\n                    W d = hl[x] + hr[y] - w[x][y];\n          \
    \          if (vl[x] || slk[x] < d) continue;\n                    pre[x] = y;\n\
    \                    if (d != 0) slk[x] = d;\n                    else if (!check(x))\
    \ return;\n                }\n            W d = INF;\n            for (int x =\
    \ 0; x < n; x++)\n                if (!vl[x]) d = std::min(d, slk[x]);\n     \
    \       for (int x = 0; x < n; x++) {\n                if (vl[x]) hl[x] += d;\n\
    \                else slk[x] -= d;\n                if (vr[x]) hr[x] -= d;\n \
    \           }\n            for (int x = 0; x < n; x++)\n                if (!vl[x]\
    \ && slk[x] == 0 && !check(x)) return;\n        }\n    };\n    for (int y = 0;\
    \ y < n; y++) bfs(y);\n\n    WeightedMatching<W> res{0, std::vector<int>(g.nl,\
    \ -1), std::vector<int>(g.nr, -1), std::vector<int>(g.nl, -1)};\n    for (int\
    \ x = 0; x < g.nl; x++) {\n        int y = fl[x];\n        if (y >= g.nr || id[x][y]\
    \ == -1 || (!perfect && g.edges[id[x][y]].weight < 0)) continue;\n        res.ml[x]\
    \ = y, res.mr[y] = x, res.mle[x] = id[x][y], res.weight += g.edges[id[x][y]].weight;\n\
    \    }\n    return res;\n}\n#line 7 \"test/library_checker/graph/assignment.test.cpp\"\
    \n\nint main() {\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \n    int n;\n    std::cin >> n;\n    int s = 2 * n, t = s + 1;\n    MCMF<int,\
    \ long long> f(2 * n + 2);\n    std::vector<std::vector<int>> id(n, std::vector<int>(n));\n\
    \    BipartiteGraph<long long> g(n, n);\n    for (int i = 0; i < n; i++)\n   \
    \     for (int j = 0; j < n; j++) {\n            long long a;\n            std::cin\
    \ >> a;\n            id[i][j] = f.add_edge(i, n + j, 1, a);\n            g.add_edge(i,\
    \ j, -a);\n        }\n    for (int i = 0; i < n; i++) f.add_edge(s, i, 1, 0),\
    \ f.add_edge(n + i, t, 1, 0);\n    auto [flow, cost] = f.min_cost_flow(s, t);\n\
    \    assert(flow == n);\n    auto km = kuhn_munkres(g, true);\n    assert(km &&\
    \ -km->weight == cost);\n    std::cout << cost << \"\\n\";\n    for (int i = 0;\
    \ i < n; i++)\n        for (int j = 0; j < n; j++)\n            if (f.flow(id[i][j]))\
    \ std::cout << j << \" \\n\"[i + 1 == n];\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/assignment\"\n\n#include\
    \ <cassert>\n#include <bits/stdc++.h>\n#include \"Flow/MCMF.hpp\"\n#include \"\
    Graph/KuhnMunkres.hpp\"\n\nint main() {\n    std::ios_base::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n\n    int n;\n    std::cin >> n;\n    int s = 2 *\
    \ n, t = s + 1;\n    MCMF<int, long long> f(2 * n + 2);\n    std::vector<std::vector<int>>\
    \ id(n, std::vector<int>(n));\n    BipartiteGraph<long long> g(n, n);\n    for\
    \ (int i = 0; i < n; i++)\n        for (int j = 0; j < n; j++) {\n           \
    \ long long a;\n            std::cin >> a;\n            id[i][j] = f.add_edge(i,\
    \ n + j, 1, a);\n            g.add_edge(i, j, -a);\n        }\n    for (int i\
    \ = 0; i < n; i++) f.add_edge(s, i, 1, 0), f.add_edge(n + i, t, 1, 0);\n    auto\
    \ [flow, cost] = f.min_cost_flow(s, t);\n    assert(flow == n);\n    auto km =\
    \ kuhn_munkres(g, true);\n    assert(km && -km->weight == cost);\n    std::cout\
    \ << cost << \"\\n\";\n    for (int i = 0; i < n; i++)\n        for (int j = 0;\
    \ j < n; j++)\n            if (f.flow(id[i][j])) std::cout << j << \" \\n\"[i\
    \ + 1 == n];\n}\n"
  dependsOn:
  - Flow/MCMF.hpp
  - Flow/FlowNetwork.hpp
  - Graph/Graph.hpp
  - Basic/Type.hpp
  - Graph/KuhnMunkres.hpp
  - Graph/BipartiteMatching.hpp
  - Graph/BipartiteGraph.hpp
  isVerificationFile: true
  path: test/library_checker/graph/assignment.test.cpp
  requiredBy: []
  timestamp: '2026-11-28 01:00:29+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/library_checker/graph/assignment.test.cpp
layout: document
redirect_from:
- /verify/test/library_checker/graph/assignment.test.cpp
- /verify/test/library_checker/graph/assignment.test.cpp.html
title: test/library_checker/graph/assignment.test.cpp
---
