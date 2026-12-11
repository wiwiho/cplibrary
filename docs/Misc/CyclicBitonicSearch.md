---
title: Cyclic Bitonic Search
documentation_of: ../../Misc/CyclicBitonicSearch.hpp
---

Binary search for the maximum of a cyclic sequence that rises and then falls, such as the projections of the vertices of a convex polygon onto a direction.

:::function[$O(\log n)$]{name="cyclic_bitonic_search"}

```cpp
template<typename Better>
int cyclic_bitonic_search(int n, Better better);
```

An index $i$ of a maximum of $f(0), \dots, f(n - 1)$: no $j$ satisfies `better(j, i)`.

- `int n`: the length, at least $1$.
- `Better better`: `better(a, b)` is $f(a) > f(b)$, called with indices in $[0, n)$.

$f$ must be bitonic up to rotation: after some rotation it rises strictly, stays at its maximum for any number of indices, and falls strictly, with at most two equal values at the minimum. Otherwise the search may fail.

> [!NOTE]
> A longer plateau at the minimum cannot be allowed by any $O(\log n)$ search: in $0, 0, \dots, 0, 1, 0, \dots, 0$, nothing tells on which side the $1$ is. For convex polygons the plateaus are at most an edge, i.e. two vertices, as there are no collinear vertices.
:::

## Examples

### Example: farthest vertex of a convex polygon in a direction

This is `convex_extreme` of [Convex](Geometry/Convex.hpp).

```cpp
std::vector<Point<int>> poly{ {0, 0}, {4, 0}, {5, 2}, {3, 4}, {0, 3} };   // counterclockwise
Point<int> dir(1, 2);
int i = cyclic_bitonic_search(std::ssize(poly), [&](int a, int b) { return dot(dir, poly[a]) > dot(dir, poly[b]); });
// i = 3: (3, 4)
```

### Example: maximum of a rotated unimodal array

```cpp
std::vector<int> f{5, 7, 9, 8, 3, 1, 2};
int i = cyclic_bitonic_search(std::ssize(f), [&](int a, int b) { return f[a] > f[b]; });   // 2
```
