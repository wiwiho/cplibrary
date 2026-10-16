---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Basic/Type.hpp
    title: Basic/Type.hpp
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: Graph/2SAT.hpp
    title: Graph/2SAT.hpp
  - icon: ':heavy_check_mark:'
    path: Graph/Dijkstra.hpp
    title: Graph/Dijkstra.hpp
  - icon: ':heavy_check_mark:'
    path: Graph/SCC.hpp
    title: Graph/SCC.hpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/library_checker/graph/scc.test.cpp
    title: test/library_checker/graph/scc.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/graph/shortest_path.test.cpp
    title: test/library_checker/graph/shortest_path.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/other/two_sat.test.cpp
    title: test/library_checker/other/two_sat.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Graph/Graph.hpp\"\n\n#line 2 \"Basic/Type.hpp\"\n\nstruct\
    \ Empty {};\n#line 4 \"Graph/Graph.hpp\"\n\ntemplate<typename EdgeWeight = void>\n\
    struct GraphEdge {\n    static constexpr bool has_edge_weight = !std::is_void_v<EdgeWeight>;\n\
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
    \        }\n        return res;\n    }\n};\n"
  code: "#pragma once\n\n#include \"Basic/Type.hpp\"\n\ntemplate<typename EdgeWeight\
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
    \        }\n        return res;\n    }\n};\n"
  dependsOn:
  - Basic/Type.hpp
  isVerificationFile: false
  path: Graph/Graph.hpp
  requiredBy:
  - Graph/SCC.hpp
  - Graph/2SAT.hpp
  - Graph/Dijkstra.hpp
  timestamp: '2026-10-17 00:36:21+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/graph/shortest_path.test.cpp
  - test/library_checker/graph/scc.test.cpp
  - test/library_checker/other/two_sat.test.cpp
documentation_of: Graph/Graph.hpp
layout: document
redirect_from:
- /library/Graph/Graph.hpp
- /library/Graph/Graph.hpp.html
title: Graph/Graph.hpp
---
