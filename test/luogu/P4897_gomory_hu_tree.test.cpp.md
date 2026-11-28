---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Basic/Type.hpp
    title: Basic/Type.hpp
  - icon: ':heavy_check_mark:'
    path: DataStructure/SparseTable.hpp
    title: Sparse Table
  - icon: ':heavy_check_mark:'
    path: Flow/Dinic.hpp
    title: Dinic
  - icon: ':heavy_check_mark:'
    path: Flow/FlowNetwork.hpp
    title: Flow Network Helpers
  - icon: ':heavy_check_mark:'
    path: Flow/GomoryHu.hpp
    title: Gomory-Hu Tree
  - icon: ':heavy_check_mark:'
    path: Graph/Graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: Graph/HLD.hpp
    title: Heavy-Light Decomposition
  - icon: ':heavy_check_mark:'
    path: Graph/RootedTree.hpp
    title: Rooted Tree
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    IGNORE: ''
    IGNORE_IF_GCC: ''
    links:
    - https://www.luogu.com.cn/problem/P4897
  bundledCode: "#line 1 \"test/luogu/P4897_gomory_hu_tree.test.cpp\"\n#define PROBLEM\
    \ \"https://www.luogu.com.cn/problem/P4897\"\n#define IGNORE\n\n#include <cassert>\n\
    #include <bits/stdc++.h>\n#line 2 \"Graph/Graph.hpp\"\n\n#line 2 \"Basic/Type.hpp\"\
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
    \ res;\n    }\n};\n#line 2 \"Graph/RootedTree.hpp\"\n\n#line 4 \"Graph/RootedTree.hpp\"\
    \n\n// children are ordered heavy first, so heavy paths are contiguous in order\n\
    // the subtree of v is order[in[v], out[v])\nstruct RootedTree {\n    int n;\n\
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
    \    return -1;\n}\n#line 2 \"Graph/HLD.hpp\"\n\n#line 4 \"Graph/HLD.hpp\"\n\n\
    // O(n) memory, O(log n) queries\n// a heavy path is the contiguous range [in[top[v]],\
    \ in[tail[top[v]]]] of t.order\nstruct HLD {\n    const RootedTree &t;\n    std::vector<int>\
    \ top, tail;\n\n    HLD(const RootedTree &_t): t(_t), top(t.n), tail(t.n) {\n\
    \        for (int v : t.order) {\n            int p = t.par[v];\n            top[v]\
    \ = p != -1 && t.heavy[p] == v ? top[p] : v;\n            tail[top[v]] = v;\n\
    \        }\n    }\n    HLD(const RootedTree &&) = delete;\n\n    int lca(int u,\
    \ int v) const {\n        while (top[u] != top[v]) {\n            if (t.dpt[top[u]]\
    \ < t.dpt[top[v]]) std::swap(u, v);\n            u = t.par[top[u]];\n        }\n\
    \        return t.dpt[u] < t.dpt[v] ? u : v;\n    }\n    // the k-th ancestor\
    \ of v, -1 if k > dpt[v]\n    int jump(int v, int k) const {\n        if (k >\
    \ t.dpt[v]) return -1;\n        while (t.dpt[v] - t.dpt[top[v]] < k) {\n     \
    \       k -= t.dpt[v] - t.dpt[top[v]] + 1;\n            v = t.par[top[v]];\n \
    \       }\n        return t.order[t.in[v] - k];\n    }\n    // calls f(l, r, up)\
    \ for non-empty ranges [l, r) of in[] covering the path u -> v in order\n    //\
    \ up means the range is walked from r - 1 down to l, i.e. towards the root\n \
    \   // with edge = true, the edge (par[x], x) is represented by in[x] and the\
    \ lca is excluded\n    template<std::invocable<int, int, bool> F>\n    void path(int\
    \ u, int v, bool edge, F f) const {\n        std::vector<std::pair<int, int>>\
    \ down;\n        while (top[u] != top[v]) {\n            if (t.dpt[top[u]] >=\
    \ t.dpt[top[v]])\n                f(t.in[top[u]], t.in[u] + 1, true), u = t.par[top[u]];\n\
    \            else down.emplace_back(t.in[top[v]], t.in[v] + 1), v = t.par[top[v]];\n\
    \        }\n        if (t.dpt[u] >= t.dpt[v]) {\n            if (t.in[v] + edge\
    \ < t.in[u] + 1) f(t.in[v] + edge, t.in[u] + 1, true);\n        } else down.emplace_back(t.in[u]\
    \ + edge, t.in[v] + 1);\n        for (auto [l, r] : down | std::views::reverse)\
    \ f(l, r, false);\n    }\n};\nstatic_assert(LCAWithJump<HLD>);\n#line 2 \"Flow/GomoryHu.hpp\"\
    \n\n#line 2 \"Flow/Dinic.hpp\"\n\n#line 2 \"Flow/FlowNetwork.hpp\"\n\n#line 4\
    \ \"Flow/FlowNetwork.hpp\"\n\n// Dinic, MCMF and the like: g[u] holds edges {to,\
    \ rev, cap, flow, ...}, pos[id] = (u, index in g[u])\ntemplate<typename F>\nconcept\
    \ FlowNetwork = requires(const F &f) {\n    typename F::cap_type;\n    { f.g[0][0].to\
    \ } -> std::convertible_to<int>;\n    { f.g[0][0].cap } -> std::convertible_to<typename\
    \ F::cap_type>;\n    { f.g[0][0].flow } -> std::convertible_to<typename F::cap_type>;\n\
    \    { f.pos[0] } -> std::convertible_to<std::pair<int, int>>;\n};\n\n// arcs\
    \ with positive residual capacity, weighted by it\ntemplate<FlowNetwork F>\nGraph<true,\
    \ typename F::cap_type> residual_graph(const F &f) {\n    Graph<true, typename\
    \ F::cap_type> res(std::ssize(f.g));\n    for (int u = 0; u < std::ssize(f.g);\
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
    \ par[j] = i;\n    }\n    return res;\n}\n#line 2 \"DataStructure/SparseTable.hpp\"\
    \n\ntemplate<typename T, typename Comp = std::less<>>\nstruct SparseTable {\n\
    \    int n, lg;\n    std::vector<T> arr;\n    std::vector<std::vector<int>> tab;\n\
    \    Comp comp;\n    SparseTable(int _n, const std::vector<T> &_arr, Comp _comp\
    \ = Comp()): \n            n(_n), lg(std::__lg(n) + 1), arr(_arr), tab(lg, std::vector<int>(n)),\
    \ comp(_comp) {\n        build();\n    }\n    void build() {\n        std::iota(tab[0].begin(),\
    \ tab[0].end(), 0);\n        for (int i = 1; i < lg; i++) {\n            for (int\
    \ j = 0; j + (1 << i) - 1 < n; j++)\n                tab[i][j] = std::ranges::min(tab[i\
    \ - 1][j], tab[i - 1][j + (1 << (i - 1))], comp,\n                        [&](int\
    \ x){ return arr[x]; });\n        }\n    }\n    // [l, r), returns (index, value)\
    \ of the minimum\n    std::pair<int, T> query(int l, int r) const {\n        assert(l\
    \ < r);\n        int t = std::__lg(r - l);\n        int idx = std::ranges::min(tab[t][l],\
    \ tab[t][r - (1 << t)], comp, \n                [&](int x){ return arr[x]; });\n\
    \        return std::make_pair(idx, arr[idx]);\n    }\n};\n#line 11 \"test/luogu/P4897_gomory_hu_tree.test.cpp\"\
    \n\nint main(){\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\
    \    \n    int n, m;\n    std::cin >> n >> m;\n    n++;\n\n    Graph<false, int>\
    \ g(n);\n    for (int i = 0; i < m; i++) {\n        int u, v, w;\n        std::cin\
    \ >> u >> v >> w;\n        g.add_edge(u, v, w);\n    }\n\n    auto ret = gomory_hu(g);\n\
    \    auto tree = RootedTree(ret);\n    auto hld = HLD(tree);\n\n    std::vector<int>\
    \ par_edge_weight(n);\n    for (int i = 1; i < n; i++) {\n        int id = tree.par_edge[tree.order[i]];\n\
    \        int weight = ret.edges[id].weight;\n        par_edge_weight[i] = weight;\n\
    \    }\n    SparseTable<int> tab(n, par_edge_weight);\n\n    int q;\n    std::cin\
    \ >> q;\n    while (q--) {\n        int u, v;\n        std::cin >> u >> v;\n \
    \       int ans = INT_MAX;\n        hld.path(u, v, true, [&](int l, int r, [[maybe_unused]]\
    \ bool up) {\n            ans = std::min(ans, tab.query(l, r).second);\n     \
    \   });\n        std::cout << ans << \"\\n\";\n    }\n\n}\n"
  code: "#define PROBLEM \"https://www.luogu.com.cn/problem/P4897\"\n#define IGNORE\n\
    \n#include <cassert>\n#include <bits/stdc++.h>\n#include \"Graph/Graph.hpp\"\n\
    #include \"Graph/RootedTree.hpp\"\n#include \"Graph/HLD.hpp\"\n#include \"Flow/GomoryHu.hpp\"\
    \n#include \"DataStructure/SparseTable.hpp\"\n\nint main(){\n    std::ios_base::sync_with_stdio(false);\n\
    \    std::cin.tie(0);\n    \n    int n, m;\n    std::cin >> n >> m;\n    n++;\n\
    \n    Graph<false, int> g(n);\n    for (int i = 0; i < m; i++) {\n        int\
    \ u, v, w;\n        std::cin >> u >> v >> w;\n        g.add_edge(u, v, w);\n \
    \   }\n\n    auto ret = gomory_hu(g);\n    auto tree = RootedTree(ret);\n    auto\
    \ hld = HLD(tree);\n\n    std::vector<int> par_edge_weight(n);\n    for (int i\
    \ = 1; i < n; i++) {\n        int id = tree.par_edge[tree.order[i]];\n       \
    \ int weight = ret.edges[id].weight;\n        par_edge_weight[i] = weight;\n \
    \   }\n    SparseTable<int> tab(n, par_edge_weight);\n\n    int q;\n    std::cin\
    \ >> q;\n    while (q--) {\n        int u, v;\n        std::cin >> u >> v;\n \
    \       int ans = INT_MAX;\n        hld.path(u, v, true, [&](int l, int r, [[maybe_unused]]\
    \ bool up) {\n            ans = std::min(ans, tab.query(l, r).second);\n     \
    \   });\n        std::cout << ans << \"\\n\";\n    }\n\n}\n"
  dependsOn:
  - Graph/Graph.hpp
  - Basic/Type.hpp
  - Graph/RootedTree.hpp
  - Graph/HLD.hpp
  - Flow/GomoryHu.hpp
  - Flow/Dinic.hpp
  - Flow/FlowNetwork.hpp
  - DataStructure/SparseTable.hpp
  isVerificationFile: true
  path: test/luogu/P4897_gomory_hu_tree.test.cpp
  requiredBy: []
  timestamp: '2026-11-28 01:20:04+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/luogu/P4897_gomory_hu_tree.test.cpp
layout: document
redirect_from:
- /verify/test/luogu/P4897_gomory_hu_tree.test.cpp
- /verify/test/luogu/P4897_gomory_hu_tree.test.cpp.html
title: test/luogu/P4897_gomory_hu_tree.test.cpp
---
