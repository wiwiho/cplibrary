---
title: Voronoi Diagram
documentation_of: ../../Geometry/VoronoiDiagram.hpp
---

The Voronoi cells of a set of [points](Point.hpp), as the bisectors that cut them out or as polygons within a box: the cell of a point is the region closer to it than to any other point. Each cell is the [half-plane intersection](HalfPlaneIntersection.hpp) of the box and the bisectors with its neighbours in the [Delaunay triangulation](DelaunayTriangulation.hpp).

:::function[$O(n \log n)$]{name="voronoi_bisectors"}

```cpp
template<typename T, Bound C>
std::vector<std::vector<Line<Fit<T, 4 * C>, 4 * C>>> voronoi_bisectors(const std::vector<Point<T, C>> &pts);
```

For each point, the perpendicular bisectors with its Delaunay neighbours, each with the point on its left. The cell of the point is the intersection of these half-planes.

The lines are in doubled coordinates $(2x, 2y)$, so that the midpoints are integers; their points are within $4C$. Of equal points only the smallest index gets lines, as in [delaunay_triangulation](DelaunayTriangulation.hpp); the others get none.

> [!WARNING]
> Divide by 2 when converting back, e.g. `line_intersection<double>(l1, l2) / 2.0`. Predicates such as `side` work without converting, on the doubled point $(2x, 2y)$.

:::

:::function[$O(n \log n)$]{name="voronoi_cells"}

```cpp
template<typename F = void, typename T, Bound C>
std::vector<std::vector<Point<R>>> voronoi_cells(const std::vector<Point<T, C>> &pts, const Point<T, C> &lo, const Point<T, C> &hi);
```

For each point, the vertices of its cell clipped to the box $[lo.x, hi.x] \times [lo.y, hi.y]$, counterclockwise. The cells of the distinct points inside the box cover it without overlapping.

- `typename F`: the floating-point type `R` of the vertices; `double` by default for integer coordinates.
- `lo`, `hi`: the corners of the box, with `lo.x < hi.x` and `lo.y < hi.y`. Points outside the box are allowed.

Equal points get the same cell. A cell with zero area within the box, e.g. of a point outside it, is empty.

The bisectors are computed in doubled coordinates, so that the midpoints are integers, which take the bound to $4C$. If $64 (4C)^4$ fits in `__int128`, i.e. $C \le 3.18 \cdot 10^8$, the half-plane intersection is exact for integer coordinates; otherwise it is done in `R`. The vertices are then computed in `R`. See [delaunay_triangulation](DelaunayTriangulation.hpp) for its own bound.

> [!NOTE]
> A vertex shared by more than three cells (e.g. on a grid) appears once in each cell; no vertex is repeated within a cell.

:::

## Examples

### Example: unbounded cells

```cpp
using Pt = Point<int>;
std::vector<Pt> pts{ {0, 0}, {4, 0}, {2, 3}, {2, 1} };
auto ls = voronoi_bisectors(pts);
std::vector<bool> unbounded(pts.size());
for (int i = 0; i < std::ssize(pts); i++) unbounded[i] = half_plane_unbounded(ls[i]);   // {1, 1, 1, 0}
// the same as being on the hull boundary: get_convex_hull(pts, false)
```

### Example: area of each cell

```cpp
using Pt = Point<int>;
std::vector<Pt> pts{ {1, 1}, {3, 1}, {2, 3} };
auto cells = voronoi_cells(pts, Pt(0, 0), Pt(4, 4));
std::vector<double> area;
for (auto &c : cells) {
    double s = 0;
    for (int i = 0; i < std::ssize(c); i++) s += cross(c[i], c[(i + 1) % std::ssize(c)]);
    area.emplace_back(s / 2);   // the areas sum to 16
}
```

### Example: the point of the box farthest from every site

```cpp
using Pt = Point<int>;
std::vector<Pt> pts{ {1, 1}, {3, 1}, {2, 3} };
// the maximum of the distance to the nearest site is at a vertex of a cell
double best = 0;
auto cells = voronoi_cells(pts, Pt(0, 0), Pt(4, 4));
for (int i = 0; i < std::ssize(pts); i++)
    for (auto &v : cells[i]) best = std::max(best, dist(v, Point<double>(pts[i])));
```
