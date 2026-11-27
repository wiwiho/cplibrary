---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/aoj/GRL_1_C_all_pairs_shortest_path.test.cpp
    title: test/aoj/GRL_1_C_all_pairs_shortest_path.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Graph/FloydWarshall.hpp\"\n\n// element type of a matrix\
    \ such as vector<vector<T>>, std::array or T[N][N]\ntemplate<typename M>\nusing\
    \ MatrixValue = std::remove_cvref_t<decltype(std::declval<M &>()[0][0])>;\n\n\
    // di[j] = min(di[j], dik + dk[j]) where dk[j] != inf; a separate function so\
    \ that __restrict lets it vectorize\ntemplate<typename T>\nvoid _floyd_warshall_row(T\
    \ *__restrict di, const T *__restrict dk, T dik, int n, T inf) {\n    for (int\
    \ j = 0; j < n; j++) di[j] = std::min(di[j], dk[j] == inf ? inf : dik + dk[j]);\n\
    }\n\n// d[i][j] is the edge weight (inf if none) and d[i][i] = 0 initially, distances\
    \ afterwards\n// returns false if there is a negative cycle, d is then unspecified\n\
    // stops at the first negative cycle, so values stay within 2(n - 1)W where W\
    \ is the max |weight|;\n// inf must be larger than that\ntemplate<typename M>\n\
    bool floyd_warshall(M &d, int n, MatrixValue<M> inf) {\n    using T = MatrixValue<M>;\n\
    \    for (int k = 0; k < n; k++) {\n        for (int i = 0; i < n; i++) {\n  \
    \          // row k doesn't change when d[k][k] >= 0\n            if (i == k ||\
    \ d[i][k] == inf) continue;\n            _floyd_warshall_row<T>(&d[i][0], &d[k][0],\
    \ d[i][k], n, inf);\n        }\n        for (int i = 0; i < n; i++)\n        \
    \    if (d[i][i] < 0) return false;\n    }\n    return true;\n}\n\n// also fills\
    \ nxt[i][j]: the vertex after i on a shortest path i -> j, -1 if unreachable\n\
    template<typename M, typename N>\nbool floyd_warshall(M &d, int n, MatrixValue<M>\
    \ inf, N &nxt) {\n    for (int i = 0; i < n; i++)\n        for (int j = 0; j <\
    \ n; j++) nxt[i][j] = d[i][j] == inf ? -1 : j;\n    for (int k = 0; k < n; k++)\
    \ {\n        for (int i = 0; i < n; i++) {\n            if (i == k || d[i][k]\
    \ == inf) continue;\n            auto dik = d[i][k];\n            for (int j =\
    \ 0; j < n; j++)\n                if (d[k][j] != inf && dik + d[k][j] < d[i][j])\
    \ d[i][j] = dik + d[k][j], nxt[i][j] = nxt[i][k];\n        }\n        for (int\
    \ i = 0; i < n; i++)\n            if (d[i][i] < 0) return false;\n    }\n    return\
    \ true;\n}\n// vertices from u to v, empty if unreachable\ntemplate<typename N>\n\
    std::vector<int> floyd_warshall_path(const N &nxt, int u, int v) {\n    if (nxt[u][v]\
    \ == -1) return {};\n    std::vector<int> res{u};\n    while (u != v) res.push_back(u\
    \ = nxt[u][v]);\n    return res;\n}\n"
  code: "#pragma once\n\n// element type of a matrix such as vector<vector<T>>, std::array\
    \ or T[N][N]\ntemplate<typename M>\nusing MatrixValue = std::remove_cvref_t<decltype(std::declval<M\
    \ &>()[0][0])>;\n\n// di[j] = min(di[j], dik + dk[j]) where dk[j] != inf; a separate\
    \ function so that __restrict lets it vectorize\ntemplate<typename T>\nvoid _floyd_warshall_row(T\
    \ *__restrict di, const T *__restrict dk, T dik, int n, T inf) {\n    for (int\
    \ j = 0; j < n; j++) di[j] = std::min(di[j], dk[j] == inf ? inf : dik + dk[j]);\n\
    }\n\n// d[i][j] is the edge weight (inf if none) and d[i][i] = 0 initially, distances\
    \ afterwards\n// returns false if there is a negative cycle, d is then unspecified\n\
    // stops at the first negative cycle, so values stay within 2(n - 1)W where W\
    \ is the max |weight|;\n// inf must be larger than that\ntemplate<typename M>\n\
    bool floyd_warshall(M &d, int n, MatrixValue<M> inf) {\n    using T = MatrixValue<M>;\n\
    \    for (int k = 0; k < n; k++) {\n        for (int i = 0; i < n; i++) {\n  \
    \          // row k doesn't change when d[k][k] >= 0\n            if (i == k ||\
    \ d[i][k] == inf) continue;\n            _floyd_warshall_row<T>(&d[i][0], &d[k][0],\
    \ d[i][k], n, inf);\n        }\n        for (int i = 0; i < n; i++)\n        \
    \    if (d[i][i] < 0) return false;\n    }\n    return true;\n}\n\n// also fills\
    \ nxt[i][j]: the vertex after i on a shortest path i -> j, -1 if unreachable\n\
    template<typename M, typename N>\nbool floyd_warshall(M &d, int n, MatrixValue<M>\
    \ inf, N &nxt) {\n    for (int i = 0; i < n; i++)\n        for (int j = 0; j <\
    \ n; j++) nxt[i][j] = d[i][j] == inf ? -1 : j;\n    for (int k = 0; k < n; k++)\
    \ {\n        for (int i = 0; i < n; i++) {\n            if (i == k || d[i][k]\
    \ == inf) continue;\n            auto dik = d[i][k];\n            for (int j =\
    \ 0; j < n; j++)\n                if (d[k][j] != inf && dik + d[k][j] < d[i][j])\
    \ d[i][j] = dik + d[k][j], nxt[i][j] = nxt[i][k];\n        }\n        for (int\
    \ i = 0; i < n; i++)\n            if (d[i][i] < 0) return false;\n    }\n    return\
    \ true;\n}\n// vertices from u to v, empty if unreachable\ntemplate<typename N>\n\
    std::vector<int> floyd_warshall_path(const N &nxt, int u, int v) {\n    if (nxt[u][v]\
    \ == -1) return {};\n    std::vector<int> res{u};\n    while (u != v) res.push_back(u\
    \ = nxt[u][v]);\n    return res;\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: Graph/FloydWarshall.hpp
  requiredBy: []
  timestamp: '2026-11-26 00:53:36+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/aoj/GRL_1_C_all_pairs_shortest_path.test.cpp
documentation_of: Graph/FloydWarshall.hpp
layout: document
title: Floyd-Warshall
---

Runs in place on an adjacency matrix: `std::vector<std::vector<T>>`, `std::array` or a plain `T[N][N]` all work.

```cpp
template<typename M> bool floyd_warshall(M &d, int n, MatrixValue<M> inf);
template<typename M, typename N> bool floyd_warshall(M &d, int n, MatrixValue<M> inf, N &nxt);
template<typename N> std::vector<int> floyd_warshall_path(const N &nxt, int u, int v);
```

* Before: `d[i][j]` is the edge weight (`inf` if none) and `d[i][i]` $= 0$. After: the distances.
* Returns `false` if there is a negative cycle, and `d` is then unspecified. It stops at the first negative cycle, so the values never exceed $2(n - 1)W$ in absolute value, where $W$ is the maximum $\lvert w \rvert$; `inf` must be larger than that.
* The second version also fills `nxt[i][j]`, the vertex after $i$ on a shortest path from $i$ to $j$ ($-1$ if unreachable); `floyd_warshall_path` reads a path from it (empty if unreachable). It is several times slower since it cannot be vectorized.
* $O(n^3)$ time

## Examples

### Example: a global array

```cpp
const int N = 405;
static long long d[N][N];
int n = 3;
const long long INF = 1e18;
for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++) d[i][j] = i == j ? 0 : INF;
d[0][1] = 4, d[1][2] = -1, d[0][2] = 5;
if (!floyd_warshall(d, n, INF)) std::cout << "NEGATIVE CYCLE\n";
```

### Example: restoring a path

```cpp
int n = 3;
const int INF = 1e9;
std::vector<std::vector<int>> d(n, std::vector<int>(n, INF)), nxt(n, std::vector<int>(n));
for (int i = 0; i < n; i++) d[i][i] = 0;
d[0][1] = 1, d[1][2] = 1, d[0][2] = 5;
floyd_warshall(d, n, INF, nxt);
auto p = floyd_warshall_path(nxt, 0, 2); // {0, 1, 2}
```
