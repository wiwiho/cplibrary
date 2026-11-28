---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/library_checker/tree/vertex_add_path_sum.test.cpp
    title: test/library_checker/tree/vertex_add_path_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/tree/vertex_add_subtree_sum.test.cpp
    title: test/library_checker/tree/vertex_add_subtree_sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"DataStructure/BIT.hpp\"\n\ntemplate<typename T, typename\
    \ Op = std::plus<>>\nstruct BIT {\n    int n;\n    T identity;\n    Op op;\n \
    \   std::vector<T> bit;\n    static int lowbit(int x) {\n        return x & -x;\n\
    \    }\n    BIT(int _n, T _identity = T(0), const Op &_op = Op()): \n        n(_n),\
    \ identity(_identity), op(_op), bit(n + 1, identity) {}\n    void modify(int x,\
    \ T val) {\n        for (; x <= n; x += lowbit(x))\n            bit[x] = op(bit[x],\
    \ val);\n    }\n    T query(int x) {\n        T ans = identity;\n        for (;\
    \ x > 0; x -= lowbit(x))\n            ans = op(ans, bit[x]);\n        return ans;\n\
    \    }\n};\n"
  code: "#pragma once\n\ntemplate<typename T, typename Op = std::plus<>>\nstruct BIT\
    \ {\n    int n;\n    T identity;\n    Op op;\n    std::vector<T> bit;\n    static\
    \ int lowbit(int x) {\n        return x & -x;\n    }\n    BIT(int _n, T _identity\
    \ = T(0), const Op &_op = Op()): \n        n(_n), identity(_identity), op(_op),\
    \ bit(n + 1, identity) {}\n    void modify(int x, T val) {\n        for (; x <=\
    \ n; x += lowbit(x))\n            bit[x] = op(bit[x], val);\n    }\n    T query(int\
    \ x) {\n        T ans = identity;\n        for (; x > 0; x -= lowbit(x))\n   \
    \         ans = op(ans, bit[x]);\n        return ans;\n    }\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: DataStructure/BIT.hpp
  requiredBy: []
  timestamp: '2026-10-17 00:36:21+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/tree/vertex_add_path_sum.test.cpp
  - test/library_checker/tree/vertex_add_subtree_sum.test.cpp
documentation_of: DataStructure/BIT.hpp
layout: document
redirect_from:
- /library/DataStructure/BIT.hpp
- /library/DataStructure/BIT.hpp.html
title: DataStructure/BIT.hpp
---
