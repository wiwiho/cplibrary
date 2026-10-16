---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Basic/Type.hpp
    title: Basic/Type.hpp
  - icon: ':heavy_check_mark:'
    path: Graph/Dijkstra.hpp
    title: Graph/Dijkstra.hpp
  - icon: ':heavy_check_mark:'
    path: Graph/Graph.hpp
    title: Graph/Graph.hpp
  - icon: ':heavy_check_mark:'
    path: Graph/SSSP.hpp
    title: Graph/SSSP.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/shortest_path
    links:
    - https://judge.yosupo.jp/problem/shortest_path
  bundledCode: "#line 1 \"test/library_checker/graph/shortest_path.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/shortest_path\"\n\n#include <cassert>\n\
    #include <bits/stdc++.h>\n#line 2 \"Graph/Dijkstra.hpp\"\n\n#line 2 \"Graph/Graph.hpp\"\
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
    \        }\n        return res;\n    }\n};\n#line 2 \"Graph/SSSP.hpp\"\n\ntemplate<typename\
    \ T>\nstruct ShortestPathTree {\n    std::vector<int> parent;\n    std::vector<int>\
    \ parent_edge;\n    std::vector<int> reachable;\n    std::vector<T> dis;\n   \
    \ ShortestPathTree(int n = 0):\n        parent(n, -1), parent_edge(n, -1), reachable(n,\
    \ 0), dis(n, std::numeric_limits<T>::max()) {}\n    bool relax(int target, T w,\
    \ int from, int from_edge) {\n        if (dis[target] > w) {\n            dis[target]\
    \ = w;\n            parent[target] = from;\n            parent_edge[target] =\
    \ from_edge;\n            return true;\n        }\n        return false;\n   \
    \ }\n    std::vector<int> get_path(int target, bool vertex = true, bool edge =\
    \ false) {\n        if (!reachable[target]) return {};\n        std::vector<int>\
    \ res;\n        int cur = target;\n        if (vertex) res.emplace_back(cur);\n\
    \        while (cur != parent[cur]) {\n            if (edge) res.emplace_back(parent_edge[cur]);\n\
    \            cur = parent[cur];\n            if (vertex) res.emplace_back(cur);\n\
    \        }\n        std::ranges::reverse(res);\n        return res;\n    }\n};\n\
    #line 5 \"Graph/Dijkstra.hpp\"\n\ntemplate<typename T, bool D, typename EW, typename\
    \ VW>\nrequires std::convertible_to<EW, T>\nShortestPathTree<T> dijkstra(const\
    \ Graph<D, EW, VW> &g, int s) {\n    ShortestPathTree<T> sssp(g.n());\n    std::priority_queue<std::pair<T,\
    \ int>, std::vector<std::pair<T, int>>, std::greater<>> pq;\n    auto relax =\
    \ [&](int u, T w, int f, int fedge) {\n        if (sssp.relax(u, w, f, fedge))\n\
    \            pq.emplace(w, u);\n    };\n    relax(s, 0, s, -1);\n    while (!pq.empty())\
    \ {\n        auto [d, now] = pq.top();\n        pq.pop();\n        if (d != sssp.dis[now])\
    \ continue;\n        sssp.reachable[now] = true;\n        for (auto [to, eid]\
    \ : g[now])\n            relax(to, d + g.edges[eid].weight, now, eid);\n    }\n\
    \    return sssp;\n}\n#line 6 \"test/library_checker/graph/shortest_path.test.cpp\"\
    \n\nint main(){\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\
    \n    int n, m, s, t;\n    std::cin >> n >> m >> s >> t;\n\n    Graph<true, int>\
    \ graph(n);\n    for (int i = 0; i < m; i++) {\n        int u, v, w;\n       \
    \ std::cin >> u >> v >> w;\n        graph.add_edge(u, v, w);\n    }\n\n    auto\
    \ sssp = dijkstra<long long>(graph, s);\n    if (!sssp.reachable[t]) {\n     \
    \   std::cout << \"-1\\n\";\n        return 0;\n    }\n    std::vector<int> path\
    \ = sssp.get_path(t);\n    std::cout << sssp.dis[t] << \" \" << std::ssize(path)\
    \ - 1 << \"\\n\";\n    for (int i = 0; i + 1 < std::ssize(path); i++) {\n    \
    \    std::cout << path[i] << \" \" << path[i + 1] << \"\\n\";\n    }\n\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/shortest_path\"\n\n#include\
    \ <cassert>\n#include <bits/stdc++.h>\n#include \"Graph/Dijkstra.hpp\"\n\nint\
    \ main(){\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\n\
    \    int n, m, s, t;\n    std::cin >> n >> m >> s >> t;\n\n    Graph<true, int>\
    \ graph(n);\n    for (int i = 0; i < m; i++) {\n        int u, v, w;\n       \
    \ std::cin >> u >> v >> w;\n        graph.add_edge(u, v, w);\n    }\n\n    auto\
    \ sssp = dijkstra<long long>(graph, s);\n    if (!sssp.reachable[t]) {\n     \
    \   std::cout << \"-1\\n\";\n        return 0;\n    }\n    std::vector<int> path\
    \ = sssp.get_path(t);\n    std::cout << sssp.dis[t] << \" \" << std::ssize(path)\
    \ - 1 << \"\\n\";\n    for (int i = 0; i + 1 < std::ssize(path); i++) {\n    \
    \    std::cout << path[i] << \" \" << path[i + 1] << \"\\n\";\n    }\n\n}\n"
  dependsOn:
  - Graph/Dijkstra.hpp
  - Graph/Graph.hpp
  - Basic/Type.hpp
  - Graph/SSSP.hpp
  isVerificationFile: true
  path: test/library_checker/graph/shortest_path.test.cpp
  requiredBy: []
  timestamp: '2026-10-17 00:51:13+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/library_checker/graph/shortest_path.test.cpp
layout: document
redirect_from:
- /verify/test/library_checker/graph/shortest_path.test.cpp
- /verify/test/library_checker/graph/shortest_path.test.cpp.html
title: test/library_checker/graph/shortest_path.test.cpp
---
