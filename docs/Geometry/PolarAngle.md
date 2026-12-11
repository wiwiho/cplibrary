---
title: Polar Angle
documentation_of: ../../Geometry/PolarAngle.hpp
---

Exact comparison of vectors by polar angle, for sorting points around a center without `atan2`.

:::function[$O(1)$]{name="half_plane"}

```cpp
template<GeoPoint P>
int half_plane(const P &a, const P &base = P(1, 0));
```

`0` if the angle from `base` counterclockwise to `a` is in $[0, \pi)$, `1` if it is in $[\pi, 2\pi)$. The zero vector gives `0`.
:::

:::function[$O(1)$]{name="polar_compare"}

```cpp
template<GeoPoint P>
bool polar_compare(const P &a, const P &b, const P &base = P(1, 0));
```

Whether `a` comes before `b` when vectors are ordered by the angle from `base`, counterclockwise in $[0, 2\pi)$. Vectors in the same direction are ordered by length, and the zero vector comes first. It is a strict weak order, so it can be passed to `std::ranges::sort`. Exact for integer coordinates.

- `a`, `b`, `base`: of the same point type; for differences of points such as `p - o`, that is the type of the difference.

- `base`: the direction of angle $0$; must not be zero.
:::

## Examples

### Example: sort points around a center

```cpp
using Pt = Point<int>;
std::vector<Pt> pts{ {1, 1}, {-1, 0}, {0, -2}, {2, 0}, {1, 0} };
Pt o(0, 0);
std::ranges::sort(pts, [&](const Pt &a, const Pt &b) { return polar_compare(a - o, b - o); });
// (1, 0), (2, 0), (1, 1), (-1, 0), (0, -2)
```

### Example: only the direction matters

If all vectors are in the same half-plane, e.g. after flipping those in the other one, a single `cross` sorts them, and is much faster than `polar_compare`.

```cpp
using Pt = Point<int>;
std::vector<Pt> v{ {-1, 1}, {1, 0}, {0, 3}, {2, 1} };   // all in [0, pi)
std::ranges::sort(v, [](const Pt &a, const Pt &b) { return sgn(cross(a, b)) > 0; });
// (1, 0), (2, 1), (0, 3), (-1, 1)
```

### Example: start from another direction

```cpp
using Pt = Point<int>;
std::vector<Pt> v{ {1, 0}, {0, 1}, {-1, 0}, {0, -1} };
Pt base(0, -1);
std::ranges::sort(v, [&](const Pt &a, const Pt &b) { return polar_compare(a, b, base); });
// (0, -1), (1, 0), (0, 1), (-1, 0)
```
