---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Basic/Type.hpp
    title: Basic/Type.hpp
  - icon: ':heavy_check_mark:'
    path: Graph/Graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: Graph/RootedTree.hpp
    title: Rooted Tree
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/library_checker/tree/jump_on_tree.test.cpp
    title: test/library_checker/tree/jump_on_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/tree/lca.test.cpp
    title: test/library_checker/tree/lca.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Graph/BinaryLifting.hpp\"\n\n#line 2 \"Graph/RootedTree.hpp\"\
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
    \    return -1;\n}\n#line 4 \"Graph/BinaryLifting.hpp\"\n\n// O(n log n) memory,\
    \ O(log n) queries\nstruct BinaryLifting {\n    const RootedTree &t;\n    int\
    \ lg;\n    // anc[i][v] is the 2^i-th ancestor of v, roots point to themselves\n\
    \    std::vector<std::vector<int>> anc;\n\n    BinaryLifting(const RootedTree\
    \ &_t): t(_t), lg(std::bit_width(unsigned(t.n))), anc(lg, std::vector<int>(t.n))\
    \ {\n        for (int v = 0; v < t.n; v++) anc[0][v] = t.par[v] == -1 ? v : t.par[v];\n\
    \        build();\n    }\n    BinaryLifting(const RootedTree &&) = delete;\n\n\
    \    // fills the table from anc[0], which may be modified to jump elsewhere (lca\
    \ and jump need parents)\n    void build() {\n        for (int i = 1; i < lg;\
    \ i++)\n            for (int v = 0; v < t.n; v++)\n                anc[i][v] =\
    \ anc[i - 1][anc[i - 1][v]];\n    }\n\n    // the farthest u reachable from v\
    \ by jumps such that pred(u) holds\n    // pred(v) must hold, and pred must hold\
    \ on a prefix of the jump chain v, anc[0][v], ...\n    template<std::predicate<int>\
    \ P>\n    int climb(int v, P pred) const {\n        for (int i = lg - 1; i >=\
    \ 0; i--)\n            if (pred(anc[i][v])) v = anc[i][v];\n        return v;\n\
    \    }\n    int lca(int u, int v) const {\n        if (t.is_anc(u, v)) return\
    \ u;\n        return anc[0][climb(u, [&](int x) { return !t.is_anc(x, v); })];\n\
    \    }\n    // the k-th ancestor of v, -1 if k > dpt[v]\n    int jump(int v, int\
    \ k) const {\n        if (k > t.dpt[v]) return -1;\n        for (int i = 0; k;\
    \ i++, k >>= 1)\n            if (k & 1) v = anc[i][v];\n        return v;\n  \
    \  }\n};\nstatic_assert(LCAWithJump<BinaryLifting>);\n"
  code: "#pragma once\n\n#include \"RootedTree.hpp\"\n\n// O(n log n) memory, O(log\
    \ n) queries\nstruct BinaryLifting {\n    const RootedTree &t;\n    int lg;\n\
    \    // anc[i][v] is the 2^i-th ancestor of v, roots point to themselves\n   \
    \ std::vector<std::vector<int>> anc;\n\n    BinaryLifting(const RootedTree &_t):\
    \ t(_t), lg(std::bit_width(unsigned(t.n))), anc(lg, std::vector<int>(t.n)) {\n\
    \        for (int v = 0; v < t.n; v++) anc[0][v] = t.par[v] == -1 ? v : t.par[v];\n\
    \        build();\n    }\n    BinaryLifting(const RootedTree &&) = delete;\n\n\
    \    // fills the table from anc[0], which may be modified to jump elsewhere (lca\
    \ and jump need parents)\n    void build() {\n        for (int i = 1; i < lg;\
    \ i++)\n            for (int v = 0; v < t.n; v++)\n                anc[i][v] =\
    \ anc[i - 1][anc[i - 1][v]];\n    }\n\n    // the farthest u reachable from v\
    \ by jumps such that pred(u) holds\n    // pred(v) must hold, and pred must hold\
    \ on a prefix of the jump chain v, anc[0][v], ...\n    template<std::predicate<int>\
    \ P>\n    int climb(int v, P pred) const {\n        for (int i = lg - 1; i >=\
    \ 0; i--)\n            if (pred(anc[i][v])) v = anc[i][v];\n        return v;\n\
    \    }\n    int lca(int u, int v) const {\n        if (t.is_anc(u, v)) return\
    \ u;\n        return anc[0][climb(u, [&](int x) { return !t.is_anc(x, v); })];\n\
    \    }\n    // the k-th ancestor of v, -1 if k > dpt[v]\n    int jump(int v, int\
    \ k) const {\n        if (k > t.dpt[v]) return -1;\n        for (int i = 0; k;\
    \ i++, k >>= 1)\n            if (k & 1) v = anc[i][v];\n        return v;\n  \
    \  }\n};\nstatic_assert(LCAWithJump<BinaryLifting>);\n"
  dependsOn:
  - Graph/RootedTree.hpp
  - Graph/Graph.hpp
  - Basic/Type.hpp
  isVerificationFile: false
  path: Graph/BinaryLifting.hpp
  requiredBy: []
  timestamp: '2026-11-28 01:00:25+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/tree/lca.test.cpp
  - test/library_checker/tree/jump_on_tree.test.cpp
documentation_of: Graph/BinaryLifting.hpp
layout: document
title: Binary Lifting
---

The ancestor table `anc[i][v]` (the $2^i$-th ancestor of $v$) of a `RootedTree`. It answers LCA and jump queries, and the table is public for problems that need more than that.

```cpp
BinaryLifting(const RootedTree &t);
```

* $O(n \log n)$ time and memory. It keeps a reference to `t`, which must outlive it.
* Roots point to themselves in `anc`.

## Members

| Member | Description |
|---|---|
| `anc[i][v]` | the $2^i$-th ancestor of $v$, roots point to themselves |
| `build()` | refills the table from `anc[0]` |
| `lca(u, v)` | $O(\log n)$, $u$ and $v$ must be in the same tree |
| `jump(v, k)` | the $k$-th ancestor of $v$, $-1$ if $k > $ `dpt[v]`, $O(\log n)$ |
| `climb(v, pred)` | the farthest vertex reachable from $v$ by jumps such that `pred` holds; `pred(v)` must hold and `pred` must hold on a prefix of $v$, `anc[0][v]`, ... |

`BinaryLifting`, `HLD` and `SparseTableLCA` satisfy the concept `LCAImpl` (and the first two `LCAWithJump`), so they work with

```cpp
template<LCAImpl L> int tree_dist(const L &l, int u, int v);
template<LCAWithJump L> int path_kth(const L &l, int u, int v, int k); // -1 if k > dist
```

## Examples

### Example: LCA, distance and the k-th vertex on a path

```cpp
std::vector<std::vector<int>> g(5);
RootedTree t(g);
BinaryLifting bl(t);
int w = bl.lca(3, 4), d = tree_dist(bl, 3, 4), x = path_kth(bl, 3, 4, 1);
```

### Example: the highest ancestor satisfying a monotone condition

In a Kruskal reconstruction tree, weights increase towards the root, so the highest ancestor with weight $\le x$ is found by `climb`.

```cpp
std::vector<int> par{3, 3, 4, 4, -1};
auto t = RootedTree::from_parents(par);
std::vector<int> wei{0, 0, 0, 5, 9};
BinaryLifting bl(t);
int x = 6, top = bl.climb(0, [&](int u) { return wei[u] <= x; });
```

### Example: the minimum on a path to an ancestor

Build another table along `anc`, like `anc` itself.

```cpp
std::vector<std::vector<int>> g(5);
RootedTree t(g);
BinaryLifting bl(t);
std::vector<int> w(t.n); // w[v]: weight of the edge (par[v], v)
std::vector<std::vector<int>> mn(bl.lg, w);
for (int i = 1; i < bl.lg; i++)
    for (int v = 0; v < t.n; v++) mn[i][v] = std::min(mn[i - 1][v], mn[i - 1][bl.anc[i - 1][v]]);
// the minimum over the k edges above v
auto query = [&](int v, int k) {
    int res = INT_MAX;
    for (int i = 0; k; i++, k >>= 1)
        if (k & 1) res = std::min(res, mn[i][v]), v = bl.anc[i][v];
    return res;
};
```

### Example: jumping somewhere other than the parent

`anc[0]` may be changed before calling `build()`; `lca` and `jump` then lose their meaning but `climb` and the table still work.

```cpp
std::vector<std::vector<int>> g(5);
RootedTree t(g);
BinaryLifting bl(t);
for (int v = 0; v < t.n; v++) bl.anc[0][v] = v; // e.g. the highest ancestor within some limit
bl.build();
```
