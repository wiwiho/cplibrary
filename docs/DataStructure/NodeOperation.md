---
title: Node Operations
documentation_of: ../../DataStructure/NodeOperation.hpp
---

The node operations shared by [SegTree](SegmentTree.hpp) and [Treap](Treap.hpp): the concept of `combine`, `NoPush`, and `lazy_tag` for the common case of lazy propagation.

:::concept{name="NodeMerger"}
The type of `combine`, which merges the left part `a` and the right part `b`. No identity element is needed.

::source

- `combine(a, b)`: with `const Node &` arguments, convertible to `Node`.

A `combine` written on `V` also works for `LazyNode<V, T>`, since it converts from and to `V`.

> [!WARNING]
> The result of `combine` becomes the parent, so it must not carry a pending tag. A `combine` that returns one of its arguments as it is, such as `std::ranges::min` or `[](auto &l, auto &r) { return l.mn < r.mn ? l : r; }`, copies the pending tag of a child into the parent, and that tag is applied twice later. It compiles without warnings and gives wrong answers only sometimes.
>
> With `lazy_tag` this is handled: the structures keep only the value of the result (see [`lazy_tag`](#function-lazy_tag)). With a custom node that holds a tag, build the result as a new node instead.

:::

:::struct{name="NoPush"}

```cpp
struct NoPush;
```

The push of a structure without tags. It does nothing.
:::

:::function{name="lazy_tag"}

```cpp
template<typename T> LazyTag lazy_tag(Apply apply, Compose compose);
template<typename T> LazyTag lazy_tag(Apply apply);   // compose = apply
```

Builds the push for the common case of one value of type `V` and one tag of type `T`. The structure then stores `LazyNode<V, T>` instead of `V` where it keeps aggregates.

```cpp
V combine(const V &a, const V &b);
V apply(const V &v, const T &t);         // the value after applying t
T compose(const T &old, const T &t);     // the tag of applying old, then t
```

- `T`: the only template argument to write; `V` comes from the structure.
- `apply`, `compose`: only called with real tags. `lazy_tag<T>(f)` uses `f` for both, e.g. `std::plus<>()` for range add over range min, or `[](V, T t) { return t; }` for range assign over range min.

* `apply` does not get the length of a node. If it needs it, as in range add over range sum, store it in `V`.
* `give_tag(x, t)` applies `t` to a `LazyNode` `x`: changes its value by `apply` and composes `t` into its pending tag.
* `combine` may also return a `LazyNode`, e.g. `std::ranges::min` for range min: a `LazyNode` compares by its value, through the conversion to `V`. Only the value of the result is kept, by `to_node`, so a tag that came with it is dropped.
  :::

:::struct{name="LazyNode<V, T>"}

```cpp
template<typename V, typename T> struct LazyNode;
```

A value with an optional pending tag, the node type with `lazy_tag`. It converts from and to `V`.

- `val`: the value.
- `tag`: a `std::optional<T>`, so no identity tag is needed.
  :::

:::function{name="to_node, is_lazy_node" pattern="Node to_node"}

```cpp
template<typename Node> Node to_node(const auto &x);
template<typename Node> constexpr bool is_lazy_node;
```

Converts the result of `combine` to `Node`, as `SegTree` and `Treap` do when they pull. For `LazyNode<V, T>` it keeps only the value, converted to `const V &`, so the tag is always empty. Any other `Node` is copy-initialized from `x`, tag included.

`is_lazy_node<Node>` tells whether `Node` is a `LazyNode`.
:::

:::type{name="NodeOf<V, Push>" pattern="using NodeOf"}

```cpp
template<typename V, typename Push> using NodeOf;
```

The type that stores an aggregate of `V` with `Push`: `LazyNode<V, T>` with `lazy_tag<T>`, and `V` otherwise.
:::

## Examples

### Example: the same lazy_tag in a segment tree and a treap

```cpp
struct Val {
    long long sum = 0;
    int len = 1;
};
auto combine = [](const Val &x, const Val &y) { return Val{x.sum + y.sum, x.len + y.len}; };
auto push = lazy_tag<long long>([](const Val &v, long long t) { return Val{v.sum + t * v.len, v.len}; },
                                std::plus<>());
SegTree seg(std::vector<Val>(5), combine, push);
seg.apply(1, 4, 10);
long long s1 = seg.query(0, 5).sum;     // 30
auto tr = make_treap<Val>(combine, push);
auto [a, b, c] = tr.split3(tr.build(std::vector<Val>(5)), 1, 4);
tr.apply(b, 10);
long long s2 = tr.query(tr.merge(a, b, c)).sum; // 30
```
