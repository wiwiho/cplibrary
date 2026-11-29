---
title: Segment Tree
documentation_of: ../../DataStructure/SegmentTree.hpp
---

A recursive segment tree on positions $[lo, hi)$. The node type, the merge operation and the lazy push are all given by the user. Updates and queries call a callback on the $O(\log n)$ nodes that cover the range, which also covers segment tree beats and binary search on the tree. The same code runs on three storages: a normal array, dynamically created nodes, and persistent nodes.

```cpp
template<typename Node, NodeMerger<Node> Op, std::invocable<Node &, Node &, Node &> Push = NoPush,
        template<typename, typename> typename Storage = HeapStorage, typename Init = Node>
struct SegTree;

SegTree(const std::vector<Node> &data, Op op, Push push = Push());      // positions [0, data.size())
SegTree(int lo, int hi, const Init &init, Op op, Push push = Push());   // positions [lo, hi)
SegTree(DynamicTag{}, ...);    // same arguments, dynamically created nodes
SegTree(PersistentTag{}, ...); // same arguments, persistent

Node op(const Node &a, const Node &b);      // merges the left child a and the right child b
void push(Node &p, Node &l, Node &r);       // moves the tag of p to its children l and r
LazyPush{apply};                            // push via apply(child, p.tag), then p.tag = Node().tag
lazy_tag<T>(apply, compose);                // one value and one tag, see below
lazy_tag<T>(apply);                         // the same, with compose = apply

void modify(int ql, int qr, NodeModifier<Node> auto &&f);   // f(Node &) on the nodes covering [ql, qr)
void apply(int ql, int qr, const T &t);                     // with lazy_tag: applies the tag t
auto query(int ql, int qr);                                 // op over [ql, qr), of the result type of op
auto query(int ql, int qr, NodeFolder<Node> auto &&g);      // g over [ql, qr), of the result type of g
void visit(int ql, int qr, std::invocable<const Node &> auto &&f);
int find_first(int ql, int qr, std::predicate<const Node &> auto &&f);
int find_last(int ql, int qr, std::predicate<const Node &> auto &&f);
auto get(int x);
void set(int x, const Node &v);
Node root_node();
```

* All ranges are half-open: `ql`, `qr` for the queried range, and `L`, `R` for the range of a node. `hi - lo` must fit in `int`.
* $O(\log n)$ calls of the callbacks per operation, except for `modify` with beats. Memory is $4n$ nodes for the array storage, and $O(\log n)$ new nodes per update for the other two.
* `op` must return a node with an empty tag. The tree always pushes a node before pulling it, so the tag of the parent is already cleared.
* `query` requires `ql < qr`; it does not need an identity element. Its result type is the result type of `op` (or `g`) on two nodes, and the first node is converted to it.
* `query(ql, qr, g)` folds the nodes covering the range, not the elements, so the nodes must already store what `g` needs. For example, `g = max` over a tree whose `op` is `min` gives the maximum of some minima. To fold into a type that nodes do not convert to, use `visit`.
* `init` is either a `Node` or `init(L, R) -> Node`, the initial value of the node covering $[L, R)$. A constant `init` must satisfy `op(init, init) == init` because internal nodes are not built from it. With the dynamic storage, a constant `init` stores nothing for untouched subtrees, while `init(L, R)` creates children the first time they are read.
* The tree calls `op`, `push` and the callbacks with references into its node array. Do not keep these references after the callback returns.
* The storage tags are chosen at construction, e.g. `SegTree st(DynamicTag{}, 0, 1000000000, 0LL, std::plus<>());`. Writing out the full type is rarely needed.

## Modify

`modify(ql, qr, f)` calls `f(x)` on each node `x` covering $[ql, qr)$, then pulls the ancestors.

* If `f` returns `void`, the node is done.
* If `f` returns `bool`, `true` means the node is done, and `false` means "push and call `f` on the two children instead". This is segment tree beats. `f` must return `true` on leaves.

A modifying `f` must update both the value and the tag of the node, the same as `addtag` in a hand-written segment tree.

## One value and one tag

Most lazy trees store one value of type `V` and one tag of type `T`. `lazy_tag<T>(apply, compose)` builds the push for them, and the tree stores `LazyNode<V, T>` instead of `V`.

```cpp
V op(const V &a, const V &b);
V apply(const V &v, const T &t);         // the value after applying t
T compose(const T &old, const T &t);     // the tag of applying old, then t
```

* `T` is the only template argument to write; `V` comes from the initial values.
* The tag is a `std::optional<T>`, so no identity tag is needed. `apply` and `compose` are only called with real tags.
* `lazy_tag<T>(f)` uses `f` for both, e.g. `std::plus<>()` for range add over range min, or `[](V, T t) { return t; }` for range assign over range min.
* `LazyNode<V, T>` converts from and to `V`. So `op`, `query`, `get`, `set` and the callbacks of `find_first` and `find_last` are written on `V`, and `query` returns `V`.
* `apply(ql, qr, t)` applies `t` to the range; `modify` still works on `LazyNode` directly.
* Callbacks do not get the length of a node. If `apply` needs it, as in range add over range sum, store it in `V`.

## Binary search

`find_first(ql, qr, f)` visits the nodes covering $[ql, qr)$ from left to right. When `f(x)` is called on a node `x`:

* `false`: `x` is skipped;
* `true` on a leaf: returns the position of this leaf;
* `true` otherwise: visits the two children of `x`, left first.

It returns `qr` if every node is skipped. `f` may keep state, because the nodes it skips are disjoint and in order. For example, with `f(x) = pred(acc + x)` that sets `acc = acc + x` when it returns `false`, the result is the smallest $p \in [ql, qr)$ with `pred(a[ql] + ... + a[p])`.

`find_last(ql, qr, f)` is the mirror image. It visits the nodes from right to left, and visits the right child of an accepted node first. It returns the position of the leaf found, or `ql - 1` if every node is skipped. With `f(x) = pred(x + acc)` that sets `acc = x + acc` when it returns `false`, the result is the largest $p \in [ql, qr)$ with `pred(a[p] + ... + a[qr - 1])`.

If `f` is monotone along the range, both run in $O(\log n)$ calls.

## Versions and several trees

Every operation also has an overload whose first argument is a root. The overloads without a root use the member `rt`, and modifying overloads assign the new root to `rt`. With `PersistentTag`, each modification creates a new version and leaves the old ones unchanged. To keep a version, save `st.rt` or use the root returned by the overload that takes a root.

```cpp
int modify(int root, int ql, int qr, NodeModifier<Node> auto &&f);  // returns the new root
Node query(int root, int ql, int qr);
// ... and the same for visit, query with g, get, set, root_node, find_first, find_last

template<std::size_t K> void visit(const std::array<int, K> &roots, int ql, int qr, auto &&f);
template<std::size_t K> int find_first(const std::array<int, K> &roots, int ql, int qr, auto &&f);
template<std::size_t K> int find_last(const std::array<int, K> &roots, int ql, int qr, auto &&f);
int merge(int a, int b, NodeMerger<Node> auto &&f);  // dynamic or persistent, constant init only
int copy_range(int dst, int src, int ql, int qr);    // persistent only
```

* With `K` roots, `f(x_1, ..., x_K)` receives the nodes at the same position in each tree, e.g. two versions of a persistent tree for range $k$-th smallest.
* `merge(a, b, f)` is segment tree merging: a leaf that exists in both trees becomes `f(leaf_a, leaf_b)`. The total cost is linear in the number of nodes destroyed. Without persistence, `a` and `b` must not be used afterwards. The root of an empty dynamic tree is `0`.
* `copy_range(dst, src, ql, qr)` returns a tree that equals `src` on $[ql, qr)$ and `dst` elsewhere, in $O(\log n)$ new nodes.
* With a persistent tree and a non-trivial `push`, queries also copy the $O(\log n)$ nodes they push into.

## Members

| Member | Description |
| --- | --- |
| `lo`, `hi` | The positions are $[lo, hi)$. |
| `s` | The storage; `s[id]` is the node with index `id`. |
| `op`, `push` | The given operations. |
| `rt` | The current root. |
| `modify(ql, qr, f)` | Calls `f(Node &)` on the nodes covering the range; beats if `f` returns `bool`. |
| `apply(ql, qr, t)` | With `lazy_tag`, applies the tag `t` to the range. |
| `query(ql, qr)`, `query(ql, qr, g)` | Folds the range from left to right with `op` or `g`. |
| `visit(ql, qr, f)` | Calls `f(const Node &)` on the nodes covering the range, from left to right. |
| `get(x)`, `set(x, v)` | Reads or replaces the leaf at `x`. |
| `root_node()` | The node of the whole range. |
| `find_first(ql, qr, f)`, `find_last(ql, qr, f)` | Binary search on the tree, see above. |
| `merge(a, b, f)` | Segment tree merging. |
| `copy_range(dst, src, ql, qr)` | Persistent range copy. |

## Examples

### Example: point set, range maximum

```cpp
std::vector<int> a{3, 1, 4, 1, 5};
SegTree st(a, [](int x, int y) { return std::max(x, y); });
st.set(1, 9);
int mx = st.query(0, 3);    // 9
int all = st.root_node();   // 9
```

### Example: 1-indexed closed queries

```cpp
int n = 5;
SegTree st(1, n + 1, 0LL, std::plus<>()); // positions 1..n
st.modify(2, 3, [](long long &x) { x += 7; });
auto sum = [&](int l, int r) { return st.query(l, r + 1); }; // [l, r]
long long s = sum(1, 3); // 7
```

### Example: range add, range minimum

```cpp
std::vector<long long> a{5, 2, 7, 3};
SegTree st(a, [](long long x, long long y) { return std::min(x, y); }, lazy_tag<long long>(std::plus<>()));
st.apply(0, 2, 4);              // 9 6 7 3
long long mn = st.query(0, 3);  // 6
long long x = st.get(1);        // 6
```

### Example: range assign, range sum

The length is stored in the value; `init(L, R)` gives each node its length.

```cpp
using P = std::pair<long long, long long>; // (sum, length)
int n = 6;
SegTree st(0, n, [](int L, int R) { return P(0, R - L); },
        [](P x, P y) { return P(x.first + y.first, x.second + y.second); },
        lazy_tag<long long>([](P v, long long t) { return P(t * v.second, v.second); },
                [](long long, long long t) { return t; }));
st.apply(1, 4, 5);
st.apply(3, 6, 2);
long long s = st.query(0, n).first; // 5 + 5 + 2 + 2 + 2
```

### Example: range affine, range sum

A tag changes a sum by $a \cdot \mathrm{sum} + b \cdot \mathrm{len}$, so the value stores its length. Writing `a * x + b` on the sum alone is only correct on leaves.

```cpp
const long long MOD = 998244353;
struct Val {
    long long sum = 0;
    int len = 1;
};
struct Affine {
    long long a = 1, b = 0; // x -> ax + b
};
std::vector<Val> a(4);
for (int i = 0; i < 4; i++) a[i].sum = i + 1;  // 1 2 3 4
SegTree st(a, [](Val x, Val y) { return Val{(x.sum + y.sum) % MOD, x.len + y.len}; },
        lazy_tag<Affine>([](Val v, Affine f) { return Val{(f.a * v.sum + f.b * v.len) % MOD, v.len}; },
                // f is applied after old
                [](Affine old, Affine f) { return Affine{f.a * old.a % MOD, (f.a * old.b + f.b) % MOD}; }));
st.apply(1, 3, Affine{2, 1});           // 1 5 7 4
st.apply(0, 2, Affine{1, 3});           // 4 8 7 4
long long s = st.query(0, 4).sum;       // 23
long long t = st.query(1, 3).sum;       // 15
```

### Example: range add, range minimum with count, with LazyPush

A custom node with a `tag` member, for when the value and the tag do not fit `lazy_tag`.

```cpp
struct Node {
    long long mn = 0;
    int cnt = 1;
    long long tag = 0;
};
auto op = [](const Node &a, const Node &b) {
    Node c;
    c.mn = std::min(a.mn, b.mn);
    c.cnt = (a.mn == c.mn ? a.cnt : 0) + (b.mn == c.mn ? b.cnt : 0);
    return c;
};
auto add = [](Node &x, long long v) { x.mn += v, x.tag += v; };
SegTree st(std::vector<Node>(8), op, LazyPush{add});
st.modify(2, 5, [&](Node &x) { add(x, 3); });
Node r = st.query(0, 8);    // mn = 0, cnt = 5
int zeros = st.root_node().mn == 0 ? st.root_node().cnt : 0;
```

### Example: range add, range sum

The length is stored in the node, since callbacks do not receive the range.

```cpp
struct Node {
    long long sum = 0, len = 1, tag = 0;
};
auto add = [](Node &x, long long v) { x.sum += v * x.len, x.tag += v; };
SegTree st(0, 10, [](int L, int R) { return Node{0, R - L}; },
        [](const Node &a, const Node &b) { return Node{a.sum + b.sum, a.len + b.len}; }, LazyPush{add});
st.modify(3, 7, [&](Node &x) { add(x, 2); });
long long s = st.query(0, 5).sum; // 4
```

### Example: query with another operation

The nodes store both the sum and the maximum; the query only needs one of them.

```cpp
struct Node {
    long long sum = 0, mx = LLONG_MIN;
};
std::vector<Node> a{ {1, 1}, {5, 5}, {2, 2} };
SegTree st(a, [](const Node &x, const Node &y) { return Node{x.sum + y.sum, std::max(x.mx, y.mx)}; });
long long mx = st.query(0, 3, [](const Node &x, const Node &y) { return Node{0, std::max(x.mx, y.mx)}; }).mx;
```

### Example: segment tree beats (range chmin, range sum)

```cpp
struct Node {
    long long mx = LLONG_MIN, smx = LLONG_MIN, cnt = 0, sum = 0;
};
auto op = [](const Node &a, const Node &b) {
    Node c;
    c.mx = std::max(a.mx, b.mx);
    c.smx = std::max(a.mx == c.mx ? a.smx : a.mx, b.mx == c.mx ? b.smx : b.mx);
    c.cnt = (a.mx == c.mx ? a.cnt : 0) + (b.mx == c.mx ? b.cnt : 0);
    c.sum = a.sum + b.sum;
    return c;
};
auto chmin = [](Node &x, long long v) { // requires x.smx < v < x.mx
    x.sum -= (x.mx - v) * x.cnt, x.mx = v;
};
auto push = [&](Node &p, Node &l, Node &r) {
    if (l.mx > p.mx) chmin(l, p.mx);
    if (r.mx > p.mx) chmin(r, p.mx);
};
std::vector<Node> a;
for (long long v : {5, 1, 4, 2}) a.push_back({v, LLONG_MIN, 1, v});
SegTree st(a, op, push);
long long b = 3;
st.modify(0, 4, [&](Node &x) {
    if (x.mx <= b) return true;
    if (x.smx < b) return chmin(x, b), true;
    return false;
});
long long s = st.query(0, 4).sum; // 3 + 1 + 3 + 2
```

### Example: binary search

```cpp
std::vector<long long> a{3, 1, 4, 1, 5, 9, 2, 6};
SegTree mn(a, [](long long x, long long y) { return std::min(x, y); });
SegTree sum(a, std::plus<>());
// the first position in [2, 8) with a value < 2
int p = mn.find_first(2, 8, [&](long long x) { return x < 2; });  // 3
// the last position in [0, 5) with a value < 2
int q = mn.find_last(0, 5, [&](long long x) { return x < 2; });   // 3
// the smallest p >= 1 with a[1] + ... + a[p] >= 10
long long acc = 0;
int r = sum.find_first(1, 8, [&](long long x) {
    if (acc + x >= 10) return true;
    acc += x;
    return false;
}); // 4, which is 8 if not found
```

### Example: binary search with a non-commutative operation

`op(acc, x)` when going right and `op(x, acc)` when going left keep the order of the elements.

```cpp
using F = std::pair<long long, long long>; // x -> first * x + second
auto op = [](const F &f, const F &g) { return F(g.first * f.first, g.first * f.second + g.second); };
SegTree st(std::vector<F>{ {1, 1}, {2, 0}, {1, 3}, {2, 0} }, op);
// the smallest p >= 0 such that applying f_0, ..., f_p to 0 gives at least 5
F cur(1, 0);
int p = st.find_first(0, 4, [&](const F &x) {
    F t = op(cur, x);
    if (t.second >= 5) return true;
    cur = t;
    return false;
}); // 2: 0 -> 1 -> 2 -> 5
// the largest p <= 3 such that applying f_p, ..., f_3 to 0 gives at least 6
F cur2(1, 0);
int q = st.find_last(0, 4, [&](const F &x) {
    F t = op(x, cur2);
    if (t.second >= 6) return true;
    cur2 = t;
    return false;
}); // 2: 0 -> 3 -> 6
```

### Example: dynamic nodes on a large range

```cpp
SegTree st(DynamicTag{}, -1000000000, 1000000000, 0LL, std::plus<>());
st.modify(-5, -4, [](long long &x) { x += 3; });
st.modify(999999999, 1000000000, [](long long &x) { x += 4; });
long long s = st.query(-1000000000, 1000000000); // 7
```

### Example: range $k$-th smallest with a persistent tree

Version $i$ counts the values among `a[0, i)`, and the two versions are walked together.

```cpp
std::vector<int> a{2, 0, 3, 1, 3}; // values in [0, m)
int m = 4;
SegTree st(PersistentTag{}, 0, m, 0, std::plus<>());
std::vector<int> version{st.rt};
for (int x : a) {
    st.modify(x, x + 1, [](int &c) { c++; });
    version.push_back(st.rt);
}
// the k-th smallest (0-indexed) of a[l, r)
auto kth = [&](int l, int r, int k) {
    return st.find_first(std::array{version[r], version[l]}, 0, m, [&](int cr, int cl) {
        if (cr - cl > k) return true;
        k -= cr - cl;
        return false;
    });
};
int x = kth(1, 5, 2); // 3
```

### Example: segment tree merging

One dynamic tree per vertex, sharing the storage. The root of an empty tree is `0`.

```cpp
int n = 4, m = 10;
std::vector<int> color{3, 5, 3, 7};
SegTree st(DynamicTag{}, 0, m, 0, std::plus<>());
std::vector<int> root(n);
for (int v = 0; v < n; v++) root[v] = st.modify(0, color[v], color[v] + 1, [](int &c) { c++; });
// merge vertices 1, 2, 3 into 0
for (int v = 1; v < n; v++) root[0] = st.merge(root[0], root[v], std::plus<>());
int cnt3 = st.get(root[0], 3);                // 2
int next_color = st.find_first(root[0], 4, m, [](int c) { return c > 0; }); // 5
```
