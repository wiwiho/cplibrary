---
title: Combinations
documentation_of: ../../Misc/Combinations.hpp
---

Range adaptors in the namespace `vw` (see [Views](Views.hpp)) that enumerate the $K$-tuples of elements of a range, with $K$ fixed at compile time so that a tuple can be unpacked by `auto [a, b, c]`: the $\binom{n}{K}$ combinations, the $\binom{n + K - 1}{K}$ combinations with replacement, and the $n^K$ elements of the Cartesian power. Pipe `std::views::iota(0, n)` to get indices.

:::variable[$O(K)$ per element]{name="vw::combinations, vw::combinations_with_replacement, vw::product" pattern="auto combinations ="}

```cpp
template<int K> inline constexpr auto combinations = tuples<K, true, true>;
template<int K> inline constexpr auto combinations_with_replacement = tuples<K, true, false>;
template<int K> inline constexpr auto product = tuples<K, false, false>;
```

`a | vw::combinations<K>` and the others are views of the tuples $(a_{i_1}, \dots, a_{i_K})$, in lexicographic order of $(i_1, \dots, i_K)$:

| Adaptor | Indices | Count |
| --- | --- | --- |
| `vw::combinations<K>` | $i_1 < i_2 < \dots < i_K$ | $\binom{n}{K}$ |
| `vw::combinations_with_replacement<K>` | $i_1 \le i_2 \le \dots \le i_K$ | $\binom{n + K - 1}{K}$ |
| `vw::product<K>` | any | $n^K$ |

- `int K`: the length of a tuple, at least $1$.
- `a`: any random access range. An lvalue is referenced and must outlive the view; a temporary such as `std::views::iota(0, n)` is moved into it.

A tuple is a `std::tuple` of references into `a` if `a` has references, e.g. a `std::vector`, so the elements can be modified. Otherwise, e.g. for `std::views::iota(0, n)`, it is a `std::array` of values, which can also be indexed at runtime: `c[v]`. The view is a forward range, so it can be piped into `std::views::filter` and the like. It is empty if $n = 0$, or if $n < K$ for `vw::combinations`.

The amortized cost per tuple is $O(1)$, but it is still about 4 times slower than nested `for` loops, which matters when there are $10^8$ tuples.
:::

:::struct{name="vw::IndexTuples<K, Sorted, Distinct>" pattern="struct IndexTuples"}

```cpp
template<int K, bool Sorted, bool Distinct>
struct IndexTuples;
```

The view of the index arrays `std::array<int, K>` behind the adaptors: those in $[0, n)^K$ that are nondecreasing if `Sorted`, and have no repeated index if `Distinct`. `Distinct` requires `Sorted`.

- `int n`: the number of indices.
:::

## Examples

### Example: all triangles of a point set

```cpp
std::vector<Point<int>> pts{ {0, 0}, {2, 0}, {1, 1}, {0, 2}, {2, 2} };
int degenerate = 0;
for (auto [a, b, c] : pts | vw::combinations<3>) degenerate += ori(a, b, c) == 0;   // 2
```

### Example: pairs of indices

```cpp
std::vector<int> a{4, 1, 3, 2};
int inversions = 0;
for (auto [i, j] : std::views::iota(0, int(a.size())) | vw::combinations<2>) inversions += a[i] > a[j];   // 4
```

### Example: all colorings of 3 vertices with k colors

```cpp
std::vector<std::pair<int, int>> edges{ {0, 1}, {1, 2}, {2, 0} };
int k = 3, proper = 0;
for (auto c : std::views::iota(0, k) | vw::product<3>)   // the color of vertex v is c[v]
    proper += std::ranges::all_of(edges, [&](auto e) { return c[e.first] != c[e.second]; });   // 6
```

### Example: multisets of K items

```cpp
std::vector<int> price{3, 5, 7};
int cnt = 0;   // buy two items, possibly the same one twice, for exactly 10
for (auto [x, y] : price | vw::combinations_with_replacement<2>) cnt += x + y == 10;   // 2: {3, 7}, {5, 5}
```
