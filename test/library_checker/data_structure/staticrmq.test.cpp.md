---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: DataStructure/SparseTable.hpp
    title: Sparse Table
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/staticrmq
    links:
    - https://judge.yosupo.jp/problem/staticrmq
  bundledCode: "#line 1 \"test/library_checker/data_structure/staticrmq.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/staticrmq\"\n\n#include <cassert>\n\
    #include <bits/stdc++.h>\n#line 2 \"DataStructure/SparseTable.hpp\"\n\ntemplate<typename\
    \ T, typename Comp = std::less<>>\nstruct SparseTable {\n    int n, lg;\n    std::vector<T>\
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
    \        return std::make_pair(idx, arr[idx]);\n    }\n};\n#line 6 \"test/library_checker/data_structure/staticrmq.test.cpp\"\
    \n\nint main(){\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\
    \    \n    int n, q;\n    std::cin >> n >> q;\n    std::vector<int> a(n);\n  \
    \  for (int i = 0; i < n; i++) std::cin >> a[i];\n    SparseTable<int> tab(n,\
    \ a);\n\n    while (q--) {\n        int l, r;\n        std::cin >> l >> r;\n \
    \       std::cout << tab.query(l, r).second << \"\\n\";\n    }\n\n\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/staticrmq\"\n\n#include\
    \ <cassert>\n#include <bits/stdc++.h>\n#include \"DataStructure/SparseTable.hpp\"\
    \n\nint main(){\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\
    \    \n    int n, q;\n    std::cin >> n >> q;\n    std::vector<int> a(n);\n  \
    \  for (int i = 0; i < n; i++) std::cin >> a[i];\n    SparseTable<int> tab(n,\
    \ a);\n\n    while (q--) {\n        int l, r;\n        std::cin >> l >> r;\n \
    \       std::cout << tab.query(l, r).second << \"\\n\";\n    }\n\n\n}\n"
  dependsOn:
  - DataStructure/SparseTable.hpp
  isVerificationFile: true
  path: test/library_checker/data_structure/staticrmq.test.cpp
  requiredBy: []
  timestamp: '2026-11-28 01:20:04+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/library_checker/data_structure/staticrmq.test.cpp
layout: document
redirect_from:
- /verify/test/library_checker/data_structure/staticrmq.test.cpp
- /verify/test/library_checker/data_structure/staticrmq.test.cpp.html
title: test/library_checker/data_structure/staticrmq.test.cpp
---
