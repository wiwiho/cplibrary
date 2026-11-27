---
data:
  _extendedDependsOn:
  - icon: ':question:'
    path: Basic/Type.hpp
    title: Basic/Type.hpp
  - icon: ':question:'
    path: DataStructure/SparseTable.hpp
    title: Sparse Table
  - icon: ':question:'
    path: Graph/Graph.hpp
    title: Graph
  - icon: ':question:'
    path: Graph/RootedTree.hpp
    title: Rooted Tree
  - icon: ':question:'
    path: Graph/SparseTableLCA.hpp
    title: LCA by Sparse Table
  - icon: ':question:'
    path: String/Automaton.hpp
    title: Automaton
  - icon: ':x:'
    path: String/AutomatonGraph.hpp
    title: Automaton Graph
  - icon: ':question:'
    path: String/KMP.hpp
    title: KMP
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: true
  _pathExtension: cpp
  _verificationStatusIcon: ':x:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    IGNORE: ''
    IGNORE_IF_GCC: ''
    links:
    - https://www.luogu.com.cn/problem/P5829
  bundledCode: "#line 1 \"test/luogu/P5829_failure_tree.test.cpp\"\n#define PROBLEM\
    \ \"https://www.luogu.com.cn/problem/P5829\"\n#define IGNORE\n\n#include <cassert>\n\
    #include <bits/stdc++.h>\n#line 2 \"String/KMP.hpp\"\n\n#line 2 \"String/Automaton.hpp\"\
    \n\n// transitions of one automaton state, -1 if absent\ntemplate<typename N>\n\
    concept NextTable = std::default_initializable<N> && requires(N &n, const N &cn,\
    \ typename N::Char c, int v) {\n    { cn.get(c) } -> std::same_as<int>;\n    n.set(c,\
    \ v);\n    cn.for_each([](typename N::Char, int) {});\n};\n\n// characters in\
    \ [base, base + K)\ntemplate<int K, int base = 'a'>\nstruct ArrayNext {\n    using\
    \ Char = int;\n    std::array<int, K> a;\n    ArrayNext() { a.fill(-1); }\n  \
    \  int get(Char c) const { return a[c - base]; }\n    void set(Char c, int v)\
    \ { a[c - base] = v; }\n    // f(c, v) in increasing order of c\n    void for_each(auto\
    \ f) const {\n        for (int i = 0; i < K; i++)\n            if (a[i] != -1)\
    \ f(base + i, a[i]);\n    }\n};\n\ntemplate<typename Key = int>\nstruct MapNext\
    \ {\n    using Char = Key;\n    std::map<Key, int> m;\n    int get(const Key &c)\
    \ const {\n        auto it = m.find(c);\n        return it == m.end() ? -1 : it->second;\n\
    \    }\n    void set(const Key &c, int v) { m[c] = v; }\n    // f(c, v) in increasing\
    \ order of c\n    void for_each(auto f) const {\n        for (auto &[c, v] : m)\
    \ f(c, v);\n    }\n};\n\n// states are 0..size()-1 with root 0, go(v, c) is the\
    \ next state or -1\ntemplate<typename A>\nconcept Automaton = requires(const A\
    \ &a, int v, const typename A::Char &c) {\n    { a.size() } -> std::same_as<int>;\n\
    \    { a.go(v, c) } -> std::same_as<int>;\n};\n// link[v] is the fail / suffix\
    \ link, -1 for the root\ntemplate<typename A>\nconcept LinkedAutomaton = Automaton<A>\
    \ && requires(const A &a) {\n    { a.link } -> std::convertible_to<const std::vector<int>\
    \ &>;\n};\n// next[v] stores the transitions of v\ntemplate<typename A>\nconcept\
    \ TableAutomaton = Automaton<A> && NextTable<std::ranges::range_value_t<decltype(A::next)>>;\n\
    \nusing Lower = ArrayNext<26, 'a'>;\nusing Upper = ArrayNext<26, 'A'>;\nusing\
    \ Digit = ArrayNext<10, '0'>;\n#line 4 \"String/KMP.hpp\"\n\n// states are matched\
    \ lengths 0..n\n// link[i] is the longest proper border of s[0, i), link[0] =\
    \ -1\ntemplate<typename S = std::string>\nstruct KMP {\n    using Char = std::ranges::range_value_t<S>;\n\
    \    S s;\n    int n;\n    std::vector<int> link;\n    KMP(const S &_s): s(_s),\
    \ n(std::ssize(s)), link(n + 1, -1) {\n        for (int i = 0; i < n; i++) {\n\
    \            int k = link[i];\n            while (k != -1 && s[k] != s[i]) k =\
    \ link[k];\n            link[i + 1] = k + 1;\n        }\n    }\n\n    int size()\
    \ const { return n + 1; }\n    // the state after reading c in state st, n means\
    \ a full match\n    int go(int st, const Char &c) const {\n        if (st == n)\
    \ st = link[n];\n        while (st != -1 && s[st] != c) st = link[st];\n     \
    \   return st + 1;\n    }\n    // starting positions of the occurrences of s in\
    \ t\n    std::vector<int> match(const auto &t) const {\n        assert(n > 0);\n\
    \        std::vector<int> res;\n        for (int i = 0, st = 0; i < std::ssize(t);\
    \ i++)\n            if ((st = go(st, t[i])) == n) res.push_back(i - n + 1);\n\
    \        return res;\n    }\n};\nstatic_assert(LinkedAutomaton<KMP<>>);\n#line\
    \ 2 \"String/AutomatonGraph.hpp\"\n\n#line 2 \"Graph/RootedTree.hpp\"\n\n#line\
    \ 2 \"Graph/Graph.hpp\"\n\n#line 2 \"Basic/Type.hpp\"\n\nstruct Empty {};\n#line\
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
    \    return -1;\n}\n#line 5 \"String/AutomatonGraph.hpp\"\n\n// the tree of a.link,\
    \ rooted at 0\nRootedTree link_tree(const LinkedAutomaton auto &a) {\n    return\
    \ RootedTree::from_parents(a.link);\n}\n\n// an edge v -> u with weight c for\
    \ every transition\ntemplate<TableAutomaton A>\nGraph<true, typename A::Char>\
    \ transition_graph(const A &a) {\n    Graph<true, typename A::Char> g(a.size());\n\
    \    for (int v = 0; v < a.size(); v++)\n        a.next[v].for_each([&](auto c,\
    \ int u) { g.add_edge(v, u, c); });\n    return g;\n}\n#line 2 \"Graph/SparseTableLCA.hpp\"\
    \n\n#line 2 \"DataStructure/SparseTable.hpp\"\n\ntemplate<typename T, typename\
    \ Comp = std::less<>>\nstruct SparseTable {\n    int n, lg;\n    std::vector<T>\
    \ arr;\n    std::vector<std::vector<int>> tab;\n    Comp comp;\n    SparseTable(int\
    \ _n, const std::vector<T> &_arr, Comp _comp = Comp()): \n            n(_n), lg(std::__lg(n)\
    \ + 1), arr(_arr), tab(lg, std::vector<int>(n)), comp(_comp) {\n        build();\n\
    \    }\n    void build() {\n        std::iota(tab[0].begin(), tab[0].end(), 0);\n\
    \        for (int i = 1; i < lg; i++) {\n            for (int j = 0; j + (1 <<\
    \ i) - 1 < n; j++)\n                tab[i][j] = std::ranges::min(tab[i - 1][j],\
    \ tab[i - 1][j + (1 << (i - 1))], comp,\n                        [&](int x){ return\
    \ arr[x]; });\n        }\n    }\n    // [l, r), returns (index, value) of the\
    \ minimum\n    std::pair<int, T> query(int l, int r) const {\n        assert(l\
    \ < r);\n        int t = std::__lg(r - l);\n        int idx = std::ranges::min(tab[t][l],\
    \ tab[t][r - (1 << t)], comp, \n                [&](int x){ return arr[x]; });\n\
    \        return std::make_pair(idx, arr[idx]);\n    }\n};\n#line 5 \"Graph/SparseTableLCA.hpp\"\
    \n\n// O(n log n) memory, O(1) lca, no jump\nstruct SparseTableLCA {\n    const\
    \ RootedTree &t;\n    // values are in[par[order[k]]]\n    SparseTable<int> st;\n\
    \n    SparseTableLCA(const RootedTree &_t): t(_t), st(t.n, [&] {\n        std::vector<int>\
    \ val(t.n);\n        for (int k = 0; k < t.n; k++) {\n            int p = t.par[t.order[k]];\n\
    \            val[k] = p == -1 ? k : t.in[p];\n        }\n        return val;\n\
    \    }()) {}\n    SparseTableLCA(const RootedTree &&) = delete;\n\n    int lca(int\
    \ u, int v) const {\n        if (u == v) return u;\n        auto [l, r] = std::minmax(t.in[u],\
    \ t.in[v]);\n        return t.order[st.query(l + 1, r + 1).second];\n    }\n};\n\
    static_assert(LCAImpl<SparseTableLCA>);\n#line 9 \"test/luogu/P5829_failure_tree.test.cpp\"\
    \n\nint main() {\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\
    \n    std::string s;\n    int m;\n    std::cin >> s >> m;\n    KMP kmp(s);\n \
    \   RootedTree t = link_tree(kmp);\n    SparseTableLCA lca(t);\n    while (m--)\
    \ {\n        int p, q;\n        std::cin >> p >> q;\n        // a border of a\
    \ prefix is a proper ancestor in the border tree\n        int w = lca.lca(kmp.link[p],\
    \ kmp.link[q]);\n        std::cout << w << \"\\n\";\n    }\n}\n"
  code: "#define PROBLEM \"https://www.luogu.com.cn/problem/P5829\"\n#define IGNORE\n\
    \n#include <cassert>\n#include <bits/stdc++.h>\n#include \"String/KMP.hpp\"\n\
    #include \"String/AutomatonGraph.hpp\"\n#include \"Graph/SparseTableLCA.hpp\"\n\
    \nint main() {\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\
    \n    std::string s;\n    int m;\n    std::cin >> s >> m;\n    KMP kmp(s);\n \
    \   RootedTree t = link_tree(kmp);\n    SparseTableLCA lca(t);\n    while (m--)\
    \ {\n        int p, q;\n        std::cin >> p >> q;\n        // a border of a\
    \ prefix is a proper ancestor in the border tree\n        int w = lca.lca(kmp.link[p],\
    \ kmp.link[q]);\n        std::cout << w << \"\\n\";\n    }\n}\n"
  dependsOn:
  - String/KMP.hpp
  - String/Automaton.hpp
  - String/AutomatonGraph.hpp
  - Graph/RootedTree.hpp
  - Graph/Graph.hpp
  - Basic/Type.hpp
  - Graph/SparseTableLCA.hpp
  - DataStructure/SparseTable.hpp
  isVerificationFile: true
  path: test/luogu/P5829_failure_tree.test.cpp
  requiredBy: []
  timestamp: '2026-11-28 01:50:57+08:00'
  verificationStatus: TEST_WRONG_ANSWER
  verifiedWith: []
documentation_of: test/luogu/P5829_failure_tree.test.cpp
layout: document
redirect_from:
- /verify/test/luogu/P5829_failure_tree.test.cpp
- /verify/test/luogu/P5829_failure_tree.test.cpp.html
title: test/luogu/P5829_failure_tree.test.cpp
---
