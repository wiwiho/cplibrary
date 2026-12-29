---
title: Centroid Decomposition
documentation_of: ../../Graph/CentroidDecomposition.hpp
---

Centroid decomposition (重心剖分) of a tree: the centroid tree, and the components of every layer, all given as [RootedTree](RootedTree.hpp)s. Built without recursion.

::::struct[$O(n \log n)$]{name="CentroidDecomposition<G>"}

```cpp
template<typename G>
struct CentroidDecomposition;
```

Remove the centroid of the tree, then recurse into the remaining components. Layer $k$ is the forest after the centroids of layers $0, \dots, k - 1$ are removed, and its components have at most $n / 2^k$ vertices.

- `typename G`: the graph type, deduced from the constructor. Either `std::vector<std::vector<int>>` or an undirected [Graph](Graph.hpp).
- `const G &g`: the original tree.
- `RootedTree cen`: the centroid tree. `cen.par[c]` is the centroid of the previous layer whose removal created the component of `c`, or $-1$.
- `std::vector<std::vector<int>> cens`: `cens[k]` are the centroids of layer $k$, i.e. the vertices with `cen.dpt[v] = k`.

For a centroid `c`, the subtree of `c` in `cen` has the same vertices as its component, so `cen.sz[c]` is the size of the component.

:::function[$O(n \log n)$]{name="CentroidDecomposition"}

```cpp
CentroidDecomposition(const G &g);
```

- `g`: a tree or a forest. In a forest every tree is decomposed separately, so a $1$-indexed tree works with `g(n + 1)`; vertex $0$ becomes a tree of its own.

> [!WARNING]
> `g` is kept by reference and must outlive the object. It must not contain cycles, which is not checked.

:::

:::function[$O(1)$]{name="layers"}

```cpp
int layers() const;
```

The number of layers, at most $\lfloor \log_2 n \rfloor + 1$.
:::

:::function[$O(n)$]{name="layer"}

```cpp
RootedTree layer(int k) const;
```

Layer $k$ as a rooted forest on the original vertex numbers, where every component is rooted at its centroid. Let `t = cd.layer(k)` and let `c` be in `cens[k]`:

- the component of `c` is `t.order[t.in[c], t.out[c])`;
- `t.ch[c]` are the neighbors of `c`, and the component splits into their subtrees when `c` is removed;
- `t.dpt[v]` is the distance from `v` to its centroid, and `t.par_edge[v]` is an edge id of `g` if it is a `Graph`.

> [!WARNING]
> Vertices removed in earlier layers (`cen.dpt[v] < k`) are isolated roots in `t`. Iterate over `cens[k]` rather than over all roots.

> [!TIP]
> The layer is built on every call and is not stored. Use one layer at a time if possible: keeping all of them takes $O(n \log n)$ memory with a large constant. If only the distances are needed later, keep only `dpt`.

:::

::::

## Examples

### Example: divide and conquer on paths

Counts the pairs of vertices with distance at most $D$. Pairs in the same subtree of a centroid are counted by `solve(c)` and then subtracted.

```cpp
int n = 5, D = 2;
std::vector<std::vector<int>> g(n);
for (int i = 1; i < n; i++) g[i].push_back(i - 1), g[i - 1].push_back(i);
CentroidDecomposition cd(g);
long long ans = 0;
for (int k = 0; k < cd.layers(); k++) {
    RootedTree t = cd.layer(k);
    auto solve = [&](int x) {
        std::vector<int> d;
        for (int i = t.in[x]; i < t.out[x]; i++) d.push_back(t.dpt[t.order[i]]);
        std::ranges::sort(d);
        long long res = 0;
        for (int l = 0, r = int(d.size()) - 1; l < r; )
            if (d[l] + d[r] <= D) res += r - l, l++;
            else r--;
        return res;
    };
    for (int c : cd.cens[k]) {
        ans += solve(c);
        for (int x : t.ch[c]) ans -= solve(x);
    }
}
// ans = 7
```

### Example: queries on the centroid tree

Marks vertices and finds the distance to the nearest marked one, in $O(\log n)$ each. `dis[k][v]` is the distance from `v` to its centroid in layer $k$.

```cpp
int n = 5;
std::vector<std::vector<int>> g(n);
for (int i = 1; i < n; i++) g[i].push_back(i - 1), g[i - 1].push_back(i);
CentroidDecomposition cd(g);
const RootedTree &cen = cd.cen;
std::vector<std::vector<int>> dis;
for (int k = 0; k < cd.layers(); k++) dis.push_back(cd.layer(k).dpt);

std::vector<int> best(n, n);
auto mark = [&](int v) {
    for (int c = v; c != -1; c = cen.par[c]) best[c] = std::min(best[c], dis[cen.dpt[c]][v]);
};
auto nearest = [&](int v) {
    int res = n; // n if nothing is marked
    for (int c = v; c != -1; c = cen.par[c]) res = std::min(res, best[c] + dis[cen.dpt[c]][v]);
    return res;
};
mark(0), mark(1);
int d = nearest(4); // 3
```

For sums instead of minimums, the vertices in the same child component must be subtracted: also keep, for every `c`, the sum over its component by the distance to `cen.par[c]`.

### Example: weighted distances

```cpp
Graph<false, long long> g(4);
g.add_edge(0, 1, 5), g.add_edge(1, 2, 3), g.add_edge(1, 3, 2);
CentroidDecomposition cd(g);
std::vector<std::vector<long long>> dis(cd.layers(), std::vector<long long>(g.n()));
for (int k = 0; k < cd.layers(); k++) {
    RootedTree t = cd.layer(k);
    t.pre_dfs([&](int v, int p) {
        if (p != -1) dis[k][v] = dis[k][p] + g.edges[t.par_edge[v]].weight;
    });
}
```
