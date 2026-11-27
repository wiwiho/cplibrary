---
title: Rooted Tree
documentation_of: ../../Graph/RootedTree.hpp
---

A rooted tree (or forest) with the usual arrays precomputed, built without recursion. The LCA structures `BinaryLifting`, `HLD` and `SparseTableLCA` are built on top of it.

## Constructors

```cpp
RootedTree(const std::vector<std::vector<int>> &g, int root = 0);
template<typename EW> RootedTree(const Graph<false, EW> &g, int root = 0);
static RootedTree from_parents(const std::vector<int> &p, const std::vector<int> &pe = {});
```

* `root` is visited first, then every other component becomes a tree rooted at its smallest vertex. So a $1$-indexed tree works with `g(n + 1)` and `root = 1`; vertex $0$ becomes a tree of its own.
* `from_parents`: `p[v]` is the parent of $v$, or $-1$ for roots; `pe` optionally gives `par_edge`.
* $O(n)$ time

## Members

| Member | Description |
|---|---|
| `par[v]`, `par_edge[v]` | parent and the edge id to it ($-1$ for roots; `par_edge` is $-1$ without a `Graph`) |
| `dpt[v]`, `sz[v]` | depth (roots have depth $0$) and subtree size |
| `ch[v]` | children, the heavy child first |
| `heavy[v]` | the child with the largest subtree, $-1$ for leaves |
| `order` | preorder, visiting the heavy child first |
| `in[v]`, `out[v]` | the subtree of $v$ is `order[in[v], out[v])` |
| `is_anc(u, v)` | whether $u$ is an ancestor of $v$ (or $u = v$) |
| `path(u, v)` | vertices from $u$ to $v$, $O(\text{length})$ |
| `pre_dfs(f)` | calls `f(v, par[v])` in preorder |
| `post_dfs(f)` | calls `f(v, par[v])` in postorder |
| `dfs(f)` | calls `f(v, par[v], enter)` as a recursive dfs would: `enter` is `true` before the subtree of $v$ and `false` after it |

Since heavy children come first, every heavy path is a contiguous range of `order`, which is what `HLD` relies on.

`tree_dist(l, u, v)` and `path_kth(l, u, v, k)` take any LCA structure `l` (see `BinaryLifting`).

## Examples

### Example: subtree queries with a BIT

```cpp
int n;
std::cin >> n;
std::vector<std::vector<int>> g(n + 1);
for (int i = 0; i < n - 1; i++) {
    int u, v;
    std::cin >> u >> v;
    g[u].push_back(v), g[v].push_back(u);
}
RootedTree t(g, 1);
BIT<long long> bit(n + 1);
auto add = [&](int v, long long x) { bit.modify(t.in[v] + 1, x); };
auto subtree_sum = [&](int v) { return bit.query(t.out[v]) - bit.query(t.in[v]); };
add(3, 5);
long long s = subtree_sum(1);
```

### Example: tree DP with post_dfs

Maximum independent set; children are always processed before their parent.

```cpp
std::vector<std::vector<int>> g(5);
RootedTree t(g);
std::vector<std::array<long long, 2>> dp(t.n);
t.post_dfs([&](int v, int) {
    dp[v] = {0, 1};
    for (int c : t.ch[v]) dp[v][0] += std::max(dp[c][0], dp[c][1]), dp[v][1] += dp[c][0];
});
```

### Example: rerooting

The sum of distances from every vertex to all others: `post_dfs` computes the answers inside subtrees, then `pre_dfs` pushes the answers from the parents down.

```cpp
std::vector<std::vector<int>> g(5);
RootedTree t(g);
std::vector<long long> down(t.n), ans(t.n);
t.post_dfs([&](int v, int) {
    for (int c : t.ch[v]) down[v] += down[c] + t.sz[c];
});
t.pre_dfs([&](int v, int p) {
    ans[v] = p == -1 ? down[v] : ans[p] - t.sz[v] + (t.n - t.sz[v]);
});
```

### Example: weighted depth

Build from a weighted `Graph`, so that `par_edge` gives the edge to the parent.

```cpp
Graph<false, long long> g(4);
g.add_edge(0, 1, 5), g.add_edge(1, 2, 3), g.add_edge(1, 3, 2);
RootedTree t(g);
std::vector<long long> dis(t.n);
t.pre_dfs([&](int v, int p) {
    if (p != -1) dis[v] = dis[p] + g.edges[t.par_edge[v]].weight;
});
```

### Example: a tree given by parents, e.g. a Kruskal reconstruction tree

```cpp
// vertex i < n is a leaf, n + i is created by merging two components
int n = 4;
std::vector<int> par(2 * n - 1, -1);
par[0] = par[1] = n, par[2] = par[n] = n + 1, par[3] = par[n + 1] = n + 2;
auto t = RootedTree::from_parents(par);
```

### Example: dfs with enter and exit

Maintains the multiset of colors on the path from the root, like a recursive dfs would.

```cpp
std::vector<std::vector<int>> g(5);
RootedTree t(g);
std::vector<int> color(t.n), cnt(t.n + 1);
t.dfs([&](int v, int, bool enter) {
    if (enter) cnt[color[v]]++;
    else cnt[color[v]]--;
});
```
