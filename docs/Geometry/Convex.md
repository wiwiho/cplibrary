---
title: Convex Polygon
documentation_of: ../../Geometry/Convex.hpp
---

Queries on a convex polygon in $O(\log n)$: point containment, extreme vertices, tangents from a point and intersection with a line, and the Minkowski sum of two convex polygons. The queries use [cyclic_bitonic_search](Misc/CyclicBitonicSearch.hpp).

A convex polygon is a `std::vector<Point<T, C>>` in counterclockwise order without collinear vertices, as [get_convex_hull](ConvexHull.hpp) returns it: `get_convex_hull(pts) | vw::index_into(pts) | vw::to_vector` with [Views](Misc/Views.hpp). Query points, directions and lines may be of other types than the vertices.

:::function[$O(\log n)$]{name="point_to_convex"}

```cpp
template<GeoPoint P, typename T, Bound C>
int point_to_convex(const P &p, const std::vector<Point<T, C>> &poly);
```

`-1` if `p` is strictly inside, `0` on the boundary, `1` outside, like [point_to_polygon](Polygon.hpp). `poly` must not be empty; with one or two vertices it is a point or a segment.
:::

:::function[$O(\log n)$]{name="convex_extreme"}

```cpp
template<typename T, Bound C, GeoPoint P>
int convex_extreme(const std::vector<Point<T, C>> &poly, const P &dir);
```

The index of a vertex with the largest `dot(dir, poly[i])`, i.e. the farthest in direction `dir`. If an edge is perpendicular to `dir`, either of its ends.
:::

:::function[$O(\log n)$]{name="convex_tangents"}

```cpp
template<GeoPoint P, typename T, Bound C>
std::pair<int, int> convex_tangents(const P &p, const std::vector<Point<T, C>> &poly);
```

The vertices touched by the two tangent lines from `p`, as a pair `(i, j)`: `poly` is on the left of $p \to poly_i$ and on the right of $p \to poly_j$ (touching allowed). `p` must be strictly outside, and `poly` must have at least two vertices. If a tangent goes along an edge, either end of the edge.
:::

:::function[$O(\log n)$]{name="line_convex_intersection"}

```cpp
template<GeoLine L, typename T, Bound C>
std::pair<int, int> line_convex_intersection(const L &l, const std::vector<Point<T, C>> &poly);
```

How the line `l` meets `poly`, which must have at least three vertices:

- `(-1, -1)`: no common point;
- `(i, -1)`: they touch only at vertex `i`;
- `(i, i)`: `l` goes along edge $(i, i + 1)$;
- `(i, j)`: `l` crosses edges $(i, i + 1)$ and $(j, j + 1)$, in this order along $l.a \to l.b$. Crossing at vertex `i` counts as crossing edge $(i, i + 1)$.

In the last case, the vertices $j + 1, \dots, i$ (cyclically) are on the left of `l` or on it, and the others are on the right or on it, so the left part of the cut is `line_intersection` with edge `j`, these vertices, and `line_intersection` with edge `i`; see the example.
:::

:::function[$O(n + m)$]{name="minkowski_sum"}

```cpp
template<typename T1, Bound C1, typename T2, Bound C2>
auto minkowski_sum(const std::vector<Point<T1, C1>> &a, const std::vector<Point<T2, C2>> &b);
```

$\{p + q \mid p \in a, q \in b\}$ as a convex polygon, counterclockwise from its smallest point and without collinear vertices. The points are `decltype(a[0] + b[0])`, with bound $C_1 + C_2$.

- `a`, `b`: nonempty convex polygons that start from their smallest point (smallest `x`, then smallest `y`), as `get_convex_hull` returns them; one or two vertices are fine.
:::

## Examples

### Example: many point queries

```cpp
using Pt = Point<int>;
std::vector<Pt> pts{ {0, 0}, {4, 0}, {4, 4}, {0, 4}, {2, 2}, {2, 0} };
auto hull = get_convex_hull(pts) | vw::index_into(pts) | vw::to_vector;   // (0, 0), (4, 0), (4, 4), (0, 4)
int a = point_to_convex(Pt(1, 3), hull);   // -1
int b = point_to_convex(Pt(2, 0), hull);   // 0
int c = point_to_convex(Pt(5, 1), hull);   // 1
int top = convex_extreme(hull, Pt(1, 2));  // 2: (4, 4)
auto [i, j] = convex_tangents(Pt(6, 2), hull);   // 2 and 1: (4, 4) and (4, 0)
```

### Example: area of a convex polygon cut by a line

The part on the left of `l`.

```cpp
using Pt = Point<int>;
std::vector<Pt> poly{ {0, 0}, {4, 0}, {4, 4}, {0, 4} };
Line<int> l(Pt(1, -1), Pt(3, 5));
int n = std::ssize(poly);
auto [i, j] = line_convex_intersection(l, poly);
double area;
if (j == -1 || i == j) {
    bool left = std::ranges::any_of(poly, [&](const Pt &p) { return side(p, l) > 0; });
    area = left ? twice_area(poly) / 2.0 : 0;
} else {
    std::vector<Point<double>> cut{ line_intersection(l, Line<int>(poly[j], poly[(j + 1) % n])) };
    for (int k = (j + 1) % n; k != (i + 1) % n; k = (k + 1) % n) cut.emplace_back(poly[k]);
    cut.emplace_back(line_intersection(l, Line<int>(poly[i], poly[(i + 1) % n])));
    area = twice_area(cut) / 2;   // 8
}
```

### Example: Minkowski sum

```cpp
using Pt = Point<int>;
std::vector<Pt> sq{ {0, 0}, {1, 0}, {1, 1}, {0, 1} }, tri{ {0, 0}, {2, 0}, {0, 2} };
auto s = minkowski_sum(sq, tri);   // (0, 0), (3, 0), (3, 1), (1, 3), (0, 3)
// a - b: the sum with the reflection of b, which must start from its smallest point again
std::vector<Pt> neg;
for (auto p : tri) neg.emplace_back(-p);
neg = get_convex_hull(neg) | vw::index_into(neg) | vw::to_vector;
auto diff = minkowski_sum(sq, neg);   // the vectors p - q for p in sq, q in tri
```
