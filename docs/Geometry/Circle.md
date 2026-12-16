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

Exact relations (`count_common_tangents`, `point_to_circle`, `seg_circle_intersect`, ...) compare squared distances in `Sq`; functions that return new points compute in a floating-point type `F`. As in [Line](Line.hpp), the functions are free function templates whose arguments may have different types: points of any type, and several circles or lines converted by [as_common](utils.hpp)`<F>` first, e.g. `count_common_tangents<double>(c1, c2)`.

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
template<typename F = void, GeoCircle C1, GeoCircle C2>
int count_common_tangents(const C1 &c1, const C2 &c2);
```

The relation of two circles, as the number of common tangent lines:

- `4`: separated; `3`: externally tangent; `2`: intersecting at two points;
- `1`: internally tangent; `0`: one strictly inside the other (including concentric).
:::

:::function[$O(1)$]{name="circle_in_circle"}

```cpp
template<typename F = void, GeoCircle C1, GeoCircle C2>
bool circle_in_circle(const C1 &c1, const C2 &c2);
```

Whether the disk `c1` is inside the disk `c2`, touching allowed. Identical circles are allowed and give `true`.
:::

:::function[$O(1)$]{name="point_to_circle"}

```cpp
template<typename F = void, GeoPoint P, GeoCircle C>
int point_to_circle(const P &p, const C &c);
```

`-1` if `p` is inside `c`, `0` on it, `1` outside.
:::

:::function[$O(1)$]{name="circle_line_intersection"}

```cpp
template<typename F = void, GeoCircle C, GeoLine L>
auto circle_line_intersection(const C &c, const L &l);   // std::vector<Point<F>>
```

The intersections of the circle and the (infinite) line, ordered in the direction $l.a \to l.b$. Empty if they do not meet; two equal points if the line is tangent.
:::

:::function[$O(1)$]{name="seg_circle_intersect"}

```cpp
template<typename F = void, GeoLine L, GeoCircle C>
bool seg_circle_intersect(const L &l, const C &c);
```

Whether the segment meets the circle itself (the boundary, not the disk). A segment strictly inside the circle does not. Exact; for integer coordinates it needs $64C^4$ in `__int128`, i.e. $C \le 1.27 \cdot 10^9$.
:::

:::function[$O(1)$]{name="circle_intersection"}

```cpp
template<typename F = void, GeoCircle C1, GeoCircle C2>
auto circle_intersection(const C1 &c1, const C2 &c2);   // std::vector<Point<F>>
```

The intersections of the two circles: the first on the right of $c_1.o \to c_2.o$, the second on the left. Empty if they do not meet; two equal points if they are tangent.
:::

:::function[$O(1)$]{name="point_circle_tangent"}

```cpp
template<typename F = void, GeoPoint P, GeoCircle C>
auto point_circle_tangent(const P &p, const C &c);   // std::vector<Point<F>>
```

The tangent points of the tangent lines from `p`: the first on the right of $c.o \to p$, the second on the left. Empty if `p` is on or inside the circle.
:::

:::function[$O(1)$]{name="external_tangent, internal_tangent"}

```cpp
template<typename F = void, GeoCircle C1, GeoCircle C2>
auto external_tangent(const C1 &c1, const C2 &c2);   // std::vector<Line<F>>
template<typename F = void, GeoCircle C1, GeoCircle C2>
auto internal_tangent(const C1 &c1, const C2 &c2);
```

The common tangents that do not cross the segment $c_1.o\,c_2.o$ (external) or do (internal). Each line goes from its tangent point on `c1` (`a`) to its tangent point on `c2` (`b`). The order of the two lines is unspecified.

The number of lines follows `count_common_tangents`: `external_tangent` returns 2 lines unless one circle is inside the other (1 line if internally tangent, none if strictly inside), and `internal_tangent` returns 2 lines for separated circles, 1 if externally tangent and none otherwise. The circles must not be identical.

> [!NOTE]
> The tangent at the touching point of tangent circles touches both at the same point, so it has no `a` to `b` direction: `a` is the touching point and `b = a + rotate90(c2.o - c1.o)`.

:::

:::function[$O(1)$]{name="triangle_circle_intersection_area"}

```cpp
template<typename F = void, GeoCircle C, GeoPoint A, GeoPoint B>
auto triangle_circle_intersection_area(const C &c, const A &a, const B &b);   // F
```

The signed area of the intersection of the disk and the triangle $(c.o, a, b)$: positive if $(c.o, a, b)$ is counterclockwise.
:::

:::function[$O(n)$]{name="polygon_circle_intersection_area"}

```cpp
template<typename F = void, typename T, Bound B, GeoCircle C>
auto polygon_circle_intersection_area(const std::vector<Point<T, B>> &poly, const C &c);   // F
```

The signed area of the intersection of the polygon and the disk: positive if the polygon is counterclockwise. The polygon may be non-convex. It sums `triangle_circle_intersection_area` over the edges.
:::

:::function[$O(1)$]{name="circle_intersection_area"}

```cpp
template<typename F = void, GeoCircle C1, GeoCircle C2>
auto circle_intersection_area(const C1 &c1, const C2 &c2);   // F
```

The area of the intersection of the two disks.
:::

::::

:::concept{name="GeoCircle"}

```cpp
template<typename O>
concept GeoCircle = is_circle<O>;   // O is some Circle<T, C>
```

:::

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
for (auto l : internal_tangent(c1, c2)) res.emplace_back(l.a);   // the touching point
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
