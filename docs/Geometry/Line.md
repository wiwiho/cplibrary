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

The same struct stands for a line through `a` and `b`, the segment $ab$, or the ray from `a` towards `b`; the function name says which (`seg_` for segments, `ray_` for rays, the rest for lines). The direction is $a \to b$, and "left" and "right" are relative to it. Most operations are friend functions found by argument-dependent lookup.

- `typename T`, `Bound C`: as in [Point](Point.hpp); `C` bounds the coordinates of both points.
- `Pt a, b`: the two points. Functions that need a direction require `a != b`, except where stated.
- `Pt`: `Point<T, C>`.
- `value_type`, `bound`: `T` and `C`.

> [!NOTE]
> Some exact functions need more than $2C^2$. `intersection_side` (and so [half_plane_intersection](HalfPlaneIntersection.hpp)) needs $64C^4$ in `__int128`, i.e. $C \le 1.27 \cdot 10^9$: `Line<int>` works, `Line<long long>` with its default bound $10^{18}$ does not compile. Comparing two squared distances needs $512C^6$, i.e. $C \le 8.3 \cdot 10^5$.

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

:::function[$O(1)$]{name="parallel, same_direction" pattern="friend bool parallel\(const Line"}

```cpp
friend bool parallel(const Line &l1, const Line &l2);
friend bool same_direction(const Line &l1, const Line &l2);
```

On the directions, see [Point](Point.hpp). Overlapping lines are also parallel.
:::

:::function[$O(1)$]{name="side"}

```cpp
friend int side(const Pt &p, const Line &l);   // ori(l.a, l.b, p)
```

`1` if `p` is on the left of `l`, `-1` on the right, `0` on the line.
:::

:::function[$O(1)$]{name="projection, reflection"}

```cpp
template<typename F = DefaultFloat<T>> friend Point<F> projection(const Pt &p, const Line &l);
template<typename F = DefaultFloat<T>> friend Point<F> reflection(const Pt &p, const Line &l);
```

The foot of the perpendicular from `p` to the line, and the mirror image of `p`.
:::

:::function[$O(1)$]{name="line_intersection"}

```cpp
template<typename F = DefaultFloat<T>>
friend Point<F> line_intersection(const Line &l1, const Line &l2);
```

The intersection of the two lines. They must not be parallel; nothing checks it.
:::

:::function[$O(1)$]{name="intersection_side"}

```cpp
friend int intersection_side(const Line &l1, const Line &l2, const Line &l);
```

`side` of the intersection of `l1` and `l2` relative to `l`, computed exactly without the intersection itself, in `Fit<T, 64C^4>`. `l1` and `l2` must not be parallel.
:::

:::function[$O(1)$]{name="point_on_seg, point_strictly_on_seg"}

```cpp
friend bool point_on_seg(const Pt &p, const Line &l);            // endpoints included
friend bool point_strictly_on_seg(const Pt &p, const Line &l);   // endpoints excluded
```

`point_on_seg` also works when `l.a == l.b`.
:::

:::function[$O(1)$]{name="seg_intersect, seg_strictly_intersect"}

```cpp
friend bool seg_intersect(const Line &l1, const Line &l2);
friend bool seg_strictly_intersect(const Line &l1, const Line &l2);
```

Whether the two segments share a point. `seg_strictly_intersect` is true only if they cross at a single point that is not an endpoint of either; overlapping collinear segments are not strictly intersecting.
:::

:::function[$O(1)$]{name="ray_intersect"}

```cpp
friend bool ray_intersect(const Line &l1, const Line &l2);
```

Whether the two rays meet at a point other than their sources. Parallel rays, including overlapping ones, never intersect, and neither do rays that meet at a source.
:::

:::function[$O(1)$]{name="point_to_line_dist2, point_to_seg_dist2, seg_dist2"}

```cpp
friend auto point_to_line_dist2(const Pt &p, const Line &l);
friend auto point_to_seg_dist2(const Pt &p, const Line &l);
friend auto seg_dist2(const Line &l1, const Line &l2);
```

Exact squared distances. For integer `T` they return a [Ratio](utils.hpp)`<T, 64C^4, 8C^2>`, otherwise `T`. A segment or line with `a == b` is treated as the point `a`.

> [!WARNING]
> Comparing two of these ratios cross-multiplies them in $512C^6$, which fits in `__int128` only for $C \le 8.3 \cdot 10^5$; otherwise it fails to compile. `seg_dist2` compares them internally. For larger coordinates use the floating-point versions below.

:::

:::function[$O(1)$]{name="point_to_line_dist, point_to_seg_dist, seg_dist"}

```cpp
template<typename F = DefaultFloat<T>> friend F point_to_line_dist(const Pt &p, const Line &l);
template<typename F = DefaultFloat<T>> friend F point_to_seg_dist(const Pt &p, const Line &l);
template<typename F = DefaultFloat<T>> friend F seg_dist(const Line &l1, const Line &l2);
```

Distances in `F`. A segment or line with `a == b` is treated as the point `a`.
:::

::::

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

### Example: which side of a line two lines meet on

```cpp
using Ln = Line<int>;
using Pt = Ln::Pt;
Ln l1(Pt(0, 0), Pt(2, 2)), l2(Pt(0, 2), Pt(2, 0)), l(Pt(0, 0), Pt(1, 0));
int s = intersection_side(l1, l2, l);   // 1: (1, 1) is on the left of l
```
