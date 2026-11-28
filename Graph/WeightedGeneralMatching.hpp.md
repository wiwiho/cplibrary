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
    path: test/library_checker/graph/general_weighted_matching.test.cpp
    title: test/library_checker/graph/general_weighted_matching.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Graph/WeightedGeneralMatching.hpp\"\n\n#line 2 \"Graph/Graph.hpp\"\
    \n\n#line 2 \"Basic/Type.hpp\"\n\nstruct Empty {};\n#line 4 \"Graph/Graph.hpp\"\
    \n\ntemplate<typename EdgeWeight = void>\nstruct GraphEdge {\n    static constexpr\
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
    \ res;\n    }\n};\n#line 4 \"Graph/WeightedGeneralMatching.hpp\"\n\ntemplate<std::integral\
    \ W>\nstruct WeightedGeneralMatching {\n    W weight;\n    // partner, -1 if unmatched;\
    \ mate_edge[v] is the id of the matched edge of v\n    std::vector<int> mate,\
    \ mate_edge;\n};\n\n// the weighted blossom algorithm on 1-indexed vertices; blossoms\
    \ are n + 1 .. 2n\ntemplate<std::integral W>\nstruct _WeightedBlossom {\n    struct\
    \ Edge { int u, v; W w; };\n    int n, nx, stamp = 0;\n    std::vector<W> lab;\n\
    \    std::vector<std::vector<Edge>> g;\n    std::vector<int> slk, match, st, pa,\
    \ S, vis;\n    std::vector<std::vector<int>> flo, flo_from;\n    std::queue<int>\
    \ q;\n\n    explicit _WeightedBlossom(int _n): n(_n), nx(2 * n), lab(nx + 1),\
    \ g(nx + 1, std::vector<Edge>(nx + 1)),\n            slk(nx + 1), match(nx + 1),\
    \ st(nx + 1), pa(nx + 1), S(nx + 1), vis(nx + 1), flo(nx + 1),\n            flo_from(nx\
    \ + 1, std::vector<int>(n + 1)) {\n        for (int u = 1; u <= n; u++)\n    \
    \        for (int v = 1; v <= n; v++) g[u][v] = {u, v, 0};\n    }\n    W slack(const\
    \ Edge &e) const { return lab[e.u] + lab[e.v] - g[e.u][e.v].w * 2; }\n    void\
    \ update_slk(int u, int x, int &s) {\n        if (!s || slack(g[u][x]) < slack(g[s][x]))\
    \ s = u;\n    }\n    void set_slk(int x) {\n        slk[x] = 0;\n        for (int\
    \ u = 1; u <= n; u++)\n            if (g[u][x].w > 0 && st[u] != x && S[st[u]]\
    \ == 0) update_slk(u, x, slk[x]);\n    }\n    void q_push(int x) {\n        if\
    \ (x <= n) q.push(x);\n        else for (int y : flo[x]) q_push(y);\n    }\n \
    \   void set_st(int x, int b) {\n        st[x] = b;\n        if (x > n) for (int\
    \ y : flo[x]) set_st(y, b);\n    }\n    std::vector<int> split_flo(std::vector<int>\
    \ &f, int xr) {\n        auto it = std::ranges::find(f, xr);\n        if (int\
    \ pr = it - f.begin(); pr % 2 == 1) std::reverse(f.begin() + 1, f.end()), it =\
    \ f.end() - pr;\n        std::vector<int> res(f.begin(), it);\n        f.erase(f.begin(),\
    \ it);\n        return res;\n    }\n    void set_match(int u, int v) {\n     \
    \   match[u] = g[u][v].v;\n        if (u <= n) return;\n        int xr = flo_from[u][g[u][v].u];\n\
    \        auto &f = flo[u];\n        auto z = split_flo(f, xr);\n        for (int\
    \ i = 0; i < std::ssize(z); i++) set_match(z[i], z[i ^ 1]);\n        set_match(xr,\
    \ v);\n        f.insert(f.end(), z.begin(), z.end());\n    }\n    void augment(int\
    \ u, int v) {\n        while (true) {\n            int xnv = st[match[u]];\n \
    \           set_match(u, v);\n            if (!xnv) return;\n            set_match(v\
    \ = xnv, u = st[pa[xnv]]);\n        }\n    }\n    int lca(int u, int v) {\n  \
    \      for (stamp += 2; u || v; std::swap(u, v))\n            if (u) {\n     \
    \           if (vis[u] == stamp) return u;\n                vis[u] = stamp, u\
    \ = st[match[u]];\n                if (u) u = st[pa[u]];\n            }\n    \
    \    return 0;\n    }\n    void add_blossom(int u, int o, int v) {\n        int\
    \ b = std::find(st.begin() + n + 1, st.end(), 0) - st.begin();\n        lab[b]\
    \ = 0, S[b] = 0, match[b] = match[o];\n        std::vector<int> f{o};\n      \
    \  for (int side : {u, v}) {\n            std::reverse(f.begin() + 1, f.end());\n\
    \            for (int x = side, y; x != o; x = st[pa[y]])\n                f.push_back(x),\
    \ f.push_back(y = st[match[x]]), q_push(y);\n        }\n        flo[b] = f;\n\
    \        set_st(b, b);\n        for (int x = 1; x <= nx; x++) g[b][x].w = g[x][b].w\
    \ = 0;\n        std::ranges::fill(flo_from[b], 0);\n        for (int xs : flo[b])\
    \ {\n            for (int x = 1; x <= nx; x++)\n                if (g[b][x].w\
    \ == 0 || slack(g[xs][x]) < slack(g[b][x])) g[b][x] = g[xs][x], g[x][b] = g[x][xs];\n\
    \            for (int x = 1; x <= n; x++)\n                if (flo_from[xs][x])\
    \ flo_from[b][x] = xs;\n        }\n        set_slk(b);\n    }\n    void expand_blossom(int\
    \ b) {\n        for (int x : flo[b]) set_st(x, x);\n        int xr = flo_from[b][g[b][pa[b]].u],\
    \ xs = -1;\n        for (int x : split_flo(flo[b], xr)) {\n            if (xs\
    \ == -1) { xs = x; continue; }\n            pa[xs] = g[x][xs].u, S[xs] = 1, S[x]\
    \ = 0;\n            slk[xs] = 0, set_slk(x), q_push(x), xs = -1;\n        }\n\
    \        for (int x : flo[b])\n            if (x == xr) S[x] = 1, pa[x] = pa[b];\n\
    \            else S[x] = -1, set_slk(x);\n        st[b] = 0;\n    }\n    bool\
    \ on_found_edge(const Edge &e) {\n        int u = st[e.u], v = st[e.v];\n    \
    \    if (S[v] == -1) {\n            int nu = st[match[v]];\n            pa[v]\
    \ = e.u, S[v] = 1;\n            slk[v] = slk[nu] = S[nu] = 0;\n            q_push(nu);\n\
    \        } else if (S[v] == 0) {\n            if (int o = lca(u, v)) add_blossom(u,\
    \ o, v);\n            else return augment(u, v), augment(v, u), true;\n      \
    \  }\n        return false;\n    }\n    // one augmentation, false if there is\
    \ none that increases the weight\n    bool matching() {\n        std::ranges::fill(S,\
    \ -1), std::ranges::fill(slk, 0);\n        q = std::queue<int>();\n        for\
    \ (int x = 1; x <= nx; x++)\n            if (st[x] == x && !match[x]) pa[x] =\
    \ S[x] = 0, q_push(x);\n        if (q.empty()) return false;\n        while (true)\
    \ {\n            while (!q.empty()) {\n                int u = q.front();\n  \
    \              q.pop();\n                if (S[st[u]] == 1) continue;\n      \
    \          for (int v = 1; v <= n; v++)\n                    if (g[u][v].w > 0\
    \ && st[u] != st[v]) {\n                        if (slack(g[u][v]) != 0) update_slk(u,\
    \ st[v], slk[st[v]]);\n                        else if (on_found_edge(g[u][v]))\
    \ return true;\n                    }\n            }\n            W d = std::numeric_limits<W>::max();\n\
    \            for (int b = n + 1; b <= nx; b++)\n                if (st[b] == b\
    \ && S[b] == 1) d = std::min(d, lab[b] / 2);\n            for (int x = 1; x <=\
    \ nx; x++)\n                if (int s = slk[x]; st[x] == x && s && S[x] <= 0)\
    \ d = std::min(d, slack(g[s][x]) / (S[x] + 2));\n            // checked before\
    \ updating so that d = max never overflows\n            for (int u = 1; u <= n;\
    \ u++)\n                if (S[st[u]] == 0 && lab[u] <= d) return false;\n    \
    \        for (int u = 1; u <= n; u++) {\n                if (S[st[u]] == 1) lab[u]\
    \ += d;\n                else if (S[st[u]] == 0) lab[u] -= d;\n            }\n\
    \            for (int b = n + 1; b <= nx; b++)\n                if (st[b] == b\
    \ && S[b] >= 0) lab[b] += d * (2 - 4 * S[b]);\n            for (int x = 1; x <=\
    \ nx; x++)\n                if (int s = slk[x]; st[x] == x && s && st[s] != x\
    \ && slack(g[s][x]) == 0)\n                    if (on_found_edge(g[s][x])) return\
    \ true;\n            for (int b = n + 1; b <= nx; b++)\n                if (st[b]\
    \ == b && S[b] == 1 && lab[b] == 0) expand_blossom(b);\n        }\n    }\n   \
    \ void solve() {\n        for (int u = 0; u <= n; u++) st[u] = u, flo[u].clear();\n\
    \        W w_max = 0;\n        for (int u = 1; u <= n; u++)\n            for (int\
    \ v = 1; v <= n; v++) {\n                flo_from[u][v] = u == v ? u : 0;\n  \
    \              w_max = std::max(w_max, g[u][v].w);\n            }\n        std::ranges::fill(lab,\
    \ w_max);\n        while (matching());\n    }\n};\n\n// maximum weight matching\
    \ (of any size) on a general graph, O(n^3)\n// edges of weight <= 0 are never\
    \ used; among multiple edges the heaviest one is used\ntemplate<std::integral\
    \ W>\nWeightedGeneralMatching<W> weighted_general_matching(const Graph<false,\
    \ W> &g) {\n    int n = g.n();\n    _WeightedBlossom<W> b(n);\n    std::vector<std::vector<int>>\
    \ id(n, std::vector<int>(n, -1));\n    for (int eid = 0; eid < g.m(); eid++) {\n\
    \        auto [u, v, w] = g.edges[eid];\n        if (u == v || w <= 0 || w <=\
    \ b.g[u + 1][v + 1].w) continue;\n        b.g[u + 1][v + 1].w = b.g[v + 1][u +\
    \ 1].w = w;\n        id[u][v] = id[v][u] = eid;\n    }\n    b.solve();\n    WeightedGeneralMatching<W>\
    \ res{0, std::vector<int>(n, -1), std::vector<int>(n, -1)};\n    for (int u =\
    \ 0; u < n; u++) {\n        int v = b.match[u + 1] - 1;\n        if (v < 0) continue;\n\
    \        res.mate[u] = v, res.mate_edge[u] = id[u][v];\n        if (u < v) res.weight\
    \ += g.edges[id[u][v]].weight;\n    }\n    return res;\n}\n"
  code: "#pragma once\n\n#include \"Graph.hpp\"\n\ntemplate<std::integral W>\nstruct\
    \ WeightedGeneralMatching {\n    W weight;\n    // partner, -1 if unmatched; mate_edge[v]\
    \ is the id of the matched edge of v\n    std::vector<int> mate, mate_edge;\n\
    };\n\n// the weighted blossom algorithm on 1-indexed vertices; blossoms are n\
    \ + 1 .. 2n\ntemplate<std::integral W>\nstruct _WeightedBlossom {\n    struct\
    \ Edge { int u, v; W w; };\n    int n, nx, stamp = 0;\n    std::vector<W> lab;\n\
    \    std::vector<std::vector<Edge>> g;\n    std::vector<int> slk, match, st, pa,\
    \ S, vis;\n    std::vector<std::vector<int>> flo, flo_from;\n    std::queue<int>\
    \ q;\n\n    explicit _WeightedBlossom(int _n): n(_n), nx(2 * n), lab(nx + 1),\
    \ g(nx + 1, std::vector<Edge>(nx + 1)),\n            slk(nx + 1), match(nx + 1),\
    \ st(nx + 1), pa(nx + 1), S(nx + 1), vis(nx + 1), flo(nx + 1),\n            flo_from(nx\
    \ + 1, std::vector<int>(n + 1)) {\n        for (int u = 1; u <= n; u++)\n    \
    \        for (int v = 1; v <= n; v++) g[u][v] = {u, v, 0};\n    }\n    W slack(const\
    \ Edge &e) const { return lab[e.u] + lab[e.v] - g[e.u][e.v].w * 2; }\n    void\
    \ update_slk(int u, int x, int &s) {\n        if (!s || slack(g[u][x]) < slack(g[s][x]))\
    \ s = u;\n    }\n    void set_slk(int x) {\n        slk[x] = 0;\n        for (int\
    \ u = 1; u <= n; u++)\n            if (g[u][x].w > 0 && st[u] != x && S[st[u]]\
    \ == 0) update_slk(u, x, slk[x]);\n    }\n    void q_push(int x) {\n        if\
    \ (x <= n) q.push(x);\n        else for (int y : flo[x]) q_push(y);\n    }\n \
    \   void set_st(int x, int b) {\n        st[x] = b;\n        if (x > n) for (int\
    \ y : flo[x]) set_st(y, b);\n    }\n    std::vector<int> split_flo(std::vector<int>\
    \ &f, int xr) {\n        auto it = std::ranges::find(f, xr);\n        if (int\
    \ pr = it - f.begin(); pr % 2 == 1) std::reverse(f.begin() + 1, f.end()), it =\
    \ f.end() - pr;\n        std::vector<int> res(f.begin(), it);\n        f.erase(f.begin(),\
    \ it);\n        return res;\n    }\n    void set_match(int u, int v) {\n     \
    \   match[u] = g[u][v].v;\n        if (u <= n) return;\n        int xr = flo_from[u][g[u][v].u];\n\
    \        auto &f = flo[u];\n        auto z = split_flo(f, xr);\n        for (int\
    \ i = 0; i < std::ssize(z); i++) set_match(z[i], z[i ^ 1]);\n        set_match(xr,\
    \ v);\n        f.insert(f.end(), z.begin(), z.end());\n    }\n    void augment(int\
    \ u, int v) {\n        while (true) {\n            int xnv = st[match[u]];\n \
    \           set_match(u, v);\n            if (!xnv) return;\n            set_match(v\
    \ = xnv, u = st[pa[xnv]]);\n        }\n    }\n    int lca(int u, int v) {\n  \
    \      for (stamp += 2; u || v; std::swap(u, v))\n            if (u) {\n     \
    \           if (vis[u] == stamp) return u;\n                vis[u] = stamp, u\
    \ = st[match[u]];\n                if (u) u = st[pa[u]];\n            }\n    \
    \    return 0;\n    }\n    void add_blossom(int u, int o, int v) {\n        int\
    \ b = std::find(st.begin() + n + 1, st.end(), 0) - st.begin();\n        lab[b]\
    \ = 0, S[b] = 0, match[b] = match[o];\n        std::vector<int> f{o};\n      \
    \  for (int side : {u, v}) {\n            std::reverse(f.begin() + 1, f.end());\n\
    \            for (int x = side, y; x != o; x = st[pa[y]])\n                f.push_back(x),\
    \ f.push_back(y = st[match[x]]), q_push(y);\n        }\n        flo[b] = f;\n\
    \        set_st(b, b);\n        for (int x = 1; x <= nx; x++) g[b][x].w = g[x][b].w\
    \ = 0;\n        std::ranges::fill(flo_from[b], 0);\n        for (int xs : flo[b])\
    \ {\n            for (int x = 1; x <= nx; x++)\n                if (g[b][x].w\
    \ == 0 || slack(g[xs][x]) < slack(g[b][x])) g[b][x] = g[xs][x], g[x][b] = g[x][xs];\n\
    \            for (int x = 1; x <= n; x++)\n                if (flo_from[xs][x])\
    \ flo_from[b][x] = xs;\n        }\n        set_slk(b);\n    }\n    void expand_blossom(int\
    \ b) {\n        for (int x : flo[b]) set_st(x, x);\n        int xr = flo_from[b][g[b][pa[b]].u],\
    \ xs = -1;\n        for (int x : split_flo(flo[b], xr)) {\n            if (xs\
    \ == -1) { xs = x; continue; }\n            pa[xs] = g[x][xs].u, S[xs] = 1, S[x]\
    \ = 0;\n            slk[xs] = 0, set_slk(x), q_push(x), xs = -1;\n        }\n\
    \        for (int x : flo[b])\n            if (x == xr) S[x] = 1, pa[x] = pa[b];\n\
    \            else S[x] = -1, set_slk(x);\n        st[b] = 0;\n    }\n    bool\
    \ on_found_edge(const Edge &e) {\n        int u = st[e.u], v = st[e.v];\n    \
    \    if (S[v] == -1) {\n            int nu = st[match[v]];\n            pa[v]\
    \ = e.u, S[v] = 1;\n            slk[v] = slk[nu] = S[nu] = 0;\n            q_push(nu);\n\
    \        } else if (S[v] == 0) {\n            if (int o = lca(u, v)) add_blossom(u,\
    \ o, v);\n            else return augment(u, v), augment(v, u), true;\n      \
    \  }\n        return false;\n    }\n    // one augmentation, false if there is\
    \ none that increases the weight\n    bool matching() {\n        std::ranges::fill(S,\
    \ -1), std::ranges::fill(slk, 0);\n        q = std::queue<int>();\n        for\
    \ (int x = 1; x <= nx; x++)\n            if (st[x] == x && !match[x]) pa[x] =\
    \ S[x] = 0, q_push(x);\n        if (q.empty()) return false;\n        while (true)\
    \ {\n            while (!q.empty()) {\n                int u = q.front();\n  \
    \              q.pop();\n                if (S[st[u]] == 1) continue;\n      \
    \          for (int v = 1; v <= n; v++)\n                    if (g[u][v].w > 0\
    \ && st[u] != st[v]) {\n                        if (slack(g[u][v]) != 0) update_slk(u,\
    \ st[v], slk[st[v]]);\n                        else if (on_found_edge(g[u][v]))\
    \ return true;\n                    }\n            }\n            W d = std::numeric_limits<W>::max();\n\
    \            for (int b = n + 1; b <= nx; b++)\n                if (st[b] == b\
    \ && S[b] == 1) d = std::min(d, lab[b] / 2);\n            for (int x = 1; x <=\
    \ nx; x++)\n                if (int s = slk[x]; st[x] == x && s && S[x] <= 0)\
    \ d = std::min(d, slack(g[s][x]) / (S[x] + 2));\n            // checked before\
    \ updating so that d = max never overflows\n            for (int u = 1; u <= n;\
    \ u++)\n                if (S[st[u]] == 0 && lab[u] <= d) return false;\n    \
    \        for (int u = 1; u <= n; u++) {\n                if (S[st[u]] == 1) lab[u]\
    \ += d;\n                else if (S[st[u]] == 0) lab[u] -= d;\n            }\n\
    \            for (int b = n + 1; b <= nx; b++)\n                if (st[b] == b\
    \ && S[b] >= 0) lab[b] += d * (2 - 4 * S[b]);\n            for (int x = 1; x <=\
    \ nx; x++)\n                if (int s = slk[x]; st[x] == x && s && st[s] != x\
    \ && slack(g[s][x]) == 0)\n                    if (on_found_edge(g[s][x])) return\
    \ true;\n            for (int b = n + 1; b <= nx; b++)\n                if (st[b]\
    \ == b && S[b] == 1 && lab[b] == 0) expand_blossom(b);\n        }\n    }\n   \
    \ void solve() {\n        for (int u = 0; u <= n; u++) st[u] = u, flo[u].clear();\n\
    \        W w_max = 0;\n        for (int u = 1; u <= n; u++)\n            for (int\
    \ v = 1; v <= n; v++) {\n                flo_from[u][v] = u == v ? u : 0;\n  \
    \              w_max = std::max(w_max, g[u][v].w);\n            }\n        std::ranges::fill(lab,\
    \ w_max);\n        while (matching());\n    }\n};\n\n// maximum weight matching\
    \ (of any size) on a general graph, O(n^3)\n// edges of weight <= 0 are never\
    \ used; among multiple edges the heaviest one is used\ntemplate<std::integral\
    \ W>\nWeightedGeneralMatching<W> weighted_general_matching(const Graph<false,\
    \ W> &g) {\n    int n = g.n();\n    _WeightedBlossom<W> b(n);\n    std::vector<std::vector<int>>\
    \ id(n, std::vector<int>(n, -1));\n    for (int eid = 0; eid < g.m(); eid++) {\n\
    \        auto [u, v, w] = g.edges[eid];\n        if (u == v || w <= 0 || w <=\
    \ b.g[u + 1][v + 1].w) continue;\n        b.g[u + 1][v + 1].w = b.g[v + 1][u +\
    \ 1].w = w;\n        id[u][v] = id[v][u] = eid;\n    }\n    b.solve();\n    WeightedGeneralMatching<W>\
    \ res{0, std::vector<int>(n, -1), std::vector<int>(n, -1)};\n    for (int u =\
    \ 0; u < n; u++) {\n        int v = b.match[u + 1] - 1;\n        if (v < 0) continue;\n\
    \        res.mate[u] = v, res.mate_edge[u] = id[u][v];\n        if (u < v) res.weight\
    \ += g.edges[id[u][v]].weight;\n    }\n    return res;\n}\n"
  dependsOn:
  - Graph/Graph.hpp
  - Basic/Type.hpp
  isVerificationFile: false
  path: Graph/WeightedGeneralMatching.hpp
  requiredBy: []
  timestamp: '2026-11-28 01:00:29+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/graph/general_weighted_matching.test.cpp
documentation_of: Graph/WeightedGeneralMatching.hpp
layout: document
title: Weighted General Matching
---

Maximum weight matching on a general graph by the weighted blossom algorithm.

```cpp
template<std::integral W>
WeightedGeneralMatching<W> weighted_general_matching(const Graph<false, W> &g);
```

* The matching may have any size, so edges of weight $\le 0$ are never used. Among multiple edges between the same pair, the heaviest one is used.
* For the maximum weight among maximum matchings, add a constant larger than the total weight to every edge and subtract it back.
* $O(n^3)$ time and $O(n^2)$ memory, independent of the number of edges.

The result `WeightedGeneralMatching<W>` has `weight`, and `mate[v]` and `mate_edge[v]` as in [GeneralMatching](GeneralMatching.hpp.html).

## Examples

### Example: maximum weight matching

```cpp
Graph<false, long long> g(4);
g.add_edge(0, 1, 5), g.add_edge(1, 2, 7), g.add_edge(2, 3, 5), g.add_edge(3, 0, 1);
auto res = weighted_general_matching(g);
std::cout << res.weight << "\n"; // 10: 0-1 and 2-3
for (int v = 0; v < g.n(); v++)
    if (v < res.mate[v]) std::cout << v << " " << res.mate[v] << "\n";
```

### Example: maximum weight among maximum matchings

```cpp
Graph<false, long long> g(4);
std::vector<std::tuple<int, int, long long>> es{ {0, 1, 1}, {1, 2, 10}, {2, 3, 1} };
long long big = 1;
for (auto [u, v, w] : es) big += w;
for (auto [u, v, w] : es) g.add_edge(u, v, w + big);
auto res = weighted_general_matching(g);
int size = 0;
for (int v = 0; v < g.n(); v++) size += res.mate[v] != -1;
size /= 2;
long long weight = res.weight - big * size; // 2: the maximum matching 0-1, 2-3
```
