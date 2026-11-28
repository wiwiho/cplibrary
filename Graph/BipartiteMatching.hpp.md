---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Basic/Type.hpp
    title: Basic/Type.hpp
  - icon: ':heavy_check_mark:'
    path: Graph/BipartiteGraph.hpp
    title: Bipartite Graph
  - icon: ':heavy_check_mark:'
    path: Graph/Graph.hpp
    title: Graph
  _extendedRequiredBy:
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
  bundledCode: "#line 2 \"Graph/BipartiteMatching.hpp\"\n\n#line 2 \"Graph/BipartiteGraph.hpp\"\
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
    \ q.push_back(mr[r]);\n                }\n        return {zl, zr};\n    }\n};\n"
  code: "#pragma once\n\n#include \"BipartiteGraph.hpp\"\n\n// both algorithms continue\
    \ from the current matching, so edges can be added to g in between\n// weights\
    \ of g are ignored\ntemplate<typename W>\nstruct BipartiteMatching {\n    const\
    \ BipartiteGraph<W> &g;\n    // partners, -1 if unmatched; mle[l] is the id of\
    \ the matched edge of l\n    std::vector<int> ml, mr, mle;\n    int size = 0;\n\
    \n    BipartiteMatching(const BipartiteGraph<W> &_g): g(_g), ml(g.nl, -1), mr(g.nr,\
    \ -1), mle(g.nl, -1),\n            vis(g.nr), dis(g.nl), it(g.nl) {}\n    BipartiteMatching(const\
    \ BipartiteGraph<W> &&) = delete;\n\n    void reset() {\n        std::ranges::fill(ml,\
    \ -1), std::ranges::fill(mr, -1), std::ranges::fill(mle, -1);\n        size =\
    \ 0;\n    }\n    bool is_matched(int eid) const { return mle[g.edges[eid].from]\
    \ == eid; }\n    // adds edge eid to the matching, its endpoints must be unmatched\n\
    \    void match(int eid) {\n        int l = g.edges[eid].from, r = g.edges[eid].to;\n\
    \        assert(ml[l] == -1 && mr[r] == -1);\n        ml[l] = r, mr[r] = l, mle[l]\
    \ = eid, size++;\n    }\n    // removes edge eid from the matching, it must be\
    \ matched\n    void unmatch(int eid) {\n        int l = g.edges[eid].from;\n \
    \       assert(mle[l] == eid);\n        mr[ml[l]] = -1, ml[l] = mle[l] = -1, size--;\n\
    \    }\n    // one dfs from an unmatched l, O(V + E); returns whether the matching\
    \ grew\n    bool augment(int l) {\n        if (ml[l] != -1) return false;\n  \
    \      stamp++;\n        return dfs(l) && ++size;\n    }\n    // O(VE), returns\
    \ the size\n    int kuhn() {\n        // visited marks are shared within a pass;\
    \ repeat until a pass finds nothing\n        for (bool found = true; found;) {\n\
    \            found = false, stamp++;\n            for (int l = 0; l < g.nl; l++)\n\
    \                if (ml[l] == -1 && dfs(l)) size++, found = true;\n        }\n\
    \        return size;\n    }\n    // O(E sqrt(V)), returns the size\n    int hopcroft_karp()\
    \ {\n        while (bfs()) {\n            std::ranges::fill(it, 0);\n        \
    \    for (int l = 0; l < g.nl; l++)\n                if (ml[l] == -1 && layered_dfs(l))\
    \ size++;\n        }\n        return size;\n    }\n\n    // left l is vertex l\
    \ and right r is vertex nl + r; edge eid goes l -> r if unmatched and\n    //\
    \ r -> l if matched, so alternating paths from unmatched left vertices are paths\
    \ here\n    Graph<true> alternating_graph() const {\n        Graph<true> res(g.nl\
    \ + g.nr);\n        for (int eid = 0; eid < g.m(); eid++) {\n            int l\
    \ = g.edges[eid].from, r = g.edges[eid].to;\n            if (is_matched(eid))\
    \ res.add_edge(g.nl + r, l);\n            else res.add_edge(l, g.nl + r);\n  \
    \      }\n        return res;\n    }\n    // {left, right} vertices reachable\
    \ by alternating paths from the unmatched left vertices\n    // (left ones by\
    \ even paths, right ones by odd paths); a right vertex reached is unmatched\n\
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
    \ q.push_back(mr[r]);\n                }\n        return {zl, zr};\n    }\n};\n"
  dependsOn:
  - Graph/BipartiteGraph.hpp
  - Graph/Graph.hpp
  - Basic/Type.hpp
  isVerificationFile: false
  path: Graph/BipartiteMatching.hpp
  requiredBy:
  - Graph/KuhnMunkres.hpp
  timestamp: '2026-11-28 01:00:29+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/graph/assignment.test.cpp
  - test/library_checker/graph/bipartitematching.test.cpp
  - test/aoj/GRL_7_A_bipartite_matching.test.cpp
documentation_of: Graph/BipartiteMatching.hpp
layout: document
title: Bipartite Matching
---

Maximum matching on a [BipartiteGraph](BipartiteGraph.hpp.html), by Kuhn's algorithm or Hopcroft-Karp, and what follows from it.

```cpp
template<typename W> BipartiteMatching(const BipartiteGraph<W> &g);
```

* Weights are ignored; see [KuhnMunkres](KuhnMunkres.hpp.html) for weighted matching.
* It keeps a reference to `g`, which must outlive it. Edges may be added to `g` at any time; the algorithms continue from the current matching.
* Both sides are fixed when it is constructed.

## Members

| Member | Description |
|---|---|
| `ml[l]`, `mr[r]` | the partner, $-1$ if unmatched |
| `mle[l]` | the id of the matched edge of $l$, $-1$ if unmatched |
| `size` | the size of the current matching |
| `kuhn()` | augments to a maximum matching in $O(VE)$, returns `size`; simple and usually fast |
| `hopcroft_karp()` | the same in $O(E \sqrt{V})$ |
| `augment(l)` | one augmenting path search from an unmatched left vertex $l$, $O(V + E)$; returns whether the matching grew |
| `reset()` | empties the matching |
| `is_matched(eid)` | whether edge `eid` is in the matching |
| `match(eid)` | adds edge `eid` to the matching; its endpoints must be unmatched |
| `unmatch(eid)` | removes edge `eid` from the matching; it must be matched |
| `alternating_reach()`, `alternating_reach(s)` | `{left, right}` flags of the vertices reachable by alternating paths from all unmatched left vertices, or from one unmatched left vertex $s$: left ones by paths of even length, right ones by paths of odd length. A right vertex reached is unmatched iff there is an augmenting path to it |
| `alternating_graph()` | a directed `Graph` on $nl + nr$ vertices (right $r$ is $nl + r$) where edge `eid` goes left to right if unmatched and right to left if matched; alternating paths from unmatched left vertices are exactly its paths |
| `min_vertex_cover()` | for a maximum matching: `{left, right}` flags of a minimum vertex cover (König's theorem) |
| `max_independent_set()` | for a maximum matching: the complement of the cover |

## Examples

### Example: a maximum matching and its edges

```cpp
BipartiteGraph g(3, 3);
g.add_edge(0, 0), g.add_edge(0, 1), g.add_edge(1, 0), g.add_edge(2, 2);
BipartiteMatching bm(g);
std::cout << bm.hopcroft_karp() << "\n";
for (int l = 0; l < g.nl; l++)
    if (bm.ml[l] != -1) std::cout << l << " " << bm.ml[l] << " (edge " << bm.mle[l] << ")\n";
```

### Example: incremental matching

Left vertices arrive one by one with their edges; after each one, a single `augment` keeps the matching maximum.

```cpp
int nl = 3, nr = 2;
std::vector<std::vector<int>> adj{ {0}, {0, 1}, {1} };
BipartiteGraph g(nl, nr);
BipartiteMatching bm(g);
for (int l = 0; l < nl; l++) {
    for (int r : adj[l]) g.add_edge(l, r);
    bm.augment(l);
    std::cout << bm.size << "\n"; // the maximum matching of the first l + 1 left vertices
}
```

### Example: starting from a given matching

```cpp
BipartiteGraph g(3, 3);
int e0 = g.add_edge(0, 0);
g.add_edge(0, 1), g.add_edge(1, 0), g.add_edge(2, 2);
BipartiteMatching bm(g);
bm.match(e0);                      // 0 - 0 is matched
auto [zl, zr] = bm.alternating_reach(1);
bool aug = zr[1];                  // 1 -> 0 -> 0 -> 1 is augmenting, right 1 is unmatched
bm.kuhn();                         // continues from the given matching
```

### Example: minimum vertex cover and maximum independent set

```cpp
BipartiteGraph g(2, 2);
g.add_edge(0, 0), g.add_edge(0, 1), g.add_edge(1, 0);
BipartiteMatching bm(g);
bm.kuhn();
auto [cl, cr] = bm.min_vertex_cover();    // bm.size vertices covering every edge
auto [il, ir] = bm.max_independent_set(); // nl + nr - bm.size vertices
```

### Example: left vertices that are unmatched in some maximum matching

They are those reachable from an unmatched left vertex by an alternating path.

```cpp
BipartiteGraph g(3, 2);
g.add_edge(0, 0), g.add_edge(1, 0), g.add_edge(2, 1);
BipartiteMatching bm(g);
bm.kuhn();
auto [zl, zr] = bm.alternating_reach();
for (int l = 0; l < g.nl; l++) if (zl[l]) std::cout << l << " can be unmatched\n";
```

### Example: the same with the alternating graph

`alternating_graph` gives a `Graph` for anything more than reachability, e.g. shortest alternating paths or SCCs.

```cpp
BipartiteGraph g(3, 2);
g.add_edge(0, 0), g.add_edge(1, 0), g.add_edge(2, 1);
BipartiteMatching bm(g);
bm.kuhn();
auto ag = bm.alternating_graph();
int src = ag.n();
Graph<true> h(ag.n() + 1);
for (auto [u, v] : ag.edges) h.add_edge(u, v);
for (int l = 0; l < g.nl; l++) if (bm.ml[l] == -1) h.add_edge(src, l);
auto sp = bfs(h, src);
for (int l = 0; l < g.nl; l++) if (sp.reachable[l]) std::cout << l << " can be unmatched\n";
```
