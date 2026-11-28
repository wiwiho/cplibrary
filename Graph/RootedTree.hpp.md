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
  - icon: ':heavy_check_mark:'
    path: Graph/BFS.hpp
    title: BFS and 0-1 BFS
  - icon: ':heavy_check_mark:'
    path: Graph/BellmanFord.hpp
    title: Bellman-Ford
  - icon: ':heavy_check_mark:'
    path: Graph/BinaryLifting.hpp
    title: Binary Lifting
  - icon: ':heavy_check_mark:'
    path: Graph/Dijkstra.hpp
    title: Dijkstra
  - icon: ':heavy_check_mark:'
    path: Graph/HLD.hpp
    title: Heavy-Light Decomposition
  - icon: ':heavy_check_mark:'
    path: Graph/Johnson.hpp
    title: Johnson
  - icon: ':heavy_check_mark:'
    path: Graph/ShortestPaths.hpp
    title: Shortest Paths (result)
  - icon: ':heavy_check_mark:'
    path: Graph/SparseTableLCA.hpp
    title: LCA by Sparse Table
  - icon: ':heavy_check_mark:'
    path: String/AutomatonGraph.hpp
    title: Automaton Graph
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/aoj/ALDS1_11_C_breadth_first_search.test.cpp
    title: test/aoj/ALDS1_11_C_breadth_first_search.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/aoj/GRL_1_B_single_source_shortest_path_negative_edges.test.cpp
    title: test/aoj/GRL_1_B_single_source_shortest_path_negative_edges.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/aoj/GRL_1_C_all_pairs_shortest_path.test.cpp
    title: test/aoj/GRL_1_C_all_pairs_shortest_path.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/graph/shortest_path.test.cpp
    title: test/library_checker/graph/shortest_path.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/tree/jump_on_tree.test.cpp
    title: test/library_checker/tree/jump_on_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/tree/lca.test.cpp
    title: test/library_checker/tree/lca.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/tree/tree_diameter.test.cpp
    title: test/library_checker/tree/tree_diameter.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/tree/vertex_add_path_sum.test.cpp
    title: test/library_checker/tree/vertex_add_path_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/tree/vertex_add_subtree_sum.test.cpp
    title: test/library_checker/tree/vertex_add_subtree_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/luogu/P4897_gomory_hu_tree.test.cpp
    title: test/luogu/P4897_gomory_hu_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/luogu/P5829_failure_tree.test.cpp
    title: test/luogu/P5829_failure_tree.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Graph/RootedTree.hpp\"\n\n#line 2 \"Graph/Graph.hpp\"\n\n\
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
    \ res;\n    }\n};\n#line 4 \"Graph/RootedTree.hpp\"\n\n// children are ordered\
    \ heavy first, so heavy paths are contiguous in order\n// the subtree of v is\
    \ order[in[v], out[v])\nstruct RootedTree {\n    int n;\n    std::vector<int>\
    \ par, par_edge, dpt, sz, heavy, in, out, order;\n    std::vector<std::vector<int>>\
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
    \    return -1;\n}\n"
  code: "#pragma once\n\n#include \"Graph.hpp\"\n\n// children are ordered heavy first,\
    \ so heavy paths are contiguous in order\n// the subtree of v is order[in[v],\
    \ out[v])\nstruct RootedTree {\n    int n;\n    std::vector<int> par, par_edge,\
    \ dpt, sz, heavy, in, out, order;\n    std::vector<std::vector<int>> ch;\n\n \
    \   // root is visited first, then other components in increasing order of their\
    \ smallest vertex\n    RootedTree(const std::vector<std::vector<int>> &g, int\
    \ root = 0): RootedTree(std::ssize(g)) {\n        build(root, [&](int v, auto\
    \ f) { for (int u : g[v]) f(u, -1); });\n    }\n    template<typename EW>\n  \
    \  RootedTree(const Graph<false, EW> &g, int root = 0): RootedTree(g.n()) {\n\
    \        build(root, [&](int v, auto f) { for (auto [u, eid] : g[v]) f(u, eid);\
    \ });\n    }\n    // p[v] = -1 for roots, par_edge is -1 if pe is empty\n    static\
    \ RootedTree from_parents(const std::vector<int> &p, const std::vector<int> &pe\
    \ = {}) {\n        RootedTree t(std::ssize(p));\n        t.par = p;\n        if\
    \ (!pe.empty()) t.par_edge = pe;\n        for (int v = 0; v < t.n; v++)\n    \
    \        if (p[v] != -1) t.ch[p[v]].push_back(v);\n        std::vector<int> roots;\n\
    \        for (int v = 0; v < t.n; v++)\n            if (p[v] == -1) roots.push_back(v);\n\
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
    \    return -1;\n}\n"
  dependsOn:
  - Graph/Graph.hpp
  - Basic/Type.hpp
  isVerificationFile: false
  path: Graph/RootedTree.hpp
  requiredBy:
  - Graph/HLD.hpp
  - Graph/BellmanFord.hpp
  - Graph/SparseTableLCA.hpp
  - Graph/Dijkstra.hpp
  - Graph/BinaryLifting.hpp
  - Graph/Johnson.hpp
  - Graph/BFS.hpp
  - Graph/ShortestPaths.hpp
  - String/AutomatonGraph.hpp
  timestamp: '2026-11-28 01:00:25+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/tree/vertex_add_path_sum.test.cpp
  - test/library_checker/tree/vertex_add_subtree_sum.test.cpp
  - test/library_checker/tree/lca.test.cpp
  - test/library_checker/tree/jump_on_tree.test.cpp
  - test/library_checker/tree/tree_diameter.test.cpp
  - test/library_checker/graph/shortest_path.test.cpp
  - test/aoj/ALDS1_11_C_breadth_first_search.test.cpp
  - test/aoj/GRL_1_C_all_pairs_shortest_path.test.cpp
  - test/aoj/GRL_1_B_single_source_shortest_path_negative_edges.test.cpp
  - test/luogu/P5829_failure_tree.test.cpp
  - test/luogu/P4897_gomory_hu_tree.test.cpp
documentation_of: Graph/RootedTree.hpp
layout: document
title: Rooted Tree
---

A rooted tree (or forest) with the usual arrays precomputed, built without recursion. The LCA structures `BinaryLifting`, `HLD` and `SparseTableLCA` are built on top of it.

## Constructors

```cpp
RootedTree(const std::vector<std::vector<int>> &g, int root = 0);
template<typename EW> RootedTree(const Graph<false, EW> &g, int root = 0);
static RootedTree from_parents(const std::vector<int> &p, const std::vector<int> &pe = {});
```

* `root` is visited first, then every other component becomes a tree rooted at its smallest vertex. So a $1$-indexed tree works with `g(n + 1)` and `root = 1`; vertex $0$ becomes a tree of its own.
* `from_parents`: `p[v]` is the parent of $v$, or $-1$ for roots; `pe` optionally gives `par_edge`.
* $O(n)$ time

## Members

| Member | Description |
|---|---|
| `par[v]`, `par_edge[v]` | parent and the edge id to it ($-1$ for roots; `par_edge` is $-1$ without a `Graph`) |
| `dpt[v]`, `sz[v]` | depth (roots have depth $0$) and subtree size |
| `ch[v]` | children, the heavy child first |
| `heavy[v]` | the child with the largest subtree, $-1$ for leaves |
| `order` | preorder, visiting the heavy child first |
| `in[v]`, `out[v]` | the subtree of $v$ is `order[in[v], out[v])` |
| `is_anc(u, v)` | whether $u$ is an ancestor of $v$ (or $u = v$) |
| `path(u, v)` | vertices from $u$ to $v$, $O(\text{length})$ |
| `pre_dfs(f)` | calls `f(v, par[v])` in preorder |
| `post_dfs(f)` | calls `f(v, par[v])` in postorder |
| `dfs(f)` | calls `f(v, par[v], enter)` as a recursive dfs would: `enter` is `true` before the subtree of $v$ and `false` after it |

Since heavy children come first, every heavy path is a contiguous range of `order`, which is what `HLD` relies on.

`tree_dist(l, u, v)` and `path_kth(l, u, v, k)` take any LCA structure `l` (see `BinaryLifting`).

## Examples

### Example: subtree queries with a BIT

```cpp
int n;
std::cin >> n;
std::vector<std::vector<int>> g(n + 1);
for (int i = 0; i < n - 1; i++) {
    int u, v;
    std::cin >> u >> v;
    g[u].push_back(v), g[v].push_back(u);
}
RootedTree t(g, 1);
BIT<long long> bit(n + 1);
auto add = [&](int v, long long x) { bit.modify(t.in[v] + 1, x); };
auto subtree_sum = [&](int v) { return bit.query(t.out[v]) - bit.query(t.in[v]); };
add(3, 5);
long long s = subtree_sum(1);
```

### Example: tree DP with post_dfs

Maximum independent set; children are always processed before their parent.

```cpp
std::vector<std::vector<int>> g(5);
RootedTree t(g);
std::vector<std::array<long long, 2>> dp(t.n);
t.post_dfs([&](int v, int) {
    dp[v] = {0, 1};
    for (int c : t.ch[v]) dp[v][0] += std::max(dp[c][0], dp[c][1]), dp[v][1] += dp[c][0];
});
```

### Example: rerooting

The sum of distances from every vertex to all others: `post_dfs` computes the answers inside subtrees, then `pre_dfs` pushes the answers from the parents down.

```cpp
std::vector<std::vector<int>> g(5);
RootedTree t(g);
std::vector<long long> down(t.n), ans(t.n);
t.post_dfs([&](int v, int) {
    for (int c : t.ch[v]) down[v] += down[c] + t.sz[c];
});
t.pre_dfs([&](int v, int p) {
    ans[v] = p == -1 ? down[v] : ans[p] - t.sz[v] + (t.n - t.sz[v]);
});
```

### Example: weighted depth

Build from a weighted `Graph`, so that `par_edge` gives the edge to the parent.

```cpp
Graph<false, long long> g(4);
g.add_edge(0, 1, 5), g.add_edge(1, 2, 3), g.add_edge(1, 3, 2);
RootedTree t(g);
std::vector<long long> dis(t.n);
t.pre_dfs([&](int v, int p) {
    if (p != -1) dis[v] = dis[p] + g.edges[t.par_edge[v]].weight;
});
```

### Example: a tree given by parents, e.g. a Kruskal reconstruction tree

```cpp
// vertex i < n is a leaf, n + i is created by merging two components
int n = 4;
std::vector<int> par(2 * n - 1, -1);
par[0] = par[1] = n, par[2] = par[n] = n + 1, par[3] = par[n + 1] = n + 2;
auto t = RootedTree::from_parents(par);
```

### Example: dfs with enter and exit

Maintains the multiset of colors on the path from the root, like a recursive dfs would.

```cpp
std::vector<std::vector<int>> g(5);
RootedTree t(g);
std::vector<int> color(t.n), cnt(t.n + 1);
t.dfs([&](int v, int, bool enter) {
    if (enter) cnt[color[v]]++;
    else cnt[color[v]]--;
});
```
