---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: Graph/Dijkstra.hpp
    title: Graph/Dijkstra.hpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/library_checker/graph/shortest_path.test.cpp
    title: test/library_checker/graph/shortest_path.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Graph/SSSP.hpp\"\n\ntemplate<typename T>\nstruct ShortestPathTree\
    \ {\n    std::vector<int> parent;\n    std::vector<int> parent_edge;\n    std::vector<int>\
    \ reachable;\n    std::vector<T> dis;\n    ShortestPathTree(int n = 0):\n    \
    \    parent(n, -1), parent_edge(n, -1), reachable(n, 0), dis(n, std::numeric_limits<T>::max())\
    \ {}\n    bool relax(int target, T w, int from, int from_edge) {\n        if (dis[target]\
    \ > w) {\n            dis[target] = w;\n            parent[target] = from;\n \
    \           parent_edge[target] = from_edge;\n            return true;\n     \
    \   }\n        return false;\n    }\n    std::vector<int> get_path(int target,\
    \ bool vertex = true, bool edge = false) {\n        if (!reachable[target]) return\
    \ {};\n        std::vector<int> res;\n        int cur = target;\n        if (vertex)\
    \ res.emplace_back(cur);\n        while (cur != parent[cur]) {\n            if\
    \ (edge) res.emplace_back(parent_edge[cur]);\n            cur = parent[cur];\n\
    \            if (vertex) res.emplace_back(cur);\n        }\n        std::ranges::reverse(res);\n\
    \        return res;\n    }\n};\n"
  code: "#pragma once\n\ntemplate<typename T>\nstruct ShortestPathTree {\n    std::vector<int>\
    \ parent;\n    std::vector<int> parent_edge;\n    std::vector<int> reachable;\n\
    \    std::vector<T> dis;\n    ShortestPathTree(int n = 0):\n        parent(n,\
    \ -1), parent_edge(n, -1), reachable(n, 0), dis(n, std::numeric_limits<T>::max())\
    \ {}\n    bool relax(int target, T w, int from, int from_edge) {\n        if (dis[target]\
    \ > w) {\n            dis[target] = w;\n            parent[target] = from;\n \
    \           parent_edge[target] = from_edge;\n            return true;\n     \
    \   }\n        return false;\n    }\n    std::vector<int> get_path(int target,\
    \ bool vertex = true, bool edge = false) {\n        if (!reachable[target]) return\
    \ {};\n        std::vector<int> res;\n        int cur = target;\n        if (vertex)\
    \ res.emplace_back(cur);\n        while (cur != parent[cur]) {\n            if\
    \ (edge) res.emplace_back(parent_edge[cur]);\n            cur = parent[cur];\n\
    \            if (vertex) res.emplace_back(cur);\n        }\n        std::ranges::reverse(res);\n\
    \        return res;\n    }\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: Graph/SSSP.hpp
  requiredBy:
  - Graph/Dijkstra.hpp
  timestamp: '2026-10-17 00:36:21+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/graph/shortest_path.test.cpp
documentation_of: Graph/SSSP.hpp
layout: document
redirect_from:
- /library/Graph/SSSP.hpp
- /library/Graph/SSSP.hpp.html
title: Graph/SSSP.hpp
---
