---
title: Line
documentation_of: ../../Geometry/Line.hpp
---

A line, segment or ray through two [points](Point.hpp), with projection, intersection, side and distance queries.

::::struct{name="Line<T, C>"}

```cpp
template<typename T, Bound C = default_bound<T>>
struct Line;
```

The same struct stands for a line through `a` and `b`, the segment $ab$, or the ray from `a` towards `b`; the function name says which (`seg_` for segments, `ray_` for rays, the rest for lines). The direction is $a \to b$, and "left" and "right" are relative to it.

- `typename T`, `Bound C`: as in [Point](Point.hpp); `C` bounds the coordinates of both points.
- `Pt a, b`: the two points. Functions that need a direction require `a != b`, except where stated.
- `Pt`: `Point<T, C>`.
- `value_type`, `bound`: `T` and `C`.

The functions below are free function templates, and their arguments may have different types:

- Points (`GeoPoint P`) may be of any type, e.g. a `Point<double>` against a `Line<int>`; see [Point](Point.hpp).
- Two or more lines (`GeoLine L1, L2`) are first converted by [as_common](utils.hpp)`<F>`: to the common value type and the largest bound, which needs no range check, or to `F` with its default bound if `F` is given. E.g. `seg_intersect(Line<int>(), Line<long long, 1e6>())` computes in `Line<long long, 1e9>`, and `seg_intersect<double>(l1, l2)` in `Line<double>`.
- Functions with a non-exact result take `F` as the floating-point type of the result instead, `double` by default for integer coordinates.

> [!NOTE]
> Some exact functions need more than $2C^2$. `intersection_side` (and so [half_plane_intersection](HalfPlaneIntersection.hpp)) needs $64C^4$ in `__int128`, i.e. $C \le 1.27 \cdot 10^9$: `Line<int>` works, `Line<long long>` with its default bound $10^{18}$ does not compile. Comparing two squared distances needs $512C^6$, i.e. $C \le 8.3 \cdot 10^5$. When a bound is too large, give a smaller one, or compute in floating point with `<double>`, e.g. `intersection_side<double>(l1, l2, l)`.

:::function{name="Line" pattern="Line\(\) \{"}

```cpp
Line();
Line(const Pt &_a, const Pt &_b);
template<typename U, Bound D>
explicit(...) Line(const Line<U, D> &l);   // converts both points
```

The converting constructor is implicit under the same rule as that of [Point](Point.hpp).
:::

:::function[$O(1)$]{name="direction"}

```cpp
auto direction() const;   // b - a, with bound 2C
```

:::

:::function[$O(1)$]{name="parallel, same_direction" pattern="bool parallel\(const L1"}

```cpp
template<typename F = void, GeoLine L1, GeoLine L2> bool parallel(const L1 &l1, const L2 &l2);
template<typename F = void, GeoLine L1, GeoLine L2> bool same_direction(const L1 &l1, const L2 &l2);
```

On the directions, see [Point](Point.hpp). Overlapping lines are also parallel.
:::

:::function[$O(1)$]{name="side"}

```cpp
template<GeoPoint P, GeoLine L>
int side(const P &p, const L &l);   // ori(l.a, l.b, p)
```

`1` if `p` is on the left of `l`, `-1` on the right, `0` on the line.
:::

:::function[$O(1)$]{name="projection, reflection"}

```cpp
template<typename F = void, GeoPoint P, GeoLine L> auto projection(const P &p, const L &l);   // Point<F>
template<typename F = void, GeoPoint P, GeoLine L> auto reflection(const P &p, const L &l);
```

The foot of the perpendicular from `p` to the line, and the mirror image of `p`.
:::

:::function[$O(1)$]{name="line_intersection"}

```cpp
template<typename F = void, GeoLine L1, GeoLine L2>
auto line_intersection(const L1 &l1, const L2 &l2);   // Point<F>
```

The intersection of the two lines. They must not be parallel; nothing checks it.
:::

:::function[$O(1)$]{name="intersection_side"}

```cpp
template<typename F = void, GeoLine L1, GeoLine L2, GeoLine L3>
int intersection_side(const L1 &l1, const L2 &l2, const L3 &l);
```

`side` of the intersection of `l1` and `l2` relative to `l`, computed exactly without the intersection itself, in `Fit<T, 64C^4>`. `l1` and `l2` must not be parallel.
:::

:::function[$O(1)$]{name="point_on_line, point_on_seg, point_strictly_on_seg"}

```cpp
template<GeoPoint P, GeoLine L> bool point_on_line(const P &p, const L &l);           // side(p, l) == 0
template<GeoPoint P, GeoLine L> bool point_on_seg(const P &p, const L &l);            // endpoints included
template<GeoPoint P, GeoLine L> bool point_strictly_on_seg(const P &p, const L &l);   // endpoints excluded
```

`point_on_line` requires `l.a != l.b`; `point_on_seg` also works when `l.a == l.b`.
:::

:::function[$O(1)$]{name="seg_intersect, seg_strictly_intersect"}

```cpp
template<typename F = void, GeoLine L1, GeoLine L2> bool seg_intersect(const L1 &l1, const L2 &l2);
template<typename F = void, GeoLine L1, GeoLine L2> bool seg_strictly_intersect(const L1 &l1, const L2 &l2);
```

Whether the two segments share a point. `seg_strictly_intersect` is true only if they cross at a single point that is not an endpoint of either; overlapping collinear segments are not strictly intersecting.
:::

:::function[$O(1)$]{name="line_seg_intersect, line_seg_strictly_intersect"}

```cpp
template<typename F = void, GeoLine L1, GeoLine L2> bool line_seg_intersect(const L1 &l, const L2 &s);
template<typename F = void, GeoLine L1, GeoLine L2> bool line_seg_strictly_intersect(const L1 &l, const L2 &s);
```

Whether the line `l` meets the segment `s`; `l.a != l.b` is required. `line_seg_strictly_intersect` is true only if they cross at a single point that is not an endpoint of `s`; a segment lying on the line or touching it at an endpoint does not count.
:::

:::function[$O(1)$]{name="ray_intersect"}

```cpp
template<typename F = void, GeoLine L1, GeoLine L2>
bool ray_intersect(const L1 &l1, const L2 &l2);
```

Whether the two rays meet at a point other than their sources. Parallel rays, including overlapping ones, never intersect, and neither do rays that meet at a source.
:::

:::function[$O(1)$]{name="point_to_line_dist2, point_to_seg_dist2, seg_dist2"}

```cpp
template<typename F = void, GeoPoint P, GeoLine L> auto point_to_line_dist2(const P &p, const L &l);
template<typename F = void, GeoPoint P, GeoLine L> auto point_to_seg_dist2(const P &p, const L &l);
template<typename F = void, GeoLine L1, GeoLine L2> auto seg_dist2(const L1 &l1, const L2 &l2);
```

Exact squared distances, computed after `as_common<F>` of the arguments, including the point. For an integer value type `T` they return a [Ratio](utils.hpp)`<T, 64C^4, 8C^2>`, where `C` is the largest bound of the arguments, otherwise `T`. A segment or line with `a == b` is treated as the point `a`.

> [!WARNING]
> Comparing two of these ratios cross-multiplies them in $512C^6$, which fits in `__int128` only for $C \le 8.3 \cdot 10^5$; otherwise it fails to compile. `seg_dist2` compares them internally. For larger coordinates use `<double>` or the floating-point versions below.

:::

:::function[$O(1)$]{name="point_to_line_dist, point_to_seg_dist, seg_dist"}

```cpp
template<typename F = void, GeoPoint P, GeoLine L> auto point_to_line_dist(const P &p, const L &l);   // F
template<typename F = void, GeoPoint P, GeoLine L> auto point_to_seg_dist(const P &p, const L &l);
template<typename F = void, GeoLine L1, GeoLine L2> auto seg_dist(const L1 &l1, const L2 &l2);
```

Distances in `F`. A segment or line with `a == b` is treated as the point `a`.
:::

::::

:::concept{name="GeoLine"}

```cpp
template<typename L>
concept GeoLine = is_line<L>;   // L is some Line<T, C>
```

:::

:::struct{name="LineType<Pt>" pattern="struct LineType<Point"}

```cpp
template<typename PointType> struct LineType;
LineType<Point<T, C>>::type   // Line<T, C>
```

The line type matching a point type, for templates that take a point type.
:::

## Examples

### Example: segment intersection with integer coordinates

```cpp
using Ln = Line<int>;
using Pt = Ln::Pt;
Ln s1(Pt(0, 0), Pt(4, 4)), s2(Pt(0, 4), Pt(4, 0)), s3(Pt(4, 4), Pt(6, 6));
bool x = seg_intersect(s1, s2);             // true
bool y = seg_strictly_intersect(s1, s3);    // false: they touch at (4, 4)
bool z = line_seg_intersect(s3, s2);        // true: the line y = x through s3 meets s2 at (2, 2)
Ln h(Pt(0, 4), Pt(1, 4));
bool w = line_seg_strictly_intersect(h, s1);   // false: y = 4 meets s1 only at its endpoint (4, 4)
bool v = line_seg_intersect(h, s1);            // true
auto p = line_intersection(s1, s2);         // Point<double>(2, 2)
```

### Example: projection and distance

```cpp
using Ln = Line<int>;
using Pt = Ln::Pt;
Ln l(Pt(0, 0), Pt(4, 0));
Pt p(1, 3);
auto h = projection(p, l);                 // (1, 0)
auto r = reflection(p, l);                 // (1, -3)
double d = point_to_line_dist(p, l);       // 3
double e = point_to_seg_dist(Pt(6, 3), l); // sqrt(13)
```

### Example: exact distance comparison

The bound must keep $512C^6$ within `__int128`.

```cpp
using Ln = Line<long long, 1e5>;
using Pt = Ln::Pt;
Ln l(Pt(0, 0), Pt(4, 1));
auto d1 = point_to_seg_dist2(Pt(1, 3), l);   // 121/17
auto d2 = point_to_seg_dist2(Pt(5, 3), l);   // 5
bool closer = d1 < d2;                        // false
double v = double(d1);                        // 7.117...
```

### Example: mixing types

```cpp
std::vector<Point<int>> poly{ {0, 0}, {4, 0}, {4, 4} };
Line<int> l(poly[0], poly[2]);
Point<double> q(1.5, 1.5);
bool on = point_on_seg(q, l);                               // true, with geo_eps<double>
Line<long long, 1e6> m(Point<long long, 1e6>(0, 4), Point<long long, 1e6>(4, 0));
bool x = seg_intersect(l, m);                               // computed in Line<long long, 1e9>
Line<long long> big(Point<long long>(0, 0), Point<long long>(2, 2));
int s = intersection_side<double>(big, m, l);               // 1e18 is too large to compute exactly
```

### Example: which side of a line two lines meet on

```cpp
using Ln = Line<int>;
using Pt = Ln::Pt;
Ln l1(Pt(0, 0), Pt(2, 2)), l2(Pt(0, 2), Pt(2, 0)), l(Pt(0, 0), Pt(1, 0));
int s = intersection_side(l1, l2, l);   // 1: (1, 1) is on the left of l
```
