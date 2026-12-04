---
title: Treap
documentation_of: ../../DataStructure/Treap.hpp
---

A treap with split and merge, for sequences (split by position) and ordered sets (split by value). It shares the [node operations](NodeOperation.hpp) of [SegTree](SegmentTree.hpp): `combine`, `lazy_tag` and `NoPush`.

## Trees and nodes

One `Treap` object is a pool of nodes that holds many trees. A tree is the index of its root, and `0` is the empty tree. Every operation takes roots and returns roots; keep them yourself, e.g. `auto [a, b] = tr.split(rt, k);` and later `rt = tr.merge(a, b);`. After a split or merge, use only the roots it returns, not the old ones.

Each node stores its own element `val` of type `V`, and the aggregate `sub` of its subtree, of type `S`: `combine` over the elements from left to right, each converted by `S(v)`. As in `SegTree`, `combine` needs no identity element. Unlike `SegTree`, a node knows the size of its subtree, so splitting by position and `kth` need nothing in `V` or `S`.

Usually `S` is `V`. They differ when the aggregate needs more than an element, e.g. a pending tag with a custom push, or a count that a single element does not need.

:::struct{name="Treap::Node" pattern="struct Node {"}

```cpp
struct Node {
    V val;         // the element of this node
    S sub;         // combine over the subtree, with the pending tag
    int sz;        // the size of the subtree
    std::array<int, 2> ch;
    bool rev;      // the children are swapped, but their subtrees are not reversed yet
};
```

With `lazy_tag`, `S` is `LazyNode<V, T>`. The nodes are in the public vector `t`, so `tr.t[x]` is the node `x`.

> [!WARNING]
> Ancestors of a node may hold pending tags and reversals, so `tr.t[x].val` is only up to date if `x` was reached from the root by `kth`, or `x` is a root. `t[0]` is a dummy node; its `sz` is `0`, and nothing else in it is meaningful.

:::

## Treap

::::struct{name="Treap"}

```cpp
template<typename V, typename S = V, typename Combine = KeepLast<V>, typename Push = NoPush, typename Reverse = NoReverse>
struct Treap;

auto make_treap<V>(Combine combine = KeepLast<V>(), Push push = NoPush(), Reverse rev_fn = NoReverse());
auto make_treap<V, S>(Combine combine, Push push = NoPush(), Reverse rev_fn = NoReverse());
```

Create a treap with `make_treap<V>(...)` or `make_treap<V, S>(...)`, which deduce the rest. Without `S`, it is `V`, or `LazyNode<V, T>` with `lazy_tag`.

In the functions below, `Value` is what `query` returns: `V` with `lazy_tag`, and `S` otherwise.

- `typename V`: the element type.
- `typename S`: the aggregate type, constructible from `const V &`.
- `Combine combine`: `combine(a, b)` merges the aggregates of the left part `a` and the right part `b`, see [NodeMerger](NodeOperation.hpp). The default `KeepLast<V>` returns `b`, so the aggregate is the last element, which is the maximum in an ordered set. It only works when `S` is `V` or comes from `lazy_tag`.
- `Push push`: `NoPush` by default; see [Lazy propagation](#lazy-propagation).
- `Reverse rev_fn`: `rev_fn(v)` with a `Value &` turns the aggregate of a subtree into the aggregate of the reversed subtree, e.g. swaps the two directions of a composition. `NoReverse` by default, which is correct when `combine` is commutative.
- `std::vector<Node> t`: the nodes; `t[0]` is the empty tree.
- `std::mt19937 rng`: the random generator of `merge`, seeded with a fixed value.

:::function[$O(1)$]{name="seed"}

```cpp
void seed(unsigned s);
```

Reseeds `rng`. With the fixed default seed, the shape of the trees is the same in every run, so the input of a problem with hacks may be built against it; a seed from the time avoids that, e.g. `tr.seed(std::chrono::steady_clock::now().time_since_epoch().count());`.
:::

:::function[$O(1)$]{name="new_node"}

```cpp
int new_node(const V &v);
```

A new tree with the single element `v`.
:::

:::function[$O(n)$]{name="build"}

```cpp
int build(const R &data);
```

A new tree with the elements of a random access range `data`, each converted to `V`.
:::

:::function[$O(\log n)$]{name="merge"}

```cpp
int merge(int a, int b);
int merge(int a, int b, int c, ...);
```

The concatenation of the trees, from left to right. `a` and `b` must not be used afterwards.
:::

:::function[$O(\log n)$]{name="split, split3"}

```cpp
std::pair<int, int> split(int rt, int k);              // [0, k), [k, n)
std::array<int, 3> split3(int rt, int l, int r);       // [0, l), [l, r), [r, n)
```

Splits by position, 0-indexed. Requires $0 \le k \le n$ and $0 \le l \le r \le n$. Parts may be `0`.
:::

:::function[$O(\log n)$]{name="split_by"}

```cpp
std::pair<int, int> split_by(int rt, std::predicate<const V &> auto &&pred);
```

Splits off the longest prefix whose elements all satisfy `pred`. `pred` must be monotone: true on a prefix and false after it, e.g. `y < key` in a sorted tree.
:::

:::function[$O(\log n)$]{name="count"}

```cpp
int count(int rt, std::predicate<const V &> auto &&pred);
```

The length of the prefix that `split_by` would split off, without splitting. With `y < key` in a sorted tree this is the number of elements less than `key`.
:::

:::function[$O(\log n)$]{name="kth"}

```cpp
int kth(int rt, int k);
```

The node of the $k$-th element, 0-indexed. Pushes down along the path, so `t[kth(rt, k)].val` is up to date.
:::

:::function[$O(\log n)$]{name="modify"}

```cpp
void modify(int rt, int k, std::invocable<V &> auto &&f);
```

Calls `f(v)` on the $k$-th element `v`, 0-indexed, and updates the aggregates. The root stays the same.
:::

:::function[$O(\log n)$]{name="binary_search_from_left"}

```cpp
int binary_search_from_left(int rt, std::predicate<const Value &> auto &&pred);
```

The same as [`SegTree::binary_search_from_left`](SegmentTree.hpp) on the whole tree: returns the largest $k \in [0, n]$ such that `check(a[0] + ... + a[k - 1])` holds, with `pred(x)` returning `check(acc + x)` and setting `acc = acc + x` when it returns `true`. `pred` is called on the aggregates of disjoint parts from left to right, and on single elements, converted by `S(v)` so that `pred` sees only one type. To search from a position other than `0`, `split` first.
:::

:::function[$O(\log n)$]{name="binary_search_from_right"}

```cpp
int binary_search_from_right(int rt, std::predicate<const Value &> auto &&pred);
```

> [!WARNING]
> As in [`SegTree::binary_search_from_right`](SegmentTree.hpp), the range is open on the left: the whole tree is $(-1, n - 1]$, and the result is in $[-1, n - 1]$.

The mirror image of `binary_search_from_left`: returns the smallest $k \in [-1, n - 1]$ such that `check(a[k + 1] + ... + a[n - 1])` holds, i.e. `a[k]` is the last element that makes it false. It is `-1` if every suffix is true, and `n - 1` if `a[n - 1]` alone is false. `pred` is called from right to left, so it returns `check(x + acc)` and sets `acc = x + acc` when it returns `true`.
:::

:::function[$O(1)$]{name="size, query"}

```cpp
int size(int rt) const;
Value query(int rt) const;
```

The number of elements, and `combine` over all elements. `query` requires a nonempty tree.
:::

:::function[$O(1)$]{name="reverse"}

```cpp
void reverse(int rt);
```

Reverses the whole tree `rt`, lazily. To reverse a range, `split3` it out first.
:::

:::function[$O(1)$]{name="apply"}

```cpp
void apply(int rt, const T &tag);
```

With [`lazy_tag`](NodeOperation.hpp): applies `tag` to every element of the tree `rt`, lazily. To apply to a range, `split3` it out first.
:::

::::

## Lazy propagation

With `lazy_tag<T>(apply, compose)` everything works as in `SegTree`, and the functions can be shared: a tag goes to `sub` by `give_tag` and to `val` by `apply`. As in `SegTree`, `apply` does not get the length of a subtree, so store it in `V` if needed.

For anything else, keep the pending tag in `S`, and write a custom push. It is called as `push(p, l, r)` on whole `Node`s, so it can change `val` and `sub` and read `sz`. It must move the pending tag of `p.sub` to `l` and `r`, then clear it. To tag a whole tree `rt`, change `tr.t[rt]` in the same way. A function that tags one node, used by both, avoids writing it twice:

```cpp
auto give_tag = [](auto &c, long long t) {  // range add over range sum
    c.val += t;           // the element of c
    c.sub.sum += t * c.sz;
    c.sub.tag += t;       // pending for the children of c
};
```

> [!WARNING]
> Tagging a node `c` means tagging its whole subtree, and the subtree includes the element of `c` itself, so `c.val` must be changed as well as `c.sub`. Forgetting `val` gives wrong answers only sometimes: the next `pull` of `c` (after a split or merge through it) rebuilds `c.sub` from the old `val`, so the element of `c` loses the tag.

* A missing child is passed as the dummy `t[0]`. Writing to it is harmless, but do not read it.
* `push` is called on every node that is passed through, so return early when there is no tag.
* `S(v)` and `combine` must give an empty tag, e.g. by a default member initializer in `S`. A `combine` that returns a child as it is, e.g. `return x.mn < y.mn ? x : y;`, copies its pending tag into the parent; see [NodeMerger](NodeOperation.hpp). With `lazy_tag` this is handled, so `std::ranges::min` is fine.
* `SegTree`'s `LazyPush` does not work here, because it cannot reach `val`.

## Examples

### Example: sequence with range reverse and range sum

```cpp
auto tr = make_treap<long long>(std::plus<>());
int rt = tr.build(std::vector<long long>{1, 2, 3, 4, 5});
auto [a, b, c] = tr.split3(rt, 1, 4);   // [1], [2, 3, 4], [5]
long long s = tr.query(b);              // 9
tr.reverse(b);
rt = tr.merge(a, b, c);                 // 1 4 3 2 5
int x = tr.t[tr.kth(rt, 1)].val;        // 4
```

### Example: insert and erase at a position

```cpp
auto tr = make_treap<int>();
int rt = tr.build(std::vector<int>{10, 20, 30});
auto [l, r] = tr.split(rt, 1);
rt = tr.merge(l, tr.new_node(15), r);   // 10 15 20 30
auto [a, b, c] = tr.split3(rt, 2, 3);
rt = tr.merge(a, c);                    // 10 15 30
```

### Example: ordered set

The elements are kept sorted, and `split_by` and `count` take a predicate that is true on a prefix.

```cpp
auto tr = make_treap<int>();
int rt = 0;
auto insert = [&](int x) {
    auto [l, r] = tr.split_by(rt, [&](int y) { return y < x; });
    rt = tr.merge(l, tr.new_node(x), r);
};
auto erase_one = [&](int x) {
    auto [l, mr] = tr.split_by(rt, [&](int y) { return y < x; });
    auto [m, r] = tr.split(mr, 1);
    if (m && tr.t[m].val == x) m = 0;
    rt = tr.merge(l, m, r);
};
for (int x : {5, 1, 4, 1, 3}) insert(x);
erase_one(1);
int less = tr.count(rt, [](int y) { return y < 4; });  // 2: {1, 3}
int third = tr.t[tr.kth(rt, 2)].val;                   // 4
int mx = tr.query(rt);                                 // 5, with KeepLast
```

### Example: range add, range sum with lazy_tag

```cpp
struct Val {
    long long sum = 0;
    int len = 1;
};
auto tr = make_treap<Val>([](const Val &x, const Val &y) { return Val{x.sum + y.sum, x.len + y.len}; },
                          lazy_tag<long long>([](const Val &v, long long t) { return Val{v.sum + t * v.len, v.len}; },
                                              std::plus<>()));
int rt = tr.build(std::vector<Val>(5));
auto [a, b, c] = tr.split3(rt, 1, 4);
tr.apply(b, 10);
rt = tr.merge(a, b, c);                 // 0 10 10 10 0
long long s = tr.query(rt).sum;         // 30
```

### Example: range add, range sum with a custom push

The elements are plain `long long`, and the aggregate `Sum` holds the pending tag. The push gets whole nodes, so it uses `sz` instead of storing a length.

```cpp
struct Sum {
    long long sum = 0, tag = 0;
    Sum(long long v = 0): sum(v) {}
};
auto give_tag = [](auto &c, long long t) {
    c.val += t;
    c.sub.sum += t * c.sz;
    c.sub.tag += t;
};
auto push = [&](auto &p, auto &l, auto &r) {
    if (!p.sub.tag) return;
    give_tag(l, p.sub.tag);
    give_tag(r, p.sub.tag);
    p.sub.tag = 0;
};
auto tr = make_treap<long long, Sum>([](const Sum &x, const Sum &y) { return Sum(x.sum + y.sum); }, push);
int rt = tr.build(std::vector<long long>(5));
auto [a, b, c] = tr.split3(rt, 1, 4);
give_tag(tr.t[b], 10);
rt = tr.merge(a, b, c);                 // 0 10 10 10 0
long long s = tr.query(rt).sum;         // 30
long long x = tr.t[tr.kth(rt, 2)].val;  // 10
```

### Example: range reverse with a non-commutative combine

The aggregate keeps the composition in both directions, and `rev_fn` swaps them.

```cpp
struct Val {
    std::string fwd, bwd;
};
auto tr = make_treap<Val>([](const Val &x, const Val &y) { return Val{x.fwd + y.fwd, y.bwd + x.bwd}; },
                          NoPush(), [](Val &v) { std::swap(v.fwd, v.bwd); });
int rt = 0;
for (char ch : std::string("abcde")) rt = tr.merge(rt, tr.new_node(Val{{ch}, {ch}}));
auto [a, b, c] = tr.split3(rt, 1, 4);
tr.reverse(b);
rt = tr.merge(a, b, c);
std::string s = tr.query(rt).fwd;       // "adcbe"
```

### Example: longest prefix and suffix with a sum below a value

```cpp
auto tr = make_treap<long long>(std::plus<>());
int rt = tr.build(std::vector<long long>{3, 1, 4, 1, 5});
long long acc = 0;
int p = tr.binary_search_from_left(rt, [&](long long s) {
    if (acc + s >= 8) return false;
    acc += s;
    return true;
});                                     // 2: 3 + 1 = 4, and a[2] = 4 makes it 8
acc = 0;
int q = tr.binary_search_from_right(rt, [&](long long s) {
    if (s + acc >= 8) return false;
    acc = s + acc;
    return true;
});                                     // 2: 1 + 5 = 6, and a[2] = 4 makes it 10
```
