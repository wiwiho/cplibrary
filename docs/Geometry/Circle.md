---
title: Circle
documentation_of: ../../Geometry/Circle.hpp
---

A circle with a center and a radius, with the relation of two circles, intersections with lines and circles, tangents, and intersection areas.

::::struct{name="Circle<T, C>"}

```cpp
template<typename T, Bound C = default_bound<T>>
struct Circle;
```

Most operations are friend functions found by argument-dependent lookup. Exact relations (`count_common_tangents`, `point_to_circle`, `seg_circle_intersect`, ...) compare squared distances in `Sq`; functions that return new points compute in a floating-point type `F`.

- `typename T`, `Bound C`: as in [Point](Point.hpp). `C` bounds the coordinates of the center and the radius.
- `Pt o`: the center.
- `T r`: the radius.
- `Pt`, `Ln`: `Point<T, C>` and `Line<T, C>`.
- `Sq`: `Fit<T, 8C^2>`, which holds squared distances, e.g. `long long` for `Circle<int>`.
- `value_type`, `bound`: `T` and `C`.

> [!WARNING]
> The functions on two circles require that the circles are not identical, unless stated otherwise.

:::function{name="Circle"}

```cpp
Circle();                         // center (0, 0), radius 0
Circle(const Pt &_o, T _r);
template<typename U, Bound D>
explicit(...) Circle(const Circle<U, D> &c);   // converts the center and the radius
```

The converting constructor is implicit under the same rule as that of [Point](Point.hpp).

:::

:::function[$O(1)$]{name="count_common_tangents"}

```cpp
friend int count_common_tangents(const Circle &c1, const Circle &c2);
```

The relation of two circles, as the number of common tangent lines:

- `4`: separated; `3`: externally tangent; `2`: intersecting at two points;
- `1`: internally tangent; `0`: one strictly inside the other (including concentric).
:::

:::function[$O(1)$]{name="circle_in_circle"}

```cpp
friend bool circle_in_circle(const Circle &c1, const Circle &c2);
```

Whether the disk `c1` is inside the disk `c2`, touching allowed. Identical circles are allowed and give `true`.
:::

:::function[$O(1)$]{name="point_to_circle"}

```cpp
friend int point_to_circle(const Pt &p, const Circle &c);
```

`-1` if `p` is inside `c`, `0` on it, `1` outside.
:::

:::function[$O(1)$]{name="circle_line_intersection"}

```cpp
template<typename F = DefaultFloat<T>>
friend std::vector<Point<F>> circle_line_intersection(const Circle &c, const Ln &l);
```

The intersections of the circle and the (infinite) line, ordered in the direction $l.a \to l.b$. Empty if they do not meet; two equal points if the line is tangent.
:::

:::function[$O(1)$]{name="seg_circle_intersect"}

```cpp
friend bool seg_circle_intersect(const Ln &l, const Circle &c);
```

Whether the segment meets the circle itself (the boundary, not the disk). A segment strictly inside the circle does not. Exact; for integer coordinates it needs $64C^4$ in `__int128`, i.e. $C \le 1.27 \cdot 10^9$.
:::

:::function[$O(1)$]{name="circle_intersection"}

```cpp
template<typename F = DefaultFloat<T>>
friend std::vector<Point<F>> circle_intersection(const Circle &c1, const Circle &c2);
```

The intersections of the two circles: the first on the right of $c_1.o \to c_2.o$, the second on the left. Empty if they do not meet; two equal points if they are tangent.
:::

:::function[$O(1)$]{name="point_circle_tangent"}

```cpp
template<typename F = DefaultFloat<T>>
friend std::vector<Point<F>> point_circle_tangent(const Pt &p, const Circle &c);
```

The tangent points of the tangent lines from `p`: the first on the right of $c.o \to p$, the second on the left. Empty if `p` is on or inside the circle.
:::

:::function[$O(1)$]{name="external_tangent, internal_tangent"}

```cpp
template<typename F = DefaultFloat<T>>
friend std::vector<Line<F>> external_tangent(const Circle &c1, const Circle &c2);
template<typename F = DefaultFloat<T>>
friend std::vector<Line<F>> internal_tangent(const Circle &c1, const Circle &c2);
```

The common tangents that do not cross the segment $c_1.o\,c_2.o$ (external) or do (internal). Each line goes from its tangent point on `c1` (`a`) to its tangent point on `c2` (`b`). The order of the two lines is unspecified.

> [!WARNING]
> A tangent that touches both circles at the same point, i.e. at the tangency point of tangent circles, is not returned. Get it from `circle_intersection` when `count_common_tangents` is `1` or `3`; see the example.

:::

:::function[$O(1)$]{name="triangle_circle_intersection_area"}

```cpp
template<typename F = DefaultFloat<T>>
friend F triangle_circle_intersection_area(const Circle &c, const Pt &a, const Pt &b);
```

The signed area of the intersection of the disk and the triangle $(c.o, a, b)$: positive if $(c.o, a, b)$ is counterclockwise.
:::

:::function[$O(n)$]{name="polygon_circle_intersection_area"}

```cpp
template<typename F = DefaultFloat<T>>
friend F polygon_circle_intersection_area(const std::vector<Pt> &poly, const Circle &c);
```

The signed area of the intersection of the polygon and the disk: positive if the polygon is counterclockwise. The polygon may be non-convex. It sums `triangle_circle_intersection_area` over the edges.
:::

:::function[$O(1)$]{name="circle_intersection_area"}

```cpp
template<typename F = DefaultFloat<T>>
friend F circle_intersection_area(const Circle &c1, const Circle &c2);
```

The area of the intersection of the two disks.
:::

::::

:::struct{name="CircleType<Pt>" pattern="struct CircleType<Point"}

```cpp
template<typename PointType> struct CircleType;
CircleType<Point<T, C>>::type   // Circle<T, C>
```

The circle type matching a point type, for templates that take a point type.
:::

## Examples

### Example: relation and intersection points of two circles

```cpp
using C = Circle<int>;
C c1(C::Pt(0, 0), 5), c2(C::Pt(8, 0), 5);
int type = count_common_tangents(c1, c2);   // 2
auto ps = circle_intersection(c1, c2);      // (4, -3), (4, 3)
double s = circle_intersection_area(c1, c2);
```

### Example: all common tangent points on the first circle

```cpp
using C = Circle<int>;
C c1(C::Pt(0, 0), 1), c2(C::Pt(2, 0), 1);   // externally tangent
std::vector<Point<double>> res;
for (auto l : external_tangent(c1, c2)) res.emplace_back(l.a);
for (auto l : internal_tangent(c1, c2)) res.emplace_back(l.a);   // none here
if (int type = count_common_tangents(c1, c2); type == 1 || type == 3)
    res.emplace_back(circle_intersection(c1, c2)[0]);
std::ranges::sort(res);   // (0, -1), (0, 1), (1, 0)
```

### Example: area of a polygon inside a circle

```cpp
using C = Circle<int>;
C c(C::Pt(0, 0), 2);
std::vector<C::Pt> poly{ {-1, -1}, {3, -1}, {3, 3}, {-1, 3} };
double s = polygon_circle_intersection_area(poly, c);   // negative for a clockwise polygon
```

### Example: tangent lines from a point

```cpp
using C = Circle<int>;
C c(C::Pt(0, 0), 1);
C::Pt p(2, 0);
auto t = point_circle_tangent(p, c);   // (0.5, -0.866), (0.5, 0.866)
for (auto q : t) assert(sgn(dot(p - q, c.o - q)) == 0);   // perpendicular
```
