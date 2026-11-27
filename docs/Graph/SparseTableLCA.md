---
title: LCA by Sparse Table
documentation_of: ../../Graph/SparseTableLCA.hpp
---

$O(1)$ LCA queries on a `RootedTree`, with a sparse table over the preorder.

```cpp
SparseTableLCA(const RootedTree &t);
int lca(int u, int v) const;
```

* $O(n \log n)$ time and memory to build. It keeps a reference to `t`, which must outlive it.
* There is no `jump`, so it works with `tree_dist` but not `path_kth`.

Use it when there are many more LCA queries than vertices, e.g. for virtual trees; otherwise `HLD` uses less memory and also gives `jump`.

## Examples

### Example: vertices of a virtual tree

The vertices of the virtual tree of a set are the set itself and the LCAs of the neighbors in preorder.

```cpp
std::vector<std::vector<int>> g(5);
RootedTree t(g);
SparseTableLCA st(t);
std::vector<int> vs{3, 1, 4};
std::ranges::sort(vs, {}, [&](int v) { return t.in[v]; });
for (int i = 0, k = std::ssize(vs); i + 1 < k; i++) vs.push_back(st.lca(vs[i], vs[i + 1]));
std::ranges::sort(vs, {}, [&](int v) { return t.in[v]; });
vs.erase(std::ranges::unique(vs).begin(), vs.end());
```
