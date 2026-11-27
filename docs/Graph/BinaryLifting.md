---
title: Binary Lifting
documentation_of: ../../Graph/BinaryLifting.hpp
---

The ancestor table `anc[i][v]` (the $2^i$-th ancestor of $v$) of a `RootedTree`. It answers LCA and jump queries, and the table is public for problems that need more than that.

```cpp
BinaryLifting(const RootedTree &t);
```

* $O(n \log n)$ time and memory. It keeps a reference to `t`, which must outlive it.
* Roots point to themselves in `anc`.

## Members

| Member | Description |
|---|---|
| `anc[i][v]` | the $2^i$-th ancestor of $v$, roots point to themselves |
| `build()` | refills the table from `anc[0]` |
| `lca(u, v)` | $O(\log n)$, $u$ and $v$ must be in the same tree |
| `jump(v, k)` | the $k$-th ancestor of $v$, $-1$ if $k > $ `dpt[v]`, $O(\log n)$ |
| `climb(v, pred)` | the farthest vertex reachable from $v$ by jumps such that `pred` holds; `pred(v)` must hold and `pred` must hold on a prefix of $v$, `anc[0][v]`, ... |

`BinaryLifting`, `HLD` and `SparseTableLCA` satisfy the concept `LCAImpl` (and the first two `LCAWithJump`), so they work with

```cpp
template<LCAImpl L> int tree_dist(const L &l, int u, int v);
template<LCAWithJump L> int path_kth(const L &l, int u, int v, int k); // -1 if k > dist
```

## Examples

### Example: LCA, distance and the k-th vertex on a path

```cpp
std::vector<std::vector<int>> g(5);
RootedTree t(g);
BinaryLifting bl(t);
int w = bl.lca(3, 4), d = tree_dist(bl, 3, 4), x = path_kth(bl, 3, 4, 1);
```

### Example: the highest ancestor satisfying a monotone condition

In a Kruskal reconstruction tree, weights increase towards the root, so the highest ancestor with weight $\le x$ is found by `climb`.

```cpp
std::vector<int> par{3, 3, 4, 4, -1};
auto t = RootedTree::from_parents(par);
std::vector<int> wei{0, 0, 0, 5, 9};
BinaryLifting bl(t);
int x = 6, top = bl.climb(0, [&](int u) { return wei[u] <= x; });
```

### Example: the minimum on a path to an ancestor

Build another table along `anc`, like `anc` itself.

```cpp
std::vector<std::vector<int>> g(5);
RootedTree t(g);
BinaryLifting bl(t);
std::vector<int> w(t.n); // w[v]: weight of the edge (par[v], v)
std::vector<std::vector<int>> mn(bl.lg, w);
for (int i = 1; i < bl.lg; i++)
    for (int v = 0; v < t.n; v++) mn[i][v] = std::min(mn[i - 1][v], mn[i - 1][bl.anc[i - 1][v]]);
// the minimum over the k edges above v
auto query = [&](int v, int k) {
    int res = INT_MAX;
    for (int i = 0; k; i++, k >>= 1)
        if (k & 1) res = std::min(res, mn[i][v]), v = bl.anc[i][v];
    return res;
};
```

### Example: jumping somewhere other than the parent

`anc[0]` may be changed before calling `build()`; `lca` and `jump` then lose their meaning but `climb` and the table still work.

```cpp
std::vector<std::vector<int>> g(5);
RootedTree t(g);
BinaryLifting bl(t);
for (int v = 0; v < t.n; v++) bl.anc[0][v] = v; // e.g. the highest ancestor within some limit
bl.build();
```
