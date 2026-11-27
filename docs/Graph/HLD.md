---
title: Heavy-Light Decomposition
documentation_of: ../../Graph/HLD.hpp
---

Splits paths of a `RootedTree` into $O(\log n)$ ranges of `t.in`, so that path queries become range queries on an array indexed by `in`.

```cpp
HLD(const RootedTree &t);
```

* $O(n)$ time and memory. It keeps a reference to `t`, which must outlive it.

## Members

| Member | Description |
|---|---|
| `top[v]`, `tail[v]` | the top of the heavy path of $v$; `tail[top[v]]` is its bottom. The heavy path is `order[in[top[v]] .. in[tail[top[v]]]]` |
| `lca(u, v)` | $O(\log n)$ |
| `jump(v, k)` | the $k$-th ancestor of $v$, $-1$ if $k >$ `dpt[v]`, $O(\log n)$ |
| `path(u, v, edge, f)` | calls `f(l, r, up)` for non-empty ranges `[l, r)` of `in` covering the path from $u$ to $v$ in order |

In `path`:

* `up` means that the range is walked from `r - 1` down to `l`, i.e. towards the root. This matters only for non-commutative operations.
* With `edge = true`, the edge `(par[x], x)` is represented by `in[x]` and the LCA is excluded.

Subtrees are the ranges `[in[v], out[v])` of `RootedTree` (`[in[v] + 1, out[v])` without $v$ itself).

## Examples

### Example: path sum of vertex values

```cpp
std::vector<std::vector<int>> g(5);
RootedTree t(g);
HLD hld(t);
BIT<long long> bit(t.n);
auto add = [&](int v, long long x) { bit.modify(t.in[v] + 1, x); };
auto path_sum = [&](int u, int v) {
    long long res = 0;
    hld.path(u, v, false, [&](int l, int r, bool) { res += bit.query(r) - bit.query(l); });
    return res;
};
```

### Example: path minimum of edge weights

Put the weight of the edge `(par[v], v)` at `in[v]`.

```cpp
Graph<false, int> g(4);
g.add_edge(0, 1, 5), g.add_edge(1, 2, 3), g.add_edge(1, 3, 2);
RootedTree t(g);
HLD hld(t);
std::vector<int> a(t.n, INT_MAX);
for (int v = 0; v < t.n; v++)
    if (t.par[v] != -1) a[t.in[v]] = g.edges[t.par_edge[v]].weight;
SparseTable<int> st(t.n, a);
auto path_min = [&](int u, int v) {
    int res = INT_MAX;
    hld.path(u, v, true, [&](int l, int r, bool) { res = std::min(res, st.query(l, r - 1).second); });
    return res;
};
```

### Example: non-commutative path composition

Compose affine functions along the path from $u$ to $v$. A segment tree over `in` keeps both the left-to-right and the right-to-left products; `up` chooses between them. Here a brute-force loop stands in for the segment tree.

```cpp
std::vector<std::vector<int>> g(5);
RootedTree t(g);
HLD hld(t);
struct F { long long a, b; };  // x -> a x + b
auto then = [](F f, F h) { return F{h.a * f.a, h.a * f.b + h.b}; };  // f, then h
std::vector<F> fn(t.n, F{1, 0}); // fn[in[v]] is the function at v
auto compose = [&](int u, int v) {
    F res{1, 0};
    hld.path(u, v, false, [&](int l, int r, bool up) {
        if (up) for (int i = r - 1; i >= l; i--) res = then(res, fn[i]);
        else for (int i = l; i < r; i++) res = then(res, fn[i]);
    });
    return res;
};
```
