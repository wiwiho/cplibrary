---
title: Polygon
documentation_of: ../../Geometry/Polygon.hpp
---

Area, point containment, the inside direction at a vertex and union area of polygons, given as `std::vector<Point<T, C>>` of their vertices in order.

:::function[$O(n)$]{name="twice_area"}

```cpp
template<typename T, Bound C>
auto twice_area(const std::vector<Point<T, C>> &poly);   // Fit<T, 8C^2>
```

Twice the signed area: positive if the vertices are counterclockwise, negative if clockwise. Exact for integer coordinates, e.g. a `long long` for `Point<int>`.

The type holds $8C^2$, the most for a simple polygon in the box $[-C, C]^2$. Partial sums may exceed it, e.g. for a spiral, so integers are summed modulo $2^k$ in the unsigned type, and the result is correct whenever it fits.
:::

:::function[$O(n)$]{name="point_to_polygon"}

```cpp
template<GeoPoint P, typename T, Bound C>
int point_to_polygon(const P &p, const std::vector<Point<T, C>> &poly);
```

`-1` if `p` is strictly inside, `0` on the boundary, `1` outside, like `point_to_circle` of [Circle](Circle.hpp). The vertices may be in either order. For self-intersecting polygons, "inside" follows the even-odd rule. Exact for integer coordinates. `p` may be of another type than the vertices, e.g. a `Point<double>`.
:::

:::function[$O(1)$]{name="vertex_ray_inside"}

```cpp
template<typename T, Bound C, GeoPoint P>
bool vertex_ray_inside(const std::vector<Point<T, C>> &poly, int i, const P &p, bool strict);
```

Whether the ray from `poly[i]` towards `p` starts inside the polygon, i.e. lies in the interior angle at `poly[i]`, which may be reflex. It is [between_angle](Point.hpp)`(poly[i], poly[i + 1], poly[i - 1], p, strict)`, with indices taken cyclically. Useful for testing whether a segment from a vertex lies in a polygon.

- `poly`: counterclockwise, may be non-convex.
- `p`: must differ from `poly[i]`.
- `strict`: `true` excludes the rays along the two edges at `poly[i]`, `false` includes them.

:::

:::function[$O(N^2 \log N)$]{name="polygon_union_area"}

```cpp
template<typename F = void, typename T, Bound C>
auto polygon_union_area(const std::vector<std::vector<Point<T, C>>> &polys);   // FloatOr<F, T>
```

The area of the union of the polygons, where $N$ is the total number of vertices.

- `polys`: simple polygons, each counterclockwise; they may be non-convex, overlap, share edges or be identical.
:::

## Examples

### Example: area of a polygon from input

```cpp
std::istringstream in("4  0 0  4 0  4 3  0 3");
int n;
in >> n;
std::vector<Point<int>> poly(n);
for (auto &[x, y] : poly) in >> x >> y;
long long s = twice_area(poly);                 // 24
if (s < 0) std::ranges::reverse(poly), s = -s;  // make it counterclockwise
double area = s / 2.0;                          // 12
```

### Example: point containment

```cpp
using Pt = Point<int>;
std::vector<Pt> poly{ {0, 0}, {4, 0}, {4, 4}, {2, 1}, {0, 4} };   // non-convex
int a = point_to_polygon(Pt(1, 1), poly);   // -1: inside
int b = point_to_polygon(Pt(2, 3), poly);   // 1: in the notch, outside
int c = point_to_polygon(Pt(4, 2), poly);   // 0: on an edge
```

### Example: directions at a reflex vertex

```cpp
using Pt = Point<int>;
std::vector<Pt> poly{ {0, 0}, {4, 0}, {4, 4}, {2, 1}, {0, 4} };   // poly[3] is reflex
bool down = vertex_ray_inside(poly, 3, Pt(2, 0), true);    // true
bool up = vertex_ray_inside(poly, 3, Pt(2, 3), true);      // false: into the notch
bool edge = vertex_ray_inside(poly, 3, Pt(0, 4), false);   // true: along an edge
```

### Example: union of overlapping squares

```cpp
using Pt = Point<int>;
std::vector<std::vector<Pt>> polys{
    { {0, 0}, {2, 0}, {2, 2}, {0, 2} },
    { {1, 1}, {3, 1}, {3, 3}, {1, 3} },
    { {2, 0}, {4, 0}, {4, 1}, {2, 1} },   // shares an edge with the first
};
double s = polygon_union_area(polys);   // 4 + 4 - 1 + 2 = 9
```
