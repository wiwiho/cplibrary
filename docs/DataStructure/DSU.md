---
title: Disjoint Set Union
documentation_of: ../../DataStructure/DSU.hpp
status: stable
---

Disjoint set union (union-find, 並查集) on elements $0, \dots, n - 1$. `DSU` uses path compression, and `RollbackDSU` can undo its operations. Both can keep an info of type `T` on each set, which is merged by a user-given function on every union.

## Set Info

Each set has an info of type `T`, stored at its root. Without one, `T` is `NoInfo` and nothing is stored or merged.

- `init`, given to the constructor, is the info of every element, or a function `init(i)` that returns the info of element `i`.
- `merge(x, y)` is called on `unionDSU(a, b)`, where `x` is the info of the set of `a` and `y` that of the set of `b`, **in this order, whichever root is kept**. So `merge` decides which side wins, e.g. a label of the set of `a`. It is either
  - `T merge(const T &x, const T &y)`, which returns the info of the merged set, or
  - `void merge(T &x, T &y)`, which merges `y` into `x` in place, e.g. for small-to-large merging of containers.

To keep the info outside the DSU, let `T` be an `int` label with `init(i) = i`: `merge` then tells which set is merged into which, and returns the label of the merged set (see [the example](#example-keep-the-info-outside)).

::::struct{name="DSU<T, Merge>"}

```cpp
template<typename T = NoInfo, typename Merge = NoMerge>
struct DSU;
```

Union-find with union by size and path compression (path halving, without recursion).

- `typename T`: the info of a set.
- `typename Merge`: the type of `merge`.
- `int n`: the number of elements.
- `int comps`: the number of sets.
- `std::vector<int> dsu`: the parent of each element; roots are their own parents.
- `std::vector<int> sz`: the size of each set, valid at roots.
- `std::vector<T> val`: the info of each set, valid at roots.
- `Merge merge`: the function that merges infos.

:::function[$O(n)$]{name="DSU" pattern="^    (explicit )?DSU\("}

```cpp
explicit DSU(int n);
DSU(int n, const Init &init, Merge merge = Merge());
```

Creates $n$ singleton sets. The template arguments are deduced from `init` and `merge`.

- `n`: the number of elements.
- `init`: the info of every element, or a function `init(i)` that returns that of element `i`.
- `merge`: see [Set Info](#set-info).
:::

:::function[amortized $O(\alpha(n))$]{name="findDSU, same, size, get"}

```cpp
int findDSU(int a);
bool same(int a, int b);
int size(int a);
T &get(int a);
```

The root of the set of `a`, whether `a` and `b` are in the same set, the size of the set of `a`, and the info of the set of `a`. The info can be changed through `get`.

Which element of a set is its root is unspecified. For a representative of your choice, e.g. the largest element, keep it as the info.
:::

:::function[amortized $O(\alpha(n))$]{name="unionDSU"}

```cpp
bool unionDSU(int a, int b);
```

Merges the sets of `a` and `b`, and returns whether they were different sets. If they were, `merge` is called once, and the merged info is kept at the new root; see [Set Info](#set-info) for the order of its arguments.
:::

::::

::::struct{name="RollbackDSU<T, Merge>"}

```cpp
template<typename T = NoInfo, typename Merge = NoMerge>
struct RollbackDSU;
```

Union-find whose `unionDSU` and `set` can be undone in the reverse order. It merges by size and does not compress paths, so every query is $O(\log n)$ worst case.

The members are those of `DSU`, plus:

- `std::vector<Record> hist`: one record per `unionDSU` or `set`, the latest at the back. A `Record` is `{child, root, old}`: the root whose info is restored to `old`, and the root that is detached from it, or `-1`.

> [!WARNING]
> Each `unionDSU` copies the infos of both sets and saves the old info, so `T` should be small. Small-to-large merging of containers does not work here.

:::function[$O(n)$]{name="RollbackDSU" pattern="^    (explicit )?RollbackDSU\("}

```cpp
explicit RollbackDSU(int n);
RollbackDSU(int n, const Init &init, Merge merge = Merge());
```

The same as the constructors of `DSU`.
:::

:::function[$O(\log n)$]{name="findDSU, same, size, get"}

```cpp
int findDSU(int a);
bool same(int a, int b);
int size(int a);
const T &get(int a);
```

The same as in `DSU`, but `get` is read only: change an info with `set`, so that it can be undone.
:::

:::function[$O(\log n)$]{name="unionDSU"}

```cpp
bool unionDSU(int a, int b);
```

The same as in `DSU`, but `merge` gets copies of the infos.

> [!NOTE]
> A call is recorded even if `a` and `b` are already in the same set, so every `unionDSU` is undone by exactly one `undo`.

:::

:::function[$O(\log n)$]{name="set"}

```cpp
void set(int a, T x);
```

Sets the info of the set of `a` to `x`. It is recorded like `unionDSU`.
:::

:::function[$O(1)$]{name="undo"}

```cpp
void undo();
```

Undoes the latest `unionDSU` or `set` that has not been undone.
:::

:::function[$O(1)$ per undo]{name="time, rollback"}

```cpp
int time() const;
void rollback(int t);
```

`time()` is the number of records. `rollback(t)` undoes operations until `time() == t`, i.e. back to the state when `time()` returned `t`.
:::

::::

:::struct{name="NoInfo"}

```cpp
struct NoInfo {};
```

The default `T`: no info.
:::

:::struct{name="NoMerge"}

```cpp
struct NoMerge;
```

The default `Merge`: does nothing, so the info of `a`'s side is kept.
:::

## Examples

### Example: Kruskal on a 1-indexed graph

```cpp
int n = 4;
std::vector<std::tuple<int, int, int>> edges{ {3, 1, 2}, {1, 2, 3}, {2, 1, 3}, {5, 3, 4} }; // {w, u, v}
std::ranges::sort(edges);
DSU dsu(n + 1);
long long mst = 0;
for (auto [w, u, v] : edges)
    if (dsu.unionDSU(u, v)) mst += w; // 8
```

### Example: minimum, maximum and sum of each set

```cpp
std::vector<long long> w{5, 3, 8, 1};
struct Info { int mn, mx; long long sum; };
DSU dsu(int(w.size()), [&](int i) { return Info{i, i, w[i]}; },
        [](const Info &x, const Info &y) {
            return Info{std::min(x.mn, y.mn), std::max(x.mx, y.mx), x.sum + y.sum};
        });
dsu.unionDSU(0, 2);
dsu.unionDSU(3, 2);
Info info = dsu.get(0); // {0, 3, 14}
int comps = dsu.comps;  // 2
```

### Example: the next element not removed yet

The info is the next position `>= i` not removed, for every `i` in the set. Removing `i` merges it into the set of `i + 1`, whose info is kept.

```cpp
int n = 5;
DSU nxt(n + 1, [](int i) { return i; }, [](int, int y) { return y; }); // n is a sentinel
auto remove = [&](int i) { nxt.unionDSU(i, i + 1); };
remove(1), remove(2);
int j = nxt.get(1); // 3
```

### Example: small-to-large merging of heaps

```cpp
int n = 4;
using PQ = std::priority_queue<int, std::vector<int>, std::greater<>>;
DSU dsu(n, [](int i) { return PQ(std::greater<>(), {i}); }, [](PQ &x, PQ &y) {
    if (x.size() < y.size()) std::swap(x, y);
    for (; !y.empty(); y.pop()) x.emplace(y.top());
});
dsu.unionDSU(2, 3);
dsu.unionDSU(3, 1);
dsu.get(2).pop();        // removes 1
int top = dsu.get(3).top(); // 2
```

### Example: keep the info outside

The info is a label of the set, so `merge` tells which set is merged into which.

```cpp
int n = 4;
std::vector<std::vector<int>> members(n);
for (int i = 0; i < n; i++) members[i] = {i};
DSU dsu(n, [](int i) { return i; }, [&](int x, int y) {
    if (members[x].size() < members[y].size()) std::swap(x, y);
    members[x].insert(members[x].end(), members[y].begin(), members[y].end());
    members[y].clear();
    return x;
});
dsu.unionDSU(0, 1);
dsu.unionDSU(2, 1);
std::vector<int> &s = members[dsu.get(2)]; // {0, 1, 2}
```

### Example: Kruskal reconstruction tree

The info is the top node of the set; each union creates a new node with the two tops as children.

```cpp
int n = 4;
std::vector<std::tuple<int, int, int>> edges{ {1, 1, 2}, {2, 2, 3}, {3, 0, 1} }; // sorted by weight
std::vector<std::array<int, 2>> ch(2 * n - 1);
std::vector<int> weight(2 * n - 1);
int cnt = n, w = 0;
DSU dsu(n, [](int i) { return i; }, [&](int x, int y) {
    ch[cnt] = {x, y};
    weight[cnt] = w;
    return cnt++;
});
for (auto [ew, u, v] : edges) w = ew, dsu.unionDSU(u, v);
int root = dsu.get(0); // 6
```

### Example: undo with sums of sets

```cpp
std::vector<long long> a{1, 2, 3, 4};
RollbackDSU dsu(int(a.size()), [&](int i) { return a[i]; }, std::plus<>());
dsu.unionDSU(0, 1);
int t = dsu.time();
dsu.unionDSU(1, 2);
dsu.set(3, 10);
long long s = dsu.get(0); // 6
dsu.rollback(t);
s = dsu.get(0);           // 3
long long s3 = dsu.get(3); // 4
```

### Example: offline dynamic connectivity

Each edge is alive in a range of time, and the number of components is queried at every time. Each edge is put on the $O(\log T)$ nodes of a segment tree over time that cover its range; a DFS adds the edges of a node when entering it, and rolls them back when leaving it.

```cpp
int n = 3, T = 4;
std::vector<std::tuple<int, int, int, int>> alive{ {0, 1, 0, 3}, {1, 2, 1, 2} }; // edge (u, v) during [l, r)
std::vector<std::vector<std::pair<int, int>>> seg(4 * T);
// Node id covers the times [L, R).
auto add = [&](auto &self, int ql, int qr, std::pair<int, int> e, int L, int R, int id) -> void {
    if (qr <= L || R <= ql) return;
    if (ql <= L && R <= qr) {
        seg[id].emplace_back(e);
        return;
    }
    int M = (L + R) / 2;
    self(self, ql, qr, e, L, M, 2 * id);
    self(self, ql, qr, e, M, R, 2 * id + 1);
};
for (auto [u, v, l, r] : alive) add(add, l, r, {u, v}, 0, T, 1);

RollbackDSU dsu(n);
std::vector<int> ans(T);
auto dfs = [&](auto &self, int L, int R, int id) -> void {
    int t = dsu.time();
    for (auto [u, v] : seg[id]) dsu.unionDSU(u, v);
    if (R - L == 1) {
        ans[L] = dsu.comps;
    } else {
        int M = (L + R) / 2;
        self(self, L, M, 2 * id);
        self(self, M, R, 2 * id + 1);
    }
    dsu.rollback(t);
};
dfs(dfs, 0, T, 1); // ans = {2, 1, 2, 3}
```
