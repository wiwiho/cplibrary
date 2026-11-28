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
    path: Graph/BipartiteGraph.hpp
    title: Bipartite Graph
  - icon: ':heavy_check_mark:'
    path: Graph/BipartiteMatching.hpp
    title: Bipartite Matching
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
    PROBLEM: https://judge.yosupo.jp/problem/bipartitematching
    links:
    - https://judge.yosupo.jp/problem/bipartitematching
  bundledCode: "#line 1 \"test/library_checker/graph/bipartitematching.test.cpp\"\n\
    #define PROBLEM \"https://judge.yosupo.jp/problem/bipartitematching\"\n\n#include\
    \ <cassert>\n#include <bits/stdc++.h>\n#line 2 \"Flow/Dinic.hpp\"\n\n#line 2 \"\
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
    \    }\n};\n#line 2 \"Graph/BipartiteMatching.hpp\"\n\n#line 2 \"Graph/BipartiteGraph.hpp\"\
    \n\n#line 4 \"Graph/BipartiteGraph.hpp\"\n\n// nl left and nr right vertices,\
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
    #line 7 \"test/library_checker/graph/bipartitematching.test.cpp\"\n\nint main()\
    \ {\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\n\
    \    int l, r, m;\n    std::cin >> l >> r >> m;\n    int s = l + r, t = s + 1;\n\
    \    Dinic<int> d(l + r + 2);\n    BipartiteGraph bg(l, r);\n    std::vector<int>\
    \ id(m);\n    for (int i = 0; i < m; i++) {\n        int a, b;\n        std::cin\
    \ >> a >> b;\n        id[i] = d.add_edge(a, l + b, 1);\n        bg.add_edge(a,\
    \ b);\n    }\n    BipartiteMatching bm(bg);\n    bm.hopcroft_karp();\n    for\
    \ (int i = 0; i < l; i++) d.add_edge(s, i, 1);\n    for (int i = 0; i < r; i++)\
    \ d.add_edge(l + i, t, 1);\n    int k = d.max_flow(s, t);\n    assert(k == bm.size);\n\
    \    std::cout << k << \"\\n\";\n    for (int i = 0; i < m; i++) {\n        if\
    \ (d.flow(id[i]) == 0) continue;\n        auto [u, j] = d.pos[id[i]];\n      \
    \  std::cout << u << \" \" << d.g[u][j].to - l << \"\\n\";\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/bipartitematching\"\n\n\
    #include <cassert>\n#include <bits/stdc++.h>\n#include \"Flow/Dinic.hpp\"\n#include\
    \ \"Graph/BipartiteMatching.hpp\"\n\nint main() {\n    std::ios_base::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n\n    int l, r, m;\n    std::cin >> l >> r >> m;\n\
    \    int s = l + r, t = s + 1;\n    Dinic<int> d(l + r + 2);\n    BipartiteGraph\
    \ bg(l, r);\n    std::vector<int> id(m);\n    for (int i = 0; i < m; i++) {\n\
    \        int a, b;\n        std::cin >> a >> b;\n        id[i] = d.add_edge(a,\
    \ l + b, 1);\n        bg.add_edge(a, b);\n    }\n    BipartiteMatching bm(bg);\n\
    \    bm.hopcroft_karp();\n    for (int i = 0; i < l; i++) d.add_edge(s, i, 1);\n\
    \    for (int i = 0; i < r; i++) d.add_edge(l + i, t, 1);\n    int k = d.max_flow(s,\
    \ t);\n    assert(k == bm.size);\n    std::cout << k << \"\\n\";\n    for (int\
    \ i = 0; i < m; i++) {\n        if (d.flow(id[i]) == 0) continue;\n        auto\
    \ [u, j] = d.pos[id[i]];\n        std::cout << u << \" \" << d.g[u][j].to - l\
    \ << \"\\n\";\n    }\n}\n"
  dependsOn:
  - Flow/Dinic.hpp
  - Flow/FlowNetwork.hpp
  - Graph/Graph.hpp
  - Basic/Type.hpp
  - Graph/BipartiteMatching.hpp
  - Graph/BipartiteGraph.hpp
  isVerificationFile: true
  path: test/library_checker/graph/bipartitematching.test.cpp
  requiredBy: []
  timestamp: '2026-11-28 01:00:29+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/library_checker/graph/bipartitematching.test.cpp
layout: document
redirect_from:
- /verify/test/library_checker/graph/bipartitematching.test.cpp
- /verify/test/library_checker/graph/bipartitematching.test.cpp.html
title: test/library_checker/graph/bipartitematching.test.cpp
---
