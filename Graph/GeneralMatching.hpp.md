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
    path: test/library_checker/graph/general_matching.test.cpp
    title: test/library_checker/graph/general_matching.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Graph/GeneralMatching.hpp\"\n\n#line 2 \"Graph/Graph.hpp\"\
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
    \ res;\n    }\n};\n#line 4 \"Graph/GeneralMatching.hpp\"\n\n// maximum matching\
    \ on a general graph by Edmonds' blossom algorithm, O(V^3)\n// augment and solve\
    \ continue from the current matching, so edges can be added to g in between\n\
    template<typename W>\nstruct GeneralMatching {\n    const Graph<false, W> &g;\n\
    \    int n;\n    // partner, -1 if unmatched; mate_edge[v] is the id of the matched\
    \ edge of v\n    std::vector<int> mate, mate_edge;\n    int size = 0;\n\n    GeneralMatching(const\
    \ Graph<false, W> &_g): g(_g), n(g.n()), mate(n, -1), mate_edge(n, -1),\n    \
    \        fa(n), label(n), vis(n), pre(n), pre_edge(n) {}\n    GeneralMatching(const\
    \ Graph<false, W> &&) = delete;\n\n    bool is_matched(int eid) const { return\
    \ mate_edge[g.edges[eid].from] == eid; }\n    // adds edge eid to the matching,\
    \ its endpoints must be distinct and unmatched\n    void match(int eid) {\n  \
    \      int u = g.edges[eid].from, v = g.edges[eid].to;\n        assert(u != v\
    \ && mate[u] == -1 && mate[v] == -1);\n        mate[u] = v, mate[v] = u, mate_edge[u]\
    \ = mate_edge[v] = eid, size++;\n    }\n    // removes edge eid from the matching,\
    \ it must be matched\n    void unmatch(int eid) {\n        int u = g.edges[eid].from,\
    \ v = g.edges[eid].to;\n        assert(mate_edge[u] == eid);\n        mate[u]\
    \ = mate[v] = mate_edge[u] = mate_edge[v] = -1, size--;\n    }\n    // one search\
    \ from an unmatched r, O(V + E) up to blossom contraction; whether the matching\
    \ grew\n    bool augment(int r) {\n        if (mate[r] != -1 || !search(r, true))\
    \ return false;\n        size++;\n        return true;\n    }\n    // a single\
    \ pass suffices: a vertex without an augmenting path never gets one later\n  \
    \  int solve() {\n        for (int v = 0; v < n; v++) augment(v);\n        return\
    \ size;\n    }\n\n    // alternating paths start at s, which must be unmatched,\
    \ with an unmatched edge;\n    // even[v]: there is one of even length (ending\
    \ with a matched edge, or v = s)\n    // odd[v]: there is one of odd length (ending\
    \ with an unmatched edge);\n    // an augmenting path from s to t exists iff t\
    \ is unmatched and odd[t]\n    struct Reach { std::vector<bool> even, odd; };\n\
    \    Reach alternating_reach(int s) {\n        assert(mate[s] == -1);\n      \
    \  search(s, false);\n        Reach res{std::vector<bool>(n), std::vector<bool>(n)};\n\
    \        for (int v = 0; v < n; v++) {\n            res.even[v] = label[v] ==\
    \ 0;\n            // inside a blossom both parities are possible, except at its\
    \ base\n            res.odd[v] = label[v] == 1 || (label[v] == 0 && find(v) !=\
    \ v);\n        }\n        return res;\n    }\n\nprivate:\n    // fa: union-find\
    \ to the base of the blossom; label: -1 unreached, 0 outer (even), 1 inner (odd)\n\
    \    std::vector<int> fa, label, vis, pre, pre_edge, q;\n    int stamp = 0;\n\n\
    \    int find(int v) { return fa[v] == v ? v : fa[v] = find(fa[v]); }\n    int\
    \ lca(int x, int y) {\n        stamp++, x = find(x), y = find(y);\n        for\
    \ (;; std::swap(x, y))\n            if (x != -1) {\n                if (vis[x]\
    \ == stamp) return x;\n                vis[x] = stamp;\n                x = mate[x]\
    \ == -1 ? -1 : find(pre[mate[x]]);\n            }\n    }\n    // contracts the\
    \ path from x up to the base l, entering it through edge eid from y\n    void\
    \ blossom(int x, int y, int eid, int l) {\n        while (find(x) != l) {\n  \
    \          pre[x] = y, pre_edge[x] = eid, y = mate[x];\n            if (label[y]\
    \ == 1) label[y] = 0, q.push_back(y);\n            for (int z : {x, y})\n    \
    \            if (fa[z] == z) fa[z] = l;\n            eid = pre_edge[y], x = pre[y];\n\
    \        }\n    }\n    // with apply, stops at the first augmenting path and applies\
    \ it;\n    // otherwise unmatched vertices are only labeled and the search runs\
    \ to the end\n    bool search(int r, bool apply) {\n        std::iota(fa.begin(),\
    \ fa.end(), 0);\n        std::ranges::fill(label, -1);\n        q.assign(1, r),\
    \ label[r] = 0;\n        for (int i = 0; i < std::ssize(q); i++) {\n         \
    \   int x = q[i];\n            for (auto [u, eid] : g[x]) {\n                if\
    \ (u == x) continue;\n                if (label[u] == -1) {\n                \
    \    pre[u] = x, pre_edge[u] = eid, label[u] = 1;\n                    if (mate[u]\
    \ == -1) {\n                        if (!apply) continue;\n                  \
    \      for (int a = u, b = x;;) {\n                            int last = mate[b];\n\
    \                            mate[a] = b, mate[b] = a, mate_edge[a] = mate_edge[b]\
    \ = pre_edge[a];\n                            if (last == -1) break;\n       \
    \                     a = last, b = pre[a];\n                        }\n     \
    \                   return true;\n                    }\n                    label[mate[u]]\
    \ = 0, q.push_back(mate[u]);\n                } else if (label[u] == 0 && find(u)\
    \ != find(x)) {\n                    int l = lca(u, x);\n                    blossom(x,\
    \ u, eid, l), blossom(u, x, eid, l);\n                }\n            }\n     \
    \   }\n        return false;\n    }\n};\n"
  code: "#pragma once\n\n#include \"Graph.hpp\"\n\n// maximum matching on a general\
    \ graph by Edmonds' blossom algorithm, O(V^3)\n// augment and solve continue from\
    \ the current matching, so edges can be added to g in between\ntemplate<typename\
    \ W>\nstruct GeneralMatching {\n    const Graph<false, W> &g;\n    int n;\n  \
    \  // partner, -1 if unmatched; mate_edge[v] is the id of the matched edge of\
    \ v\n    std::vector<int> mate, mate_edge;\n    int size = 0;\n\n    GeneralMatching(const\
    \ Graph<false, W> &_g): g(_g), n(g.n()), mate(n, -1), mate_edge(n, -1),\n    \
    \        fa(n), label(n), vis(n), pre(n), pre_edge(n) {}\n    GeneralMatching(const\
    \ Graph<false, W> &&) = delete;\n\n    bool is_matched(int eid) const { return\
    \ mate_edge[g.edges[eid].from] == eid; }\n    // adds edge eid to the matching,\
    \ its endpoints must be distinct and unmatched\n    void match(int eid) {\n  \
    \      int u = g.edges[eid].from, v = g.edges[eid].to;\n        assert(u != v\
    \ && mate[u] == -1 && mate[v] == -1);\n        mate[u] = v, mate[v] = u, mate_edge[u]\
    \ = mate_edge[v] = eid, size++;\n    }\n    // removes edge eid from the matching,\
    \ it must be matched\n    void unmatch(int eid) {\n        int u = g.edges[eid].from,\
    \ v = g.edges[eid].to;\n        assert(mate_edge[u] == eid);\n        mate[u]\
    \ = mate[v] = mate_edge[u] = mate_edge[v] = -1, size--;\n    }\n    // one search\
    \ from an unmatched r, O(V + E) up to blossom contraction; whether the matching\
    \ grew\n    bool augment(int r) {\n        if (mate[r] != -1 || !search(r, true))\
    \ return false;\n        size++;\n        return true;\n    }\n    // a single\
    \ pass suffices: a vertex without an augmenting path never gets one later\n  \
    \  int solve() {\n        for (int v = 0; v < n; v++) augment(v);\n        return\
    \ size;\n    }\n\n    // alternating paths start at s, which must be unmatched,\
    \ with an unmatched edge;\n    // even[v]: there is one of even length (ending\
    \ with a matched edge, or v = s)\n    // odd[v]: there is one of odd length (ending\
    \ with an unmatched edge);\n    // an augmenting path from s to t exists iff t\
    \ is unmatched and odd[t]\n    struct Reach { std::vector<bool> even, odd; };\n\
    \    Reach alternating_reach(int s) {\n        assert(mate[s] == -1);\n      \
    \  search(s, false);\n        Reach res{std::vector<bool>(n), std::vector<bool>(n)};\n\
    \        for (int v = 0; v < n; v++) {\n            res.even[v] = label[v] ==\
    \ 0;\n            // inside a blossom both parities are possible, except at its\
    \ base\n            res.odd[v] = label[v] == 1 || (label[v] == 0 && find(v) !=\
    \ v);\n        }\n        return res;\n    }\n\nprivate:\n    // fa: union-find\
    \ to the base of the blossom; label: -1 unreached, 0 outer (even), 1 inner (odd)\n\
    \    std::vector<int> fa, label, vis, pre, pre_edge, q;\n    int stamp = 0;\n\n\
    \    int find(int v) { return fa[v] == v ? v : fa[v] = find(fa[v]); }\n    int\
    \ lca(int x, int y) {\n        stamp++, x = find(x), y = find(y);\n        for\
    \ (;; std::swap(x, y))\n            if (x != -1) {\n                if (vis[x]\
    \ == stamp) return x;\n                vis[x] = stamp;\n                x = mate[x]\
    \ == -1 ? -1 : find(pre[mate[x]]);\n            }\n    }\n    // contracts the\
    \ path from x up to the base l, entering it through edge eid from y\n    void\
    \ blossom(int x, int y, int eid, int l) {\n        while (find(x) != l) {\n  \
    \          pre[x] = y, pre_edge[x] = eid, y = mate[x];\n            if (label[y]\
    \ == 1) label[y] = 0, q.push_back(y);\n            for (int z : {x, y})\n    \
    \            if (fa[z] == z) fa[z] = l;\n            eid = pre_edge[y], x = pre[y];\n\
    \        }\n    }\n    // with apply, stops at the first augmenting path and applies\
    \ it;\n    // otherwise unmatched vertices are only labeled and the search runs\
    \ to the end\n    bool search(int r, bool apply) {\n        std::iota(fa.begin(),\
    \ fa.end(), 0);\n        std::ranges::fill(label, -1);\n        q.assign(1, r),\
    \ label[r] = 0;\n        for (int i = 0; i < std::ssize(q); i++) {\n         \
    \   int x = q[i];\n            for (auto [u, eid] : g[x]) {\n                if\
    \ (u == x) continue;\n                if (label[u] == -1) {\n                \
    \    pre[u] = x, pre_edge[u] = eid, label[u] = 1;\n                    if (mate[u]\
    \ == -1) {\n                        if (!apply) continue;\n                  \
    \      for (int a = u, b = x;;) {\n                            int last = mate[b];\n\
    \                            mate[a] = b, mate[b] = a, mate_edge[a] = mate_edge[b]\
    \ = pre_edge[a];\n                            if (last == -1) break;\n       \
    \                     a = last, b = pre[a];\n                        }\n     \
    \                   return true;\n                    }\n                    label[mate[u]]\
    \ = 0, q.push_back(mate[u]);\n                } else if (label[u] == 0 && find(u)\
    \ != find(x)) {\n                    int l = lca(u, x);\n                    blossom(x,\
    \ u, eid, l), blossom(u, x, eid, l);\n                }\n            }\n     \
    \   }\n        return false;\n    }\n};\n"
  dependsOn:
  - Graph/Graph.hpp
  - Basic/Type.hpp
  isVerificationFile: false
  path: Graph/GeneralMatching.hpp
  requiredBy: []
  timestamp: '2026-11-28 01:00:29+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/graph/general_matching.test.cpp
documentation_of: Graph/GeneralMatching.hpp
layout: document
title: General Matching
---

Maximum matching on a general (not necessarily bipartite) graph by Edmonds' blossom algorithm, and alternating path reachability.

```cpp
template<typename W> GeneralMatching(const Graph<false, W> &g);
```

* It keeps a reference to `g`, which must outlive it. Weights are ignored; see [WeightedGeneralMatching](WeightedGeneralMatching.hpp.html) for those.
* Edges may be added to `g` at any time; `augment` and `solve` continue from the current matching.
* $O(V^3)$ for `solve`.

## Members

| Member | Description |
|---|---|
| `mate[v]` | the partner, $-1$ if unmatched |
| `mate_edge[v]` | the id of the matched edge of $v$, $-1$ if unmatched |
| `size` | the size of the current matching |
| `augment(r)` | one augmenting path search from an unmatched $r$; returns whether the matching grew |
| `solve()` | augments to a maximum matching, returns `size` |
| `is_matched(eid)` | whether edge `eid` is in the matching |
| `match(eid)` | adds edge `eid` to the matching; its endpoints must be distinct and unmatched |
| `unmatch(eid)` | removes edge `eid` from the matching; it must be matched |
| `alternating_reach(s)` | for an unmatched $s$: which vertices alternating paths from $s$ reach, see below |

## Alternating paths

An alternating path from an unmatched vertex $s$ starts with an unmatched edge, then alternates between matched and unmatched edges, and visits no vertex twice. `alternating_reach(s)` returns `even` and `odd`:

* `even[v]`: there is such a path of even length to $v$, i.e. ending with a matched edge (or $v = s$);
* `odd[v]`: there is one of odd length, i.e. ending with an unmatched edge.

In particular there is an augmenting path from $s$ to $t \ne s$ iff $t$ is unmatched and `odd[t]`. The matching need not be maximum, and it is not changed.

It runs the blossom search from $s$ to the end without augmenting. Outer vertices are exactly those with an even path; a vertex has an odd path iff it is inner, or it is outer and not the base of its blossom: going around the odd cycle of a blossom either way gives both parities, except at the base, which can only be entered through its stem. $O(V + E)$ up to blossom contraction.

## Examples

### Example: a maximum matching

```cpp
int n, m;
std::cin >> n >> m;
Graph<false> g(n);
for (int i = 0; i < m; i++) {
    int u, v;
    std::cin >> u >> v;
    g.add_edge(u, v);
}
GeneralMatching gm(g);
std::cout << gm.solve() << "\n";
for (int v = 0; v < n; v++)
    if (v < gm.mate[v]) std::cout << v << " " << gm.mate[v] << "\n";
```

### Example: alternating paths on a given matching

```cpp
Graph<false> g(4);
g.add_edge(0, 1);
int e = g.add_edge(1, 2);
g.add_edge(2, 3);
GeneralMatching gm(g);
gm.match(e);                         // 1 - 2 is matched
auto reach = gm.alternating_reach(0);
bool aug = reach.odd[3];             // 0 - 1 = 2 - 3 is augmenting
gm.solve();                          // continues from the given matching
```

### Example: parities inside a blossom

The triangle $0, 1, 2$ with $1 - 2$ matched is a blossom whose base is $s = 0$: vertices $1$ and $2$ get both parities, but the base only the even one.

```cpp
Graph<false> g(5);
g.add_edge(1, 2), g.add_edge(3, 4), g.add_edge(0, 1), g.add_edge(0, 2), g.add_edge(2, 3);
GeneralMatching gm(g);
gm.augment(1), gm.augment(3); // matches 1 - 2 and 3 - 4
auto [even, odd] = gm.alternating_reach(0);
// even: 0 1 2 4, odd: 1 2 3
for (int v = 0; v < 5; v++) std::cout << v << ": " << even[v] << odd[v] << "\n";
```

### Example: vertices that are unmatched in some maximum matching

After `solve`, $v$ is unmatched in some maximum matching iff it is unmatched or has an even alternating path from an unmatched vertex (the set $D$ of the Gallai-Edmonds decomposition).

```cpp
Graph<false> g(5);
g.add_edge(0, 1), g.add_edge(1, 2), g.add_edge(2, 3), g.add_edge(3, 4), g.add_edge(4, 2);
GeneralMatching gm(g);
gm.solve();
std::vector<bool> can_miss(g.n());
for (int s = 0; s < g.n(); s++) {
    if (gm.mate[s] != -1) continue;
    auto reach = gm.alternating_reach(s);
    for (int v = 0; v < g.n(); v++) can_miss[v] = can_miss[v] || reach.even[v];
}
// can_miss: 1 0 1 1 1, vertex 1 is in every maximum matching
```
