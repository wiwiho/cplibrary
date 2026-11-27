---
title: BFS and 0-1 BFS
documentation_of: ../../Graph/BFS.hpp
---

```cpp
template<bool D, typename EW> ShortestPaths<int> bfs(const Graph<D, EW> &g, int s);
ShortestPaths<int> bfs(const std::vector<std::vector<int>> &g, int s); // parent_edge is -1
template<typename T = int, bool D, typename EW> requires std::convertible_to<EW, T>
ShortestPaths<T> zero_one_bfs(const Graph<D, EW> &g, int s);
```

* `bfs` ignores weights. `zero_one_bfs` requires every weight to be $0$ or $1$ (checked by `assert`).
* $O(n + m)$ time
* Returns a [ShortestPaths](ShortestPaths.hpp.html).

## Examples

### Example: a grid

```cpp
int h = 3, w = 4;
std::vector<std::string> s{"..#.", "....", ".#.."};
auto id = [&](int i, int j) { return i * w + j; };
std::vector<std::vector<int>> g(h * w);
for (int i = 0; i < h; i++)
    for (int j = 0; j < w; j++) {
        if (s[i][j] == '#') continue;
        if (i + 1 < h && s[i + 1][j] != '#') g[id(i, j)].push_back(id(i + 1, j)), g[id(i + 1, j)].push_back(id(i, j));
        if (j + 1 < w && s[i][j + 1] != '#') g[id(i, j)].push_back(id(i, j + 1)), g[id(i, j + 1)].push_back(id(i, j));
    }
auto sp = bfs(g, id(0, 0));
int d = sp.reachable[id(h - 1, w - 1)] ? sp.dis[id(h - 1, w - 1)] : -1;
```

### Example: 0-1 BFS, e.g. the minimum number of edges to reverse

Each edge $u \to v$ becomes $u \to v$ with weight $0$ and $v \to u$ with weight $1$.

```cpp
int n = 4;
Graph<true, int> g(n);
for (auto [u, v] : std::vector<std::pair<int, int>>{ {0, 1}, {2, 1}, {2, 3} }) g.add_edge(u, v, 0), g.add_edge(v, u, 1);
auto sp = zero_one_bfs(g, 0);
int ans = sp.dis[n - 1];
```
