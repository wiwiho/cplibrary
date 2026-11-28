---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: Graph/SparseTableLCA.hpp
    title: LCA by Sparse Table
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/library_checker/data_structure/staticrmq.test.cpp
    title: test/library_checker/data_structure/staticrmq.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/tree/lca.test.cpp
    title: test/library_checker/tree/lca.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/luogu/P4897_gomory_hu_tree.test.cpp
    title: test/luogu/P4897_gomory_hu_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/luogu/P5829_failure_tree.test.cpp
    title: test/luogu/P5829_failure_tree.test.cpp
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
    \ arr[x]; });\n        }\n    }\n    // [l, r), returns (index, value) of the\
    \ minimum\n    std::pair<int, T> query(int l, int r) const {\n        assert(l\
    \ < r);\n        int t = std::__lg(r - l);\n        int idx = std::ranges::min(tab[t][l],\
    \ tab[t][r - (1 << t)], comp, \n                [&](int x){ return arr[x]; });\n\
    \        return std::make_pair(idx, arr[idx]);\n    }\n};\n"
  code: "#pragma once\n\ntemplate<typename T, typename Comp = std::less<>>\nstruct\
    \ SparseTable {\n    int n, lg;\n    std::vector<T> arr;\n    std::vector<std::vector<int>>\
    \ tab;\n    Comp comp;\n    SparseTable(int _n, const std::vector<T> &_arr, Comp\
    \ _comp = Comp()): \n            n(_n), lg(std::__lg(n) + 1), arr(_arr), tab(lg,\
    \ std::vector<int>(n)), comp(_comp) {\n        build();\n    }\n    void build()\
    \ {\n        std::iota(tab[0].begin(), tab[0].end(), 0);\n        for (int i =\
    \ 1; i < lg; i++) {\n            for (int j = 0; j + (1 << i) - 1 < n; j++)\n\
    \                tab[i][j] = std::ranges::min(tab[i - 1][j], tab[i - 1][j + (1\
    \ << (i - 1))], comp,\n                        [&](int x){ return arr[x]; });\n\
    \        }\n    }\n    // [l, r), returns (index, value) of the minimum\n    std::pair<int,\
    \ T> query(int l, int r) const {\n        assert(l < r);\n        int t = std::__lg(r\
    \ - l);\n        int idx = std::ranges::min(tab[t][l], tab[t][r - (1 << t)], comp,\
    \ \n                [&](int x){ return arr[x]; });\n        return std::make_pair(idx,\
    \ arr[idx]);\n    }\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: DataStructure/SparseTable.hpp
  requiredBy:
  - Graph/SparseTableLCA.hpp
  timestamp: '2026-11-28 01:20:04+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/data_structure/staticrmq.test.cpp
  - test/library_checker/tree/lca.test.cpp
  - test/luogu/P5829_failure_tree.test.cpp
  - test/luogu/P4897_gomory_hu_tree.test.cpp
documentation_of: DataStructure/SparseTable.hpp
layout: document
title: Sparse Table
---

A static range minimum query with $O(1)$ queries. It returns both the position and the value of the minimum.

```cpp
template<typename T, typename Comp = std::less<>>
struct SparseTable;
SparseTable(int n, const std::vector<T> &arr, Comp comp = Comp());
std::pair<int, T> query(int l, int r) const; // [l, r)
```

* $O(n \log n)$ time and memory to build, $O(1)$ per query.
* `query` is half-open and requires `l < r`. It returns `(index, value)`; on ties the leftmost index is returned.
* `comp` is the "less than" of the order, so `std::greater<>()` gives range maximum.
* `n >= 1` is required. `arr` is copied, so it does not need to outlive the table.

## Members

| Member | Description |
| --- | --- |
| `n`, `lg` | Size and number of levels. |
| `arr` | Copy of the array. |
| `tab[i][j]` | Index of the minimum of `[j, j + 2^i)`. |
| `comp` | The comparator. |
| `query(l, r)` | `(index, value)` of the minimum of `[l, r)`. |

## Examples

### Example: range minimum and maximum

```cpp
std::vector<int> a{3, 1, 4, 1, 5};
SparseTable<int> mn(a.size(), a);
SparseTable<int, std::greater<>> mx(a.size(), a);
auto [i, v] = mn.query(1, 4); // i = 1, v = 1
int hi = mx.query(0, 5).second; // 5
```

### Example: 1-indexed closed queries

```cpp
int n = 5;
std::vector<long long> a{2, 7, 1, 8, 2}; // a[0] is position 1
SparseTable<long long> st(n, a);
auto range_min = [&](int l, int r) { return st.query(l - 1, r).second; }; // [l, r], 1-indexed
```
