---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Basic/Type.hpp
    title: Basic/Type.hpp
  - icon: ':heavy_check_mark:'
    path: Graph/Dijkstra.hpp
    title: Dijkstra
  - icon: ':heavy_check_mark:'
    path: Graph/FloydWarshall.hpp
    title: Floyd-Warshall
  - icon: ':heavy_check_mark:'
    path: Graph/Graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: Graph/Johnson.hpp
    title: Johnson
  - icon: ':heavy_check_mark:'
    path: Graph/RootedTree.hpp
    title: Rooted Tree
  - icon: ':heavy_check_mark:'
    path: Graph/ShortestPaths.hpp
    title: Shortest Paths (result)
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/1/GRL_1_C
    links:
    - https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/1/GRL_1_C
  bundledCode: "#line 1 \"test/aoj/GRL_1_C_all_pairs_shortest_path.test.cpp\"\n#define\
    \ PROBLEM \"https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/1/GRL_1_C\"\
    \n\n#include <cassert>\n#include <bits/stdc++.h>\n#line 2 \"Graph/FloydWarshall.hpp\"\
    \n\n// element type of a matrix such as vector<vector<T>>, std::array or T[N][N]\n\
    template<typename M>\nusing MatrixValue = std::remove_cvref_t<decltype(std::declval<M\
    \ &>()[0][0])>;\n\n// di[j] = min(di[j], dik + dk[j]) where dk[j] != inf; a separate\
    \ function so that __restrict lets it vectorize\ntemplate<typename T>\nvoid _floyd_warshall_row(T\
    \ *__restrict di, const T *__restrict dk, T dik, int n, T inf) {\n    for (int\
    \ j = 0; j < n; j++) di[j] = std::min(di[j], dk[j] == inf ? inf : dik + dk[j]);\n\
    }\n\n// d[i][j] is the edge weight (inf if none) and d[i][i] = 0 initially, distances\
    \ afterwards\n// returns false if there is a negative cycle, d is then unspecified\n\
    // stops at the first negative cycle, so values stay within 2(n - 1)W where W\
    \ is the max |weight|;\n// inf must be larger than that\ntemplate<typename M>\n\
    bool floyd_warshall(M &d, int n, MatrixValue<M> inf) {\n    using T = MatrixValue<M>;\n\
    \    for (int k = 0; k < n; k++) {\n        for (int i = 0; i < n; i++) {\n  \
    \          // row k doesn't change when d[k][k] >= 0\n            if (i == k ||\
    \ d[i][k] == inf) continue;\n            _floyd_warshall_row<T>(&d[i][0], &d[k][0],\
    \ d[i][k], n, inf);\n        }\n        for (int i = 0; i < n; i++)\n        \
    \    if (d[i][i] < 0) return false;\n    }\n    return true;\n}\n\n// also fills\
    \ nxt[i][j]: the vertex after i on a shortest path i -> j, -1 if unreachable\n\
    template<typename M, typename N>\nbool floyd_warshall(M &d, int n, MatrixValue<M>\
    \ inf, N &nxt) {\n    for (int i = 0; i < n; i++)\n        for (int j = 0; j <\
    \ n; j++) nxt[i][j] = d[i][j] == inf ? -1 : j;\n    for (int k = 0; k < n; k++)\
    \ {\n        for (int i = 0; i < n; i++) {\n            if (i == k || d[i][k]\
    \ == inf) continue;\n            auto dik = d[i][k];\n            for (int j =\
    \ 0; j < n; j++)\n                if (d[k][j] != inf && dik + d[k][j] < d[i][j])\
    \ d[i][j] = dik + d[k][j], nxt[i][j] = nxt[i][k];\n        }\n        for (int\
    \ i = 0; i < n; i++)\n            if (d[i][i] < 0) return false;\n    }\n    return\
    \ true;\n}\n// vertices from u to v, empty if unreachable\ntemplate<typename N>\n\
    std::vector<int> floyd_warshall_path(const N &nxt, int u, int v) {\n    if (nxt[u][v]\
    \ == -1) return {};\n    std::vector<int> res{u};\n    while (u != v) res.push_back(u\
    \ = nxt[u][v]);\n    return res;\n}\n#line 2 \"Graph/Johnson.hpp\"\n\n#line 2\
    \ \"Graph/Graph.hpp\"\n\n#line 2 \"Basic/Type.hpp\"\n\nstruct Empty {};\n#line\
    \ 4 \"Graph/Graph.hpp\"\n\ntemplate<typename EdgeWeight = void>\nstruct GraphEdge\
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
    \ res;\n    }\n};\n#line 2 \"Graph/Dijkstra.hpp\"\n\n#line 2 \"Graph/ShortestPaths.hpp\"\
    \n\n#line 2 \"Graph/RootedTree.hpp\"\n\n#line 4 \"Graph/RootedTree.hpp\"\n\n//\
    \ children are ordered heavy first, so heavy paths are contiguous in order\n//\
    \ the subtree of v is order[in[v], out[v])\nstruct RootedTree {\n    int n;\n\
    \    std::vector<int> par, par_edge, dpt, sz, heavy, in, out, order;\n    std::vector<std::vector<int>>\
    \ ch;\n\n    // root is visited first, then other components in increasing order\
    \ of their smallest vertex\n    RootedTree(const std::vector<std::vector<int>>\
    \ &g, int root = 0): RootedTree(std::ssize(g)) {\n        build(root, [&](int\
    \ v, auto f) { for (int u : g[v]) f(u, -1); });\n    }\n    template<typename\
    \ EW>\n    RootedTree(const Graph<false, EW> &g, int root = 0): RootedTree(g.n())\
    \ {\n        build(root, [&](int v, auto f) { for (auto [u, eid] : g[v]) f(u,\
    \ eid); });\n    }\n    // p[v] = -1 for roots, par_edge is -1 if pe is empty\n\
    \    static RootedTree from_parents(const std::vector<int> &p, const std::vector<int>\
    \ &pe = {}) {\n        RootedTree t(std::ssize(p));\n        t.par = p;\n    \
    \    if (!pe.empty()) t.par_edge = pe;\n        for (int v = 0; v < t.n; v++)\n\
    \            if (p[v] != -1) t.ch[p[v]].push_back(v);\n        std::vector<int>\
    \ roots;\n        for (int v = 0; v < t.n; v++)\n            if (p[v] == -1) roots.push_back(v);\n\
    \        std::vector<int> bfs(roots);\n        for (int i = 0; i < std::ssize(bfs);\
    \ i++)\n            for (int u : t.ch[bfs[i]]) t.dpt[u] = t.dpt[bfs[i]] + 1, bfs.push_back(u);\n\
    \        assert(std::ssize(bfs) == t.n); // p has no cycle\n        t.finish(roots,\
    \ bfs);\n        return t;\n    }\n\n    bool is_anc(int u, int v) const { return\
    \ in[u] <= in[v] && in[v] < out[u]; }\n    // vertices from u to v, O(length)\n\
    \    std::vector<int> path(int u, int v) const {\n        std::vector<int> a,\
    \ b;\n        while (u != v) {\n            if (dpt[u] >= dpt[v]) a.push_back(u),\
    \ u = par[u];\n            else b.push_back(v), v = par[v];\n        }\n     \
    \   a.push_back(u);\n        a.insert(a.end(), b.rbegin(), b.rend());\n      \
    \  return a;\n    }\n\n    // f(v, par[v]) in preorder, the parent of a root is\
    \ -1\n    template<std::invocable<int, int> F>\n    void pre_dfs(F f) const {\n\
    \        for (int v : order) f(v, par[v]);\n    }\n    // f(v, par[v], enter)\
    \ as a dfs would, enter is true before the subtree of v and false after it\n \
    \   template<std::invocable<int, int, bool> F>\n    void dfs(F f) const {\n  \
    \      int x = -1;\n        for (int v : order) {\n            // the vertices\
    \ from the previous one up to par[v] are finished\n            for (; x != par[v];\
    \ x = par[x]) f(x, par[x], false);\n            f(v, par[v], true);\n        \
    \    x = v;\n        }\n        for (; x != -1; x = par[x]) f(x, par[x], false);\n\
    \    }\n    // f(v, par[v]) in postorder\n    template<std::invocable<int, int>\
    \ F>\n    void post_dfs(F f) const {\n        dfs([&](int v, int p, bool enter)\
    \ { if (!enter) f(v, p); });\n    }\n\nprivate:\n    explicit RootedTree(int _n):\
    \ n(_n), par(n, -1), par_edge(n, -1), dpt(n), sz(n, 1), heavy(n, -1),\n      \
    \      in(n, -1), out(n), ch(n) {}\n\n    // adj(v, f) calls f(u, eid) for each\
    \ neighbor\n    void build(int root, auto adj) {\n        std::vector<int> roots,\
    \ bfs;\n        std::vector<bool> vis(n);\n        auto visit = [&](int s) {\n\
    \            if (vis[s]) return;\n            roots.push_back(s), vis[s] = true,\
    \ bfs.push_back(s);\n            for (int i = std::ssize(bfs) - 1; i < std::ssize(bfs);\
    \ i++) {\n                int v = bfs[i];\n                adj(v, [&](int u, int\
    \ eid) {\n                    if (vis[u]) return;\n                    vis[u]\
    \ = true, par[u] = v, par_edge[u] = eid, dpt[u] = dpt[v] + 1;\n              \
    \      ch[v].push_back(u), bfs.push_back(u);\n                });\n          \
    \  }\n        };\n        visit(root);\n        for (int r = 0; r < n; r++) visit(r);\n\
    \        finish(roots, bfs);\n    }\n    // par, ch and dpt are set, and every\
    \ vertex comes after its parent in bfs\n    void finish(const std::vector<int>\
    \ &roots, const std::vector<int> &bfs) {\n        for (int v : bfs | std::views::reverse)\
    \ {\n            for (int &u : ch[v]) {\n                sz[v] += sz[u];\n   \
    \             if (sz[u] > sz[ch[v][0]]) std::swap(u, ch[v][0]);\n            }\n\
    \            if (!ch[v].empty()) heavy[v] = ch[v][0];\n        }\n        order.reserve(n);\n\
    \        std::vector<int> stk(roots.rbegin(), roots.rend());\n        while (!stk.empty())\
    \ {\n            int v = stk.back();\n            stk.pop_back();\n          \
    \  in[v] = std::ssize(order), out[v] = in[v] + sz[v];\n            order.push_back(v);\n\
    \            stk.insert(stk.end(), ch[v].rbegin(), ch[v].rend());\n        }\n\
    \    }\n};\n\ntemplate<typename L>\nconcept LCAImpl = requires(const L &l, int\
    \ u, int v) {\n    { l.t } -> std::convertible_to<const RootedTree &>;\n    {\
    \ l.lca(u, v) } -> std::same_as<int>;\n};\ntemplate<typename L>\nconcept LCAWithJump\
    \ = LCAImpl<L> && requires(const L &l, int v, int k) {\n    { l.jump(v, k) } ->\
    \ std::same_as<int>;\n};\n\ntemplate<LCAImpl L>\nint tree_dist(const L &l, int\
    \ u, int v) {\n    return l.t.dpt[u] + l.t.dpt[v] - 2 * l.t.dpt[l.lca(u, v)];\n\
    }\n// the k-th vertex on the path u -> v (0-indexed), -1 if k > dist(u, v)\ntemplate<LCAWithJump\
    \ L>\nint path_kth(const L &l, int u, int v, int k) {\n    int w = l.lca(u, v),\
    \ du = l.t.dpt[u] - l.t.dpt[w], dv = l.t.dpt[v] - l.t.dpt[w];\n    if (k <= du)\
    \ return l.jump(u, k);\n    if (k <= du + dv) return l.jump(v, du + dv - k);\n\
    \    return -1;\n}\n#line 4 \"Graph/ShortestPaths.hpp\"\n\n// shared result of\
    \ single-source shortest path algorithms\n// parent and parent_edge are -1 for\
    \ the source, unreachable vertices and neg_inf vertices\ntemplate<typename T>\n\
    struct ShortestPaths {\n    std::vector<T> dis; // meaningful only if reachable\
    \ and not neg_inf\n    std::vector<int> parent, parent_edge;\n    std::vector<bool>\
    \ reachable;\n    std::vector<bool> neg_inf; // reachable from a negative cycle,\
    \ set only by bellman_ford\n\n    explicit ShortestPaths(int n): dis(n), parent(n,\
    \ -1), parent_edge(n, -1), reachable(n), neg_inf(n) {}\n\n    // returns true\
    \ if v is updated\n    bool relax(int v, T d, int from, int eid) {\n        if\
    \ (reachable[v] && !(d < dis[v])) return false;\n        reachable[v] = true,\
    \ dis[v] = d, parent[v] = from, parent_edge[v] = eid;\n        return true;\n\
    \    }\n    // vertices from the source to v, v must be reachable and not neg_inf\n\
    \    std::vector<int> path(int v) const {\n        std::vector<int> res;\n   \
    \     for (; v != -1; v = parent[v]) res.push_back(v);\n        std::ranges::reverse(res);\n\
    \        return res;\n    }\n    // the source and the unreachable vertices are\
    \ roots\n    RootedTree to_tree() const { return RootedTree::from_parents(parent,\
    \ parent_edge); }\n};\n#line 5 \"Graph/Dijkstra.hpp\"\n\n// weights must be non-negative,\
    \ O(m log m)\ntemplate<typename T, bool D, typename EW>\nrequires std::convertible_to<EW,\
    \ T>\nShortestPaths<T> dijkstra(const Graph<D, EW> &g, int s) {\n    ShortestPaths<T>\
    \ sp(g.n());\n    std::priority_queue<std::pair<T, int>, std::vector<std::pair<T,\
    \ int>>, std::greater<>> pq;\n    sp.relax(s, T(0), -1, -1);\n    pq.emplace(T(0),\
    \ s);\n    while (!pq.empty()) {\n        auto [d, v] = pq.top();\n        pq.pop();\n\
    \        if (d != sp.dis[v]) continue;\n        for (auto [u, eid] : g[v])\n \
    \           if (sp.relax(u, d + T(g.edges[eid].weight), v, eid)) pq.emplace(sp.dis[u],\
    \ u);\n    }\n    return sp;\n}\n#line 5 \"Graph/Johnson.hpp\"\n\n// all-pairs\
    \ shortest paths with negative weights, O(nm log m)\n// f(s, sp) is called for\
    \ each source s in increasing order, parent_edge refers to the edges of g\n//\
    \ returns false (before any call) if there is a negative cycle\ntemplate<typename\
    \ T, bool D, typename EW, std::invocable<int, const ShortestPaths<T> &> F>\nrequires\
    \ std::convertible_to<EW, T>\nbool johnson(const Graph<D, EW> &g, F f) {\n   \
    \ int n = g.n();\n    // potential: bellman-ford from a virtual source with 0-weight\
    \ edges to every vertex\n    std::vector<T> h(n, T(0));\n    for (int round =\
    \ 0; ; round++) {\n        bool changed = false;\n        for (int v = 0; v <\
    \ n; v++)\n            for (auto [u, eid] : g[v])\n                if (T w(g.edges[eid].weight);\
    \ h[v] + w < h[u]) h[u] = h[v] + w, changed = true;\n        if (!changed) break;\n\
    \        if (round == n) return false;\n    }\n    // for undirected graphs h\
    \ is all 0 here, since a negative edge is a negative cycle\n    Graph<D, T> rg(n);\n\
    \    for (auto &e : g.edges) rg.add_edge(e.from, e.to, T(e.weight) + h[e.from]\
    \ - h[e.to]);\n    for (int s = 0; s < n; s++) {\n        auto sp = dijkstra<T>(rg,\
    \ s);\n        for (int v = 0; v < n; v++)\n            if (sp.reachable[v]) sp.dis[v]\
    \ = sp.dis[v] - h[s] + h[v];\n        f(s, sp);\n    }\n    return true;\n}\n\n\
    // dis[s][v], inf if unreachable, nullopt if there is a negative cycle\ntemplate<typename\
    \ T, bool D, typename EW>\nrequires std::convertible_to<EW, T>\nstd::optional<std::vector<std::vector<T>>>\
    \ johnson_dist(const Graph<D, EW> &g, T inf) {\n    std::vector<std::vector<T>>\
    \ res(g.n(), std::vector<T>(g.n(), inf));\n    bool ok = johnson<T>(g, [&](int\
    \ s, const ShortestPaths<T> &sp) {\n        for (int v = 0; v < g.n(); v++)\n\
    \            if (sp.reachable[v]) res[s][v] = sp.dis[v];\n    });\n    if (!ok)\
    \ return std::nullopt;\n    return res;\n}\n#line 7 \"test/aoj/GRL_1_C_all_pairs_shortest_path.test.cpp\"\
    \n\nint main() {\n    int n, m;\n    std::cin >> n >> m;\n    const long long\
    \ INF = 1e18;\n    std::vector<std::vector<long long>> d(n, std::vector<long long>(n,\
    \ INF));\n    for (int i = 0; i < n; i++) d[i][i] = 0;\n    Graph<true, long long>\
    \ g(n);\n    for (int i = 0; i < m; i++) {\n        int s, t;\n        long long\
    \ w;\n        std::cin >> s >> t >> w;\n        d[s][t] = std::min(d[s][t], w);\n\
    \        g.add_edge(s, t, w);\n    }\n    bool ok = floyd_warshall(d, n, INF);\n\
    \    auto jd = johnson_dist<long long>(g, INF);\n    assert(ok == jd.has_value());\n\
    \    if (!ok) {\n        std::cout << \"NEGATIVE CYCLE\\n\";\n        return 0;\n\
    \    }\n    assert(d == *jd);\n    for (int i = 0; i < n; i++)\n        for (int\
    \ j = 0; j < n; j++) {\n            if (d[i][j] == INF) std::cout << \"INF\";\n\
    \            else std::cout << d[i][j];\n            std::cout << (j + 1 == n\
    \ ? '\\n' : ' ');\n        }\n}\n"
  code: "#define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/1/GRL_1_C\"\
    \n\n#include <cassert>\n#include <bits/stdc++.h>\n#include \"Graph/FloydWarshall.hpp\"\
    \n#include \"Graph/Johnson.hpp\"\n\nint main() {\n    int n, m;\n    std::cin\
    \ >> n >> m;\n    const long long INF = 1e18;\n    std::vector<std::vector<long\
    \ long>> d(n, std::vector<long long>(n, INF));\n    for (int i = 0; i < n; i++)\
    \ d[i][i] = 0;\n    Graph<true, long long> g(n);\n    for (int i = 0; i < m; i++)\
    \ {\n        int s, t;\n        long long w;\n        std::cin >> s >> t >> w;\n\
    \        d[s][t] = std::min(d[s][t], w);\n        g.add_edge(s, t, w);\n    }\n\
    \    bool ok = floyd_warshall(d, n, INF);\n    auto jd = johnson_dist<long long>(g,\
    \ INF);\n    assert(ok == jd.has_value());\n    if (!ok) {\n        std::cout\
    \ << \"NEGATIVE CYCLE\\n\";\n        return 0;\n    }\n    assert(d == *jd);\n\
    \    for (int i = 0; i < n; i++)\n        for (int j = 0; j < n; j++) {\n    \
    \        if (d[i][j] == INF) std::cout << \"INF\";\n            else std::cout\
    \ << d[i][j];\n            std::cout << (j + 1 == n ? '\\n' : ' ');\n        }\n\
    }\n"
  dependsOn:
  - Graph/FloydWarshall.hpp
  - Graph/Johnson.hpp
  - Graph/Graph.hpp
  - Basic/Type.hpp
  - Graph/Dijkstra.hpp
  - Graph/ShortestPaths.hpp
  - Graph/RootedTree.hpp
  isVerificationFile: true
  path: test/aoj/GRL_1_C_all_pairs_shortest_path.test.cpp
  requiredBy: []
  timestamp: '2026-11-28 01:00:25+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/aoj/GRL_1_C_all_pairs_shortest_path.test.cpp
layout: document
redirect_from:
- /verify/test/aoj/GRL_1_C_all_pairs_shortest_path.test.cpp
- /verify/test/aoj/GRL_1_C_all_pairs_shortest_path.test.cpp.html
title: test/aoj/GRL_1_C_all_pairs_shortest_path.test.cpp
---
