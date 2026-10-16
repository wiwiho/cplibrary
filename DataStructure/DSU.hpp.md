---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"DataStructure/DSU.hpp\"\n\nstruct DSU {\n    int n;\n  \
    \  std::vector<int> dsu, sz;\n    explicit DSU(int _n): n(_n), dsu(n), sz(n, 1)\
    \ {\n        std::iota(dsu.begin(), dsu.end(), 0);\n    }\n    int findDSU(int\
    \ a) {\n        if (dsu[a] != a) dsu[a] = findDSU(dsu[a]);\n        return dsu[a];\n\
    \    }\n    bool unionDSU(int a, int b) {\n        a = findDSU(a);\n        b\
    \ = findDSU(b);\n        if (a == b) return false;\n        if (sz[a] < sz[b])\
    \ std::swap(a, b);\n        dsu[b] = a;\n        sz[a] += sz[b];\n        return\
    \ true;\n    }\n};\n"
  code: "#pragma once\n\nstruct DSU {\n    int n;\n    std::vector<int> dsu, sz;\n\
    \    explicit DSU(int _n): n(_n), dsu(n), sz(n, 1) {\n        std::iota(dsu.begin(),\
    \ dsu.end(), 0);\n    }\n    int findDSU(int a) {\n        if (dsu[a] != a) dsu[a]\
    \ = findDSU(dsu[a]);\n        return dsu[a];\n    }\n    bool unionDSU(int a,\
    \ int b) {\n        a = findDSU(a);\n        b = findDSU(b);\n        if (a ==\
    \ b) return false;\n        if (sz[a] < sz[b]) std::swap(a, b);\n        dsu[b]\
    \ = a;\n        sz[a] += sz[b];\n        return true;\n    }\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: DataStructure/DSU.hpp
  requiredBy: []
  timestamp: '2026-10-17 00:36:21+08:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: DataStructure/DSU.hpp
layout: document
redirect_from:
- /library/DataStructure/DSU.hpp
- /library/DataStructure/DSU.hpp.html
title: DataStructure/DSU.hpp
---
