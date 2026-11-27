---
title: Floyd-Warshall
documentation_of: ../../Graph/FloydWarshall.hpp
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
