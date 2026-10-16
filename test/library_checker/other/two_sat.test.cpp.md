---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Basic/Type.hpp
    title: Basic/Type.hpp
  - icon: ':heavy_check_mark:'
    path: Graph/2SAT.hpp
    title: Graph/2SAT.hpp
  - icon: ':heavy_check_mark:'
    path: Graph/Graph.hpp
    title: Graph/Graph.hpp
  - icon: ':heavy_check_mark:'
    path: Graph/SCC.hpp
    title: Graph/SCC.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/two_sat
    links:
    - https://judge.yosupo.jp/problem/two_sat
  bundledCode: "#line 1 \"test/library_checker/other/two_sat.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/two_sat\"\n\n#include <cassert>\n#include\
    \ <bits/stdc++.h>\n#line 2 \"Graph/SCC.hpp\"\n\n#line 2 \"Graph/Graph.hpp\"\n\n\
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
    \ directed = true, typename EdgeWeight = void, typename VertexWeight = void>\n\
    struct Graph {\n    static constexpr bool has_edge_weight = !std::is_void_v<EdgeWeight>;\n\
    \    static constexpr bool has_vertex_weight = !std::is_void_v<VertexWeight>;\n\
    \    using Edge = GraphEdge<EdgeWeight>;\n\n    std::vector<std::vector<std::pair<int,\
    \ int>>> g;\n    std::vector<Edge> edges;\n    [[no_unique_address]] std::conditional_t<has_vertex_weight,\
    \ std::vector<VertexWeight>, Empty> vertex_weight;\n    Graph(int _n = 0): g(_n)\
    \ {\n        if constexpr (has_vertex_weight) vertex_weight.resize(_n);\n    }\n\
    \    int n() const { return g.size(); }\n    int m() const { return edges.size();\
    \ }\n    int opposite(int u, int eid) const { return edges[eid].from ^ edges[eid].to\
    \ ^ u; }\n\n    const Edge &get_edge(int eid) const { return edges[eid]; }\n \
    \   const auto &get_vertex_weight(int v) const requires (has_vertex_weight) {\n\
    \        return vertex_weight[v];\n    }\n    void set_vertex_weight(int v, const\
    \ auto &weight) requires (has_vertex_weight) {\n        vertex_weight[v] = weight;\n\
    \    }\n\n    void add_edge(int from, int to) {\n        g[from].emplace_back(to,\
    \ edges.size());\n        if constexpr (!directed) g[to].emplace_back(from, edges.size());\n\
    \        edges.emplace_back(from, to);\n    }\n    void add_edge(int from, int\
    \ to, const auto &w) requires (has_edge_weight) {\n        g[from].emplace_back(to,\
    \ edges.size());\n        if constexpr (!directed) g[to].emplace_back(from, edges.size());\n\
    \        edges.emplace_back(from, to, w);\n    }\n    void add_edge(const Edge\
    \ &e) {\n        if constexpr (has_edge_weight) add_edge(e.from, e.to, e.weight);\n\
    \        else add_edge(e.from, e.to);\n    }\n    void pop_edge() {\n        g[edges.back().from].pop_back();\n\
    \        if constexpr (!directed) g[edges.back().to].pop_back();\n        edges.pop_back();\n\
    \    }\n\n    const std::vector<std::pair<int, int>> &operator[](int v) const\
    \ {\n        return g[v];\n    }\n\n    std::vector<int> in_degree() const {\n\
    \        std::vector<int> res(n());\n        for (auto &e : edges) {\n       \
    \     if constexpr (!directed) res[e.from]++;\n            res[e.to]++;\n    \
    \    }\n        return res;\n    }\n    std::vector<int> out_degree() const {\n\
    \        std::vector<int> res(n());\n        for (auto &e : edges) {\n       \
    \     if constexpr (!directed) res[e.to]++;\n            res[e.from]++;\n    \
    \    }\n        return res;\n    }\n    \n    Graph reversed() const {\n     \
    \   Graph res(n());\n        for (auto &e : edges)\n            res.add_edge(e.reversed());\n\
    \        if constexpr (has_vertex_weight) \n            for (int i = 0; i < n();\
    \ i++)\n                res.set_vertex_weight(i, get_vertex_weight(i));\n    \
    \    return res;\n    }\n\n    Graph<true, EdgeWeight, VertexWeight> oriented(const\
    \ std::vector<int> &rk) const requires (!directed) {\n        Graph<true, EdgeWeight,\
    \ VertexWeight> res(n());\n        for (auto &e : edges)\n            if (rk[e.from]\
    \ < rk[e.to]) res.add_edge(e);\n            else res.add_edge(e.reversed());\n\
    \        return res;\n    }\n\n    Graph induced(const std::vector<int> &subset)\
    \ const {\n        std::vector<int> idx(n(), -1);\n        for (int cnt = 0; int\
    \ i : subset) idx[i] = cnt++;\n        Graph res(std::ssize(subset));\n      \
    \  for (auto e : edges) {\n            e.from = idx[e.from], e.to = idx[e.to];\n\
    \            if (e.to == -1 || e.from == -1) continue;\n            res.add_edge(e);\n\
    \        }\n        return res;\n    }\n};\n#line 4 \"Graph/SCC.hpp\"\n\nstruct\
    \ SCC { // index should be in reversed topo order\n    int n, cnt = 0;\n    std::vector<int>\
    \ scc;\n    SCC(int _n = 0): n(_n), scc(n, -1) {}\n    int &operator[](int v)\
    \ {\n        return scc[v];\n    }\n    int operator[](int v) const {\n      \
    \  return scc[v];\n    }\n    std::vector<std::vector<int>> components() {\n \
    \       std::vector<std::vector<int>> res(cnt);\n        for (int i = 0; i < n;\
    \ i++)\n            res[scc[i]].emplace_back(i);\n        return res;\n    }\n\
    };\n\ntemplate<typename EW, typename VW>\nSCC tarjan_SCC(const Graph<true, EW,\
    \ VW> &g) {\n    int n = g.n();\n    std::vector<int> in(n, -1), low(n), stk;\n\
    \    std::vector<bool> instk(n);\n    SCC scc(n);\n    int ts = 0, cnt = 0;\n\
    \    auto dfs1 = [&](auto self, int now) -> void {\n        stk.emplace_back(now);\
    \ instk[now] = true;\n        in[now] = low[now] = ts++;\n        for (auto [i,\
    \ _] : g[now]) {\n            if (in[i] == -1)\n                self(self, i),\
    \ low[now] = std::min(low[now], low[i]);\n            else if (instk[i] && in[i]\
    \ < in[now])\n                low[now] = std::min(low[now], in[i]);\n        }\n\
    \        if (low[now] == in[now]) {\n            for (; stk.back() != now; stk.pop_back())\n\
    \                scc[stk.back()] = cnt, instk[stk.back()] = false;\n         \
    \   scc[now] = cnt++, instk[now] = false, stk.pop_back();\n        }\n    };\n\
    \    for (int i = 0; i < n; i++)\n        if (in[i] == -1) dfs1(dfs1, i);\n  \
    \  scc.cnt = cnt;\n    return scc;\n}\n#line 3 \"Graph/2SAT.hpp\"\n\nstruct SAT\
    \ {\n    int n;\n    std::vector<bool> istrue;\n    Graph<true> g;\n    SAT(int\
    \ _n): n(_n), istrue(n + n), g(n + n) {}\n    int neg(int a) {\n        return\
    \ a >= n ? a - n : a + n;\n    }\n    void add_clause(int a, int b) {\n      \
    \  g.add_edge(neg(a), b), g.add_edge(neg(b), a);\n    }\n    void add_imply(int\
    \ a, int b) {\n        g.add_edge(a, b), g.add_edge(neg(b), neg(a));\n    }\n\
    \    void ensure_true(int a) {\n        g.add_edge(neg(a), a);\n    }\n    bool\
    \ solve() {\n        SCC scc = tarjan_SCC(g);\n        for (int i = 0; i < n;\
    \ ++i) {\n            if (scc[i] == scc[i + n]) return false;\n            istrue[i]\
    \ = scc[i] < scc[i + n];\n            istrue[i + n] = !istrue[i];\n        }\n\
    \        return true;\n    }\n};\n#line 6 \"test/library_checker/other/two_sat.test.cpp\"\
    \n\nint main(){\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\
    \n    std::string s;\n    int n, m;\n    std::cin >> s >> s >> n >> m;\n    \n\
    \    SAT sat(n);\n    for (int i = 0; i < m; i++) {\n        int a, b, _;\n  \
    \      std::cin >> a >> b >> _;\n        a = a < 0 ? sat.neg(-a - 1) : a - 1;\n\
    \        b = b < 0 ? sat.neg(-b - 1) : b - 1;\n        sat.add_clause(a, b);\n\
    \    }\n    bool ret = sat.solve();\n    if (!ret) {\n        std::cout << \"\
    s UNSATISFIABLE\\n\";\n        return 0;\n    }\n\n    std::cout << \"s SATISFIABLE\\\
    n\";\n    std::cout << \"v \";\n    for (int i = 0; i < n; i++) {\n        if\
    \ (sat.istrue[i]) std::cout << i + 1;\n        else std::cout << -(i + 1);\n \
    \       std::cout << \" \";\n    }\n    std::cout << \"0\\n\";\n\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/two_sat\"\n\n#include <cassert>\n\
    #include <bits/stdc++.h>\n#include \"Graph/2SAT.hpp\"\n\nint main(){\n    std::ios_base::sync_with_stdio(false);\n\
    \    std::cin.tie(0);\n\n    std::string s;\n    int n, m;\n    std::cin >> s\
    \ >> s >> n >> m;\n    \n    SAT sat(n);\n    for (int i = 0; i < m; i++) {\n\
    \        int a, b, _;\n        std::cin >> a >> b >> _;\n        a = a < 0 ? sat.neg(-a\
    \ - 1) : a - 1;\n        b = b < 0 ? sat.neg(-b - 1) : b - 1;\n        sat.add_clause(a,\
    \ b);\n    }\n    bool ret = sat.solve();\n    if (!ret) {\n        std::cout\
    \ << \"s UNSATISFIABLE\\n\";\n        return 0;\n    }\n\n    std::cout << \"\
    s SATISFIABLE\\n\";\n    std::cout << \"v \";\n    for (int i = 0; i < n; i++)\
    \ {\n        if (sat.istrue[i]) std::cout << i + 1;\n        else std::cout <<\
    \ -(i + 1);\n        std::cout << \" \";\n    }\n    std::cout << \"0\\n\";\n\n\
    }\n"
  dependsOn:
  - Graph/2SAT.hpp
  - Graph/SCC.hpp
  - Graph/Graph.hpp
  - Basic/Type.hpp
  isVerificationFile: true
  path: test/library_checker/other/two_sat.test.cpp
  requiredBy: []
  timestamp: '2026-10-17 00:51:13+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/library_checker/other/two_sat.test.cpp
layout: document
redirect_from:
- /verify/test/library_checker/other/two_sat.test.cpp
- /verify/test/library_checker/other/two_sat.test.cpp.html
title: test/library_checker/other/two_sat.test.cpp
---
