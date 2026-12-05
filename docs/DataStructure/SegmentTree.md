---
title: Segment Tree
documentation_of: ../../DataStructure/SegmentTree.hpp
status: stable
---

A recursive segment tree. `SegTree` implements the basic framework of a segment tree.

## Node Operations

`SegTree` maintains a tree with data type `Node`, which can be as simple as a single integer or a complicated custom struct. The tree assumes nothing about `Node` itself: everything it does with the nodes goes through functions given by the user.

| Function | Given to | What it does |
| --- | --- | --- |
| `combine(a, b)` | constructor | Merges the left child `a` and the right child `b` into a node. |
| `push(p, l, r)` | constructor | Moves the pending tag of `p` to its children `l` and `r`. `NoPush` if there are no tags, or see [Lazy propagation](#lazy-propagation). |
| `add_tag(x)` | `modify` | Changes a node that covers the range: both its value and its tag. |
| `fold(a, b)` | `query` | Combines the covering nodes into the answer; `combine` by default. |
| `pred(x)` | `binary_search_from_left`, `binary_search_from_right` | Tells whether the node `x` can be taken, i.e. the condition still holds with it. |
| `f(x)` | `visit`, `traverse` | Reads each covering node, or each leaf. |

The concepts below describe these functions. A callback that takes nodes can also take a type that `Node` converts to, e.g. `V` for `LazyNode<V, T>`.

`combine`, and the function that combines two leaves in `merge`, are a [NodeMerger](NodeOperation.hpp), which is shared with [Treap](Treap.hpp).

:::concept{name="NodeModifier"}
The type of the callback of `modify`. Returning `bool` lets it decide, node by node, whether to stop or to push and go down, which is all segment tree beats needs.

::source

- `add_tag(x)`: with a `Node &` argument, returning `void`, or `bool` for segment tree beats.
:::

:::concept{name="NodeFolder"}
The type of `fold` in `query(ql, qr, fold)`. It may return a type `R` other than `Node`, so that a query does not need to build whole nodes; `combine` itself is a `NodeFolder`, and with `lazy_tag` and a `combine` written on `V` it returns `V`.

::source

Let `R` be the result type of `fold` on two nodes.

- `fold(a, b)`: with `const Node &` arguments.
- `R(x)`: a `const Node &` converts to `R`.
- `fold(r, x)`: with `const R &` and `const Node &` arguments, convertible to `R`.
:::

:::concept{name="NodesInvocable"}
The type of the callback of `visit` when walking $K$ trees at once. With one tree it is `std::invocable<F, const Node &>`.

::source

- `f(x_1, ..., x_K)`: with $K$ `const Node &` arguments, the nodes at the same position in each tree.
:::

:::concept{name="NodesPredicate"}
The type of the callback of `binary_search_from_left` and `binary_search_from_right` when walking $K$ trees at once, e.g. two versions of a persistent tree. With one tree it is `std::predicate<F, const Node &>`.

::source

- `pred(x_1, ..., x_K)`: with $K$ `const Node &` arguments, returning something that converts to `bool`.
:::

## Segment Tree

::::struct{name="SegTree"}

```cpp
template<typename Node, NodeMerger<Node> Combine, std::invocable<Node &, Node &, Node &> Push = NoPush,
        template<typename, typename> typename Storage = HeapStorage, typename Init = Node>
struct SegTree;
```

- In all functions, $[ql, qr)$ denotes the queried or modified range, and $[L, R)$ denotes the range of a node.
- The indexing depends on the constructor, and it is stored as $[lo, hi)$ in member variables.
- The template arguments are deduced from the constructors; writing out the full type is rarely needed (and usually almost impossible).

`lazy_tag` is a helper to construct the types and functions for the common and simple usage of lazy tags. `LazyNode<V, T>` means the data type is `V` and the tag type is `T`. It is described in [Node Operations](NodeOperation.hpp).

* `Node`: the type stored in each node. With [`lazy_tag`](NodeOperation.hpp) it is `LazyNode<V, T>`.
* `Combine combine`: `combine(a, b)` merges the left child `a` and the right child `b`, see [NodeMerger](NodeOperation.hpp).
* `Push push`: `push(p, l, r)` moves the tag of `p` to its children `l` and `r`; `NoPush` by default.
* `lo`, `hi`: the positions are $[lo, hi)$.
* `Storage s`: the storage; `s[id]` is the node with index `id`.
* `rt`: the current root. Its value depends on the storage type.

Every operation has arguments in this order: the root node index, the queried or modified point or range, and then additional information such as the operation functions. The root node index is for implementations that may have many roots, like the persistent segment tree. The overloads without a root use `rt`, and the modifying ones assign the new root to `rt`, so in most cases there is no need to specify the root. To keep a version of a persistent tree, save `st.rt` after modifying it. The signatures of functions with specified roots are omitted if they have no special meaning.

:::note
The dynamic and persistent storages have large constant factors in time and space, also because reads may create nodes (see [Storages](#storages)). They have no optimized implementation yet.
:::

:::function{name="SegTree"}

```cpp
SegTree(const std::vector<U> &data, Combine combine, Push push = Push());         // positions [0, data.size())
SegTree(int lo, int hi, const Init &init, Combine combine, Push push = Push());   // positions [lo, hi)
SegTree(dynamic_storage, ...);    // same arguments, dynamically created nodes
SegTree(persistent_storage, ...); // same arguments, persistent
```

- `data`: the initial values of the leaves, each converted to `Node`. When the type is deduced, `Node` is `U`, or `LazyNode<U, T>` with `lazy_tag`.
- `init`: either a `Node`, or `init(L, R) -> Node`, the initial value of the node covering $[L, R)$.

* With the dynamic and persistent storages, a constant `init` must satisfy `combine(init, init) == init` (e.g. `0` for sum, not `1`), because a missing subtree of any size reads as `init`. Otherwise use `init(L, R)`, e.g. `R - L` for a sum where every position starts at `1`. `HeapStorage` builds every leaf from `init` and pulls, so it has no such requirement.
* With the dynamic storage, a constant `init` stores nothing for untouched subtrees, while `init(L, R)` creates children the first time they are read.
  :::

:::function[$O(\log n)$]{name="modify"}

```cpp
void modify(int ql, int qr, NodeModifier<Node> auto &&add_tag);
int modify(int root, int ql, int qr, NodeModifier<Node> auto &&add_tag);  // returns the new root
```

Calls `add_tag(x)` on each node `x` covering $[ql, qr)$, then pulls the ancestors. `add_tag` must update both the value and the tag of the node. Without beats it calls `add_tag` on the same nodes as `visit`, but each node is passed as a mutable reference.

- `add_tag`: returns `void`, or `bool` for segment tree beats: `true` means the node is done, and `false` means "push and call `add_tag` on the two children instead". `add_tag` must return `true` on leaves.

Whether it creates a new root, and what happens to `rt`, depend on the storage; see [Storages](#storages).
:::

:::function[$O(\log n)$]{name="apply"}

```cpp
void apply(int ql, int qr, const T &t);
```

With [`lazy_tag`](NodeOperation.hpp): applies the tag `t` to $[ql, qr)$. Equivalent to `modify` on $[ql, qr)$ with an `add_tag` that changes the value of the node by `apply(val, t)` and puts `t` into its pending tag, combined with the old one by `compose`.
:::

:::function[$O(\log n)$]{name="query"}

```cpp
auto query(int ql, int qr);                                 // combine over [ql, qr)
auto query(int ql, int qr, NodeFolder<Node> auto &&fold);   // fold over [ql, qr)
```

Folds the nodes covering $[ql, qr)$ from left to right. The result type is the result type of `combine` (or `fold`) on two nodes, and the first node is converted to it; with `lazy_tag` and a `combine` written on `V` this is `V`, and it is a `LazyNode` if `combine` returns one, e.g. `std::ranges::min`.

Equivalent to `visit` on $[ql, qr)$ with a callback that keeps a running result: the first node becomes the result, and each later node `x` replaces it by `fold(result, x)`.

- `ql`, `qr`: requires `ql < qr`; no identity element is needed.
- `fold`: folds the nodes covering the range, not the elements, so the nodes must already store what `fold` needs. To fold into a type that nodes do not convert to, use `visit`.
  :::

:::function[$O(\log n)$]{name="visit"}

```cpp
void visit(int ql, int qr, std::invocable<const Node &> auto &&f);
template<std::size_t K> void visit(const std::array<int, K> &roots, int ql, int qr, auto &&f);
```

Calls `f(x)` on the nodes covering $[ql, qr)$, from left to right.

- `roots`: with $K$ roots, `f(x_1, ..., x_K)` receives the nodes at the same position in each tree.
  :::

:::function[$O(qr - ql + \log n)$]{name="traverse"}

```cpp
void traverse(int ql, int qr, std::invocable<const Node &> auto &&f);
template<std::size_t K> void traverse(const std::array<int, K> &roots, int ql, int qr, auto &&f);
```

Calls `f(x)` on each leaf in $[ql, qr)$, from left to right, pushing the tags down on the way. Meant for debugging.

- `roots`: as in `visit`.

> [!WARNING]
> With the dynamic and persistent storages it creates the nodes on the way like any other read, so with `init(L, R)` or `Push` it may create $O(qr - ql)$ nodes.

:::

:::function[$O(qr - ql + \log n)$]{name="to_string"}

```cpp
std::string to_string(int ql, int qr);
std::string to_string(int root, int ql, int qr);
```

The leaves in $[ql, qr)$ printed with `operator<<` and separated by spaces, e.g. `std::cerr << st.to_string(0, n) << '\n';`. With `lazy_tag`, only the values `x.val` are printed. Requires `operator<<` for `Node` (or `V`).
:::

:::function[$O(\log n)$]{name="get, set"}

```cpp
auto get(int x);
void set(int x, const Node &v);
```

Reads or replaces the leaf at `x`. `get` returns the same type as `query`. `get(x)` is `query(x, x + 1)`, and `set(x, v)` is `modify(x, x + 1, add_tag)` with an `add_tag` that assigns `v` to the leaf.
:::

:::function[$O(1)$]{name="root_node"}

```cpp
Node root_node();
```

The node of the whole range. It is the only node that `visit(lo, hi, f)` passes to `f`, but it is returned as a `Node`, also with `lazy_tag`.
:::

:::function[$O(\log n)$]{name="binary_search_from_left"}

```cpp
int binary_search_from_left(int ql, int qr, std::predicate<const Node &> auto &&pred);
template<std::size_t K> int binary_search_from_left(const std::array<int, K> &roots, int ql, int qr, auto &&pred);
```

Returns the largest $k \in [ql, qr]$ such that `check(a[ql] + ... + a[k - 1])` holds. `check` must be monotone: with $ql$ fixed, it is true, ..., true, false, ..., false as the right end moves right, and the empty prefix ($k = ql$) counts as true. So `a[k]` is the first element that makes it false; the result is `qr` if every prefix is true, and `ql` if `a[ql]` alone is false.

`pred` is called on the nodes covering $[ql, qr)$ from left to right, and the nodes it returns `true` on are disjoint and in order, so `pred` keeps the sum of them itself: `pred(x)` returns `check(acc + x)`, and sets `acc = acc + x` when it returns `true`. The search goes as follows:

- `true`: `x` is taken, and the search goes on to the right of it;
- `false` on a leaf: returns the position of this leaf;
- `false` otherwise: visits the two children of `x`, left first.

A `pred` that depends only on `x`, such as `x >= v` with `combine = min`, needs no `acc`: the result is the first position in $[ql, qr)$ with a value less than `v`, or `qr`.

- `roots`: with $K$ roots, `pred(x_1, ..., x_K)` receives the nodes at the same position in each tree, e.g. two versions of a persistent tree for range $k$-th smallest.

:::

:::function[$O(\log n)$]{name="binary_search_from_right"}

```cpp
int binary_search_from_right(int ql, int qr, std::predicate<const Node &> auto &&pred);
template<std::size_t K> int binary_search_from_right(const std::array<int, K> &roots, int ql, int qr, auto &&pred);
```

> [!WARNING]
> The range is $(ql, qr]$, open on the left and closed on the right, unlike every other function. It requires $lo - 1 \le ql \le qr \le hi - 1$; the whole tree is $(lo - 1, hi - 1]$.

The mirror image of `binary_search_from_left`. Returns the smallest $k \in [ql, qr]$ such that `check(a[k + 1] + ... + a[qr])` holds. `check` must be monotone: with $qr$ fixed, it is false, ..., false, true, ..., true as the left end moves right, and the empty suffix ($k = qr$) counts as true. So `a[k]` is the last element that makes it false; the result is `ql` if every suffix is true, and `qr` if `a[qr]` alone is false.

`pred` is called on the nodes covering $(ql, qr]$ from right to left, and visits the right child first. The parts already taken are on the right of `x`, so `pred(x)` returns `check(x + acc)` and sets `acc = x + acc` when it returns `true`; the order matters if `combine` is not commutative.

:::

:::function{name="merge"}

```cpp
int merge(int a, int b, NodeMerger<Node> auto &&f);  // dynamic or persistent, constant init only
```

Segment tree merging: a leaf that exists in both trees becomes `f(leaf_a, leaf_b)`. The total cost is linear in the number of nodes destroyed. The root of an empty dynamic tree is `0`.

> [!WARNING]
> Without persistence, `a` and `b` must not be used afterwards.

> [!WARNING]
> The total cost is linear only if the trees are built by point modifications. A range modification puts a tag on a node that covers the whole range, and `merge` pushes it down to the leaves wherever both trees have nodes. The result is still correct, but one `merge` can take $\Theta(n)$ time and create $\Theta(n)$ nodes, e.g. when both trees were modified on the whole range.

:::

:::function[$O(\log n)$]{name="copy_range"}

```cpp
int copy_range(int dst, int src, int ql, int qr);    // persistent only
```

Returns a tree that equals `src` on $[ql, qr)$ and `dst` elsewhere, in $O(\log n)$ new nodes.
:::

::::

## Lazy propagation

`combine` must return a node with an empty tag. The tree always pushes a node before pulling it, so the tag of the parent is already cleared, and the result of `combine` replaces the whole parent.

> [!WARNING]
> With a custom node that holds a tag, a `combine` that returns a child as it is, e.g. `return l.mn < r.mn ? l : r;`, copies the pending tag of that child into the parent, and the tag is applied twice. Build a new node instead, as in the examples below. With `lazy_tag` the tree keeps only the value, so `std::ranges::min` is fine; see [NodeMerger](NodeOperation.hpp).


[`lazy_tag<T>(apply, compose)`](NodeOperation.hpp) builds the push for the common case of one value of type `V` and one tag of type `T`, and the tree then stores `LazyNode<V, T>` instead of `V`. `combine`, `query`, `get`, `set` and the callbacks of the binary searches are written on `V`, since `LazyNode<V, T>` converts from and to `V`. `modify` still works on `LazyNode` directly.

:::struct{name="LazyPush"}

```cpp
template<typename AddTag> struct LazyPush { AddTag add_tag; };
```

The push for a custom node with a `tag` member, for when the value and the tag do not fit `lazy_tag`: calls `add_tag(child, p.tag)` on both children, then resets the tag to `Node().tag`.
:::

## Storages

:::type{name="dynamic_storage, persistent_storage" pattern="constexpr UseStorage<DynamicStorage>"}

```cpp
inline constexpr UseStorage<DynamicStorage> dynamic_storage{};
inline constexpr UseStorage<PersistentStorage> persistent_storage{};
```

Passed as the first argument of a constructor to choose the storage, e.g. `SegTree st(dynamic_storage, 0, 1000000000, 0LL, std::plus<>());`.

The storage decides what `modify(root, ...)` returns, and so what happens to `rt` when the overload without a root assigns it. The same holds for `apply` and `set`.

- `HeapStorage` (the default): children of node `id` are `2id` and `2id + 1`, and every node is built at construction. There is only one tree, with root `1`. `modify` changes it in place and returns `1`, so `rt` never changes.
- `DynamicStorage`: index `0` is the null node, and nodes are created when they are first needed. With a constant `init`, null reads as `init`, so missing subtrees cost no memory. `modify(root, ...)` changes the tree in place and returns `root`, except when `root` is `0`: then it creates a new tree and returns its root. The constructor creates a real root, so `rt` never changes.
- `PersistentStorage`: the same, but `modify(root, ...)` never changes the tree `root`. It copies every node it touches that was created before it, and returns the root of the new version. So the overload without a root always gives `rt` a new value; save the old `rt` to keep the old version.
- Reads can also create nodes. With `init(L, R)` or a non-trivial `push`, a read creates the missing nodes it visits and their siblings, $O(\log n)$ of them, and keeps them for later reads. With a persistent tree and a non-trivial `push`, it also copies the $O(\log n)$ nodes it pushes into.

`DynamicStorage` treats `0` this way so that `modify(0, ...)` opens a new tree; `0` is the empty tree. One `SegTree` can then hold many trees that share the storage, e.g. one tree per vertex for [segment tree merging](#example-segment-tree-merging). A tree is only its root index: keep the roots yourself, start each tree with `modify(0, ...)`, pass the roots to the overloads with a root, and save the roots they return. `rt` is just one more root, which the overloads without a root use.

> [!WARNING]
> `0` can only be passed to functions that modify: `modify`, `apply`, `set`, `merge`, and the `dst` of `copy_range`. Reading it with `query`, `get`, `visit`, `binary_search_from_left`, `binary_search_from_right`, `root_node`, or as the `src` of `copy_range` fails an `assert`: the null node has no value of its own with `init(L, R)`, and a read would give it children. To read an empty tree, create it first, e.g. with `modify(0, lo, lo + 1, [](auto &) {})`.

:::

## Examples

### Example: point set, range maximum

```cpp
std::vector<int> a{3, 1, 4, 1, 5};
SegTree seg(a, [&](int l, int r){ return std::max(l, r); });
seg.set(1, 9);
int mx = seg.query(0, 3);    // 9
int all = seg.root_node();   // 9
```

### Example: 1-indexed closed queries

```cpp
int n = 5;
std::vector<long long> a(n + 1);
SegTree seg(1, n + 1, 0LL, std::plus<>()); // positions 1..n
a[2] += 7;
seg.set(2, a[2]);
auto sum = [&](int l, int r){ return seg.query(l, r + 1); }; // [l, r]
long long s = sum(1, 3); // 7
```

### Example: range add, range minimum

```cpp
std::vector<long long> a{5, 2, 7, 3};
SegTree seg(a, [&](long long l, long long r){ return std::min(l, r); },
            lazy_tag<long long>(std::plus<>()));
seg.apply(0, 2, 4);              // 9 6 7 3
long long mn = seg.query(0, 3);  // 6
long long x = seg.get(1);        // 6
```

### Example: range assign, range sum

The length is stored in the value; `init(L, R)` gives each node its length.

```cpp
struct Val {
    long long sum = 0;
    int len = 1;
};
int n = 6;
SegTree seg(0, n, [&](int L, int R){ return Val{0, R - L}; },
            [&](const Val &l, const Val &r){ return Val{l.sum + r.sum, l.len + r.len}; },
            lazy_tag<long long>([&](const Val &v, long long t){ return Val{t * v.len, v.len}; },
                [&](long long, long long t){ return t; }));
seg.apply(1, 4, 5);
seg.apply(3, 6, 2);
long long s = seg.query(0, n).sum; // 5 + 5 + 2 + 2 + 2
```

### Example: range affine, range sum

A tag changes a sum by $a \cdot \mathrm{sum} + b \cdot \mathrm{len}$, so the value stores its length. Writing `a * x + b` on the sum alone is only correct on leaves.

```cpp
const long long MOD = 998244353;
struct Val {
    long long sum = 0;
    int len = 1;
};
struct Func {
    long long a = 1, b = 0; // x -> ax + b
    Val operator()(const Val &x) const {
        return Val{(a * x.sum + b * x.len) % MOD, x.len};
    }
    Func operator()(const Func &other) const { // other, then this
        return Func{a * other.a % MOD, (a * other.b + b) % MOD};
    }
};
std::vector<Val> a(4);
for (int i = 0; i < 4; i++) a[i].sum = i + 1;  // 1 2 3 4
SegTree seg(a, [&](const Val &l, const Val &r){ return Val{(l.sum + r.sum) % MOD, l.len + r.len}; },
            lazy_tag<Func>([&](const Val &x, Func f){ return f(x); },
                [&](Func o, Func f){ return f(o); }));
seg.apply(1, 3, Func{2, 1});            // 1 5 7 4
seg.apply(0, 2, Func{1, 3});            // 4 8 7 4
long long s = seg.query(0, 4).sum;      // 23
long long t = seg.query(1, 3).sum;      // 15
```

### Example: range add, range minimum with count, with LazyPush

A custom node with a `tag` member, for when the value and the tag do not fit `lazy_tag`.

```cpp
struct Node {
    long long mn = 0, tag = 0;
    int cnt = 1;
    void add(long long v) {
        mn += v;
        tag += v;
    }
};
auto combine = [&](const Node &l, const Node &r){
    Node ret;
    ret.mn = std::min(l.mn, r.mn);
    ret.cnt = (l.mn == ret.mn ? l.cnt : 0) + (r.mn == ret.mn ? r.cnt : 0);
    return ret;
};
SegTree seg(std::vector<Node>(8), combine, LazyPush{[&](Node &x, long long v){ x.add(v); }});
seg.modify(2, 5, [&](Node &x){ x.add(3); });
Node r = seg.query(0, 8);    // mn = 0, cnt = 5
int zeros = seg.root_node().mn == 0 ? seg.root_node().cnt : 0;
```

### Example: range add, range sum

The length is stored in the node, since callbacks do not receive the range.

```cpp
struct Node {
    long long sum = 0, tag = 0;
    int len = 1;
    void add(long long v) {
        sum += v * len;
        tag += v;
    }
};
SegTree seg(0, 10, [&](int L, int R){ return Node{0, 0, R - L}; },
            [&](const Node &l, const Node &r){ return Node{l.sum + r.sum, 0, l.len + r.len}; },
            LazyPush{[&](Node &x, long long v){ x.add(v); }});
seg.modify(3, 7, [&](Node &x){ x.add(2); });
long long s = seg.query(0, 5).sum; // 4
```

### Example: query with another operation

The nodes store both the sum and the maximum; the query only needs one of them.

```cpp
struct Node {
    long long sum = 0, mx = LLONG_MIN;
};
std::vector<Node> a{ {1, 1}, {5, 5}, {2, 2} };
SegTree seg(a, [&](const Node &l, const Node &r){ return Node{l.sum + r.sum, std::max(l.mx, r.mx)}; });
long long mx = seg.query(0, 3, [&](const Node &l, const Node &r){ return Node{0, std::max(l.mx, r.mx)}; }).mx;
```

### Example: segment tree beats (range chmin, range sum)

```cpp
struct Node {
    long long sum = 0, mx = LLONG_MIN, smx = LLONG_MIN;
    int cnt = 0;
    Node() = default;
    Node(long long val): sum(val), mx(val), cnt(1) {}
    bool chmin(long long val) {
        if (val >= mx) return true;
        if (val > smx) {
            sum -= (mx - val) * cnt, mx = val;
            return true;
        }
        return false;
    }
};
auto combine = [&](const Node &l, const Node &r){
    Node ret;
    ret.sum = l.sum + r.sum;
    ret.mx = std::max(l.mx, r.mx);
    ret.smx = std::max(l.mx == ret.mx ? l.smx : l.mx, r.mx == ret.mx ? r.smx : r.mx);
    ret.cnt = (l.mx == ret.mx ? l.cnt : 0) + (r.mx == ret.mx ? r.cnt : 0);
    return ret;
};
auto push = [&](Node &p, Node &l, Node &r){
    l.chmin(p.mx);
    r.chmin(p.mx);
};
std::vector<Node> a{5, 1, 4, 2};
SegTree seg(a, combine, push);
long long b = 3;
seg.modify(0, 4, [&](Node &x){ return x.chmin(b); });
long long s = seg.query(0, 4).sum; // 3 + 1 + 3 + 2
```

### Example: binary search

```cpp
std::vector<long long> a{3, 1, 4, 1, 5, 9, 2, 6};
SegTree seg_min(a, [&](long long l, long long r){ return std::min(l, r); });
SegTree seg_sum(a, std::plus<>());
// the first position in [2, 8) with a value < 2, or 8
int p = seg_min.binary_search_from_left(2, 8, [&](long long x){ return x >= 2; });    // 3
// the last position in [0, 5) with a value < 2, or -1; the range is (-1, 4]
int q = seg_min.binary_search_from_right(-1, 4, [&](long long x){ return x >= 2; });  // 3
// the largest k with a[1] + ... + a[k - 1] < 10
long long acc = 0;
int r = seg_sum.binary_search_from_left(1, 8, [&](long long x){
    if (acc + x >= 10) return false;
    acc += x;
    return true;
}); // 4: 1 + 4 + 1 = 6, and a[4] = 5 makes it 11
```

### Example: binary search with a non-commutative operation

`acc + x` from the left and `x + acc` from the right keep the order of the elements. Here `l + r` is `r(l)`: apply `l`, then `r`.

```cpp
struct Func {
    long long a = 1, b = 0; // x -> ax + b
    Func operator()(const Func &other) const { // other, then this
        return Func{a * other.a, a * other.b + b};
    }
};
std::vector<Func> f{ {1, 1}, {2, 0}, {1, 3}, {2, 0} };
SegTree seg(f, [&](const Func &l, const Func &r){ return r(l); });
// the largest k such that applying f_0, ..., f_{k-1} to 0 gives less than 5
Func cur;
int p = seg.binary_search_from_left(0, 4, [&](const Func &x){
    Func t = x(cur);    // cur + x
    if (t.b >= 5) return false;
    cur = t;
    return true;
}); // 2: 0 -> 1 -> 2, and f_2 makes 5
// the smallest k such that applying f_{k+1}, ..., f_3 to 0 gives less than 6; the range is (-1, 3]
Func cur2;
int q = seg.binary_search_from_right(-1, 3, [&](const Func &x){
    Func t = cur2(x);   // x + cur2
    if (t.b >= 6) return false;
    cur2 = t;
    return true;
}); // 2: f_3 gives 0, and f_2 makes 0 -> 3 -> 6
```

### Example: dynamic nodes on a large range

```cpp
SegTree seg(dynamic_storage, -1000000000, 1000000000, 0LL, std::plus<>());
seg.modify(-5, -4, [&](long long &x){ x += 3; });
seg.modify(999999999, 1000000000, [&](long long &x){ x += 4; });
long long s = seg.query(-1000000000, 1000000000); // 7
```

### Example: range $k$-th smallest with a persistent tree

Version $i$ counts the values among `a[0, i)`, and the two versions are walked together.

```cpp
std::vector<int> a{2, 0, 3, 1, 3}; // values in [0, m)
int m = 4;
SegTree seg(persistent_storage, 0, m, 0, std::plus<>());
std::vector<int> version{seg.rt};
for (int x : a) {
    seg.modify(x, x + 1, [&](int &c){ c++; });
    version.push_back(seg.rt);
}
// the k-th smallest (0-indexed) of a[l, r)
auto kth = [&](int l, int r, int k){
    return seg.binary_search_from_left(std::array{version[r], version[l]}, 0, m, [&](int cr, int cl){
        if (cr - cl > k) return false;
        k -= cr - cl;
        return true;
    });
};
int x = kth(1, 5, 2); // 3
```

### Example: segment tree merging

One dynamic tree per vertex, sharing the storage. The root of an empty tree is `0`.

```cpp
int n = 4, m = 10;
std::vector<int> color{3, 5, 3, 7};
SegTree seg(dynamic_storage, 0, m, 0, std::plus<>());
std::vector<int> root(n);
for (int v = 0; v < n; v++) root[v] = seg.modify(0, color[v], color[v] + 1, [&](int &c){ c++; });
// merge vertices 1, 2, 3 into 0
for (int v = 1; v < n; v++) root[0] = seg.merge(root[0], root[v], std::plus<>());
int cnt3 = seg.get(root[0], 3);                // 2
int next_color = seg.binary_search_from_left(root[0], 4, m, [&](int c){ return c == 0; }); // 5
```
