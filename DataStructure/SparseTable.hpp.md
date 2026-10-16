---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/library_checker/data_structure/staticrmq.test.cpp
    title: test/library_checker/data_structure/staticrmq.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"DataStructure/SparseTable.hpp\"\n\ntemplate<typename T,\
    \ typename Comp = std::less<>>\nstruct SparseTable {\n    int n, lg;\n    std::vector<T>\
    \ arr;\n    std::vector<std::vector<int>> tab;\n    Comp comp;\n    SparseTable(int\
    \ _n, const std::vector<T> &_arr, Comp _comp = Comp()): \n            n(_n), lg(std::__lg(n)\
    \ + 1), arr(_arr), tab(lg, std::vector<int>(n)), comp(_comp) {\n        build();\n\
    \    }\n    void build() {\n        std::iota(tab[0].begin(), tab[0].end(), 0);\n\
    \        for (int i = 1; i < lg; i++) {\n            for (int j = 0; j + (1 <<\
    \ i) - 1 < n; j++)\n                tab[i][j] = std::ranges::min(tab[i - 1][j],\
    \ tab[i - 1][j + (1 << (i - 1))], comp,\n                        [&](int x){ return\
    \ arr[x]; });\n        }\n    }\n    std::pair<int, T> query(int l, int r) {\n\
    \        assert(l <= r);\n        int t = std::__lg(r - l + 1);\n        int idx\
    \ = std::ranges::min(tab[t][l], tab[t][r - (1 << t) + 1], comp, \n           \
    \     [&](int x){ return arr[x]; });\n        return std::make_pair(idx, arr[idx]);\n\
    \    }\n};\n"
  code: "#pragma once\n\ntemplate<typename T, typename Comp = std::less<>>\nstruct\
    \ SparseTable {\n    int n, lg;\n    std::vector<T> arr;\n    std::vector<std::vector<int>>\
    \ tab;\n    Comp comp;\n    SparseTable(int _n, const std::vector<T> &_arr, Comp\
    \ _comp = Comp()): \n            n(_n), lg(std::__lg(n) + 1), arr(_arr), tab(lg,\
    \ std::vector<int>(n)), comp(_comp) {\n        build();\n    }\n    void build()\
    \ {\n        std::iota(tab[0].begin(), tab[0].end(), 0);\n        for (int i =\
    \ 1; i < lg; i++) {\n            for (int j = 0; j + (1 << i) - 1 < n; j++)\n\
    \                tab[i][j] = std::ranges::min(tab[i - 1][j], tab[i - 1][j + (1\
    \ << (i - 1))], comp,\n                        [&](int x){ return arr[x]; });\n\
    \        }\n    }\n    std::pair<int, T> query(int l, int r) {\n        assert(l\
    \ <= r);\n        int t = std::__lg(r - l + 1);\n        int idx = std::ranges::min(tab[t][l],\
    \ tab[t][r - (1 << t) + 1], comp, \n                [&](int x){ return arr[x];\
    \ });\n        return std::make_pair(idx, arr[idx]);\n    }\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: DataStructure/SparseTable.hpp
  requiredBy: []
  timestamp: '2026-10-17 00:36:21+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/data_structure/staticrmq.test.cpp
documentation_of: DataStructure/SparseTable.hpp
layout: document
redirect_from:
- /library/DataStructure/SparseTable.hpp
- /library/DataStructure/SparseTable.hpp.html
title: DataStructure/SparseTable.hpp
---
