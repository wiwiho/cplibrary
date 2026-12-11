---
title: Convex Hull
documentation_of: ../../Geometry/ConvexHull.hpp
---

The convex hull of a set of [points](Point.hpp) by Andrew's monotone chain, returned as indices into the input.

:::function[$O(n \log n)$]{name="get_convex_hull, get_convex_hull_nonstrict" pattern="std::vector<int> get_convex_hull\("}

```cpp
template<typename T, Bound C>
std::vector<int> get_convex_hull(const std::vector<Point<T, C>> &pts, bool sort_and_unique = true);
template<typename T, Bound C>
std::vector<int> get_convex_hull_nonstrict(const std::vector<Point<T, C>> &pts, bool sort_and_unique = true);
```

The indices of the hull vertices in counterclockwise order, starting from the smallest point (smallest `x`, then smallest `y`). Of equal points, one index is kept.

- `get_convex_hull` keeps only the corners: points in the middle of a hull edge are dropped.
- `get_convex_hull_nonstrict` also keeps the points on the hull edges.
- `sort_and_unique`: `false` skips sorting, in $O(n)$; then `pts` must already be sorted by `<` and contain no equal points.

With fewer than two distinct points the result has at most one index. If all points are collinear, `get_convex_hull` returns the two extreme points.

> [!WARNING]
> If all points are collinear, `get_convex_hull_nonstrict` walks the line there and back, so every point except the two extremes appears twice, e.g. `0 1 2 3 2 1` for four points on a line.

:::

## Examples

### Example: hull points and area

```cpp
using Pt = Point<int>;
std::vector<Pt> pts{ {0, 0}, {2, 0}, {1, 1}, {2, 2}, {0, 2}, {1, 0} };
std::vector<int> hull = get_convex_hull(pts);   // {0, 1, 3, 4}
long long twice = 0;
for (int i = 0; i < std::ssize(hull); i++)
    twice += cross(pts[hull[i]], pts[hull[(i + 1) % std::ssize(hull)]]);   // 8
std::vector<int> all = get_convex_hull_nonstrict(pts);   // {0, 5, 1, 3, 4}
```

### Example: reuse sorted points

```cpp
using Pt = Point<int>;
std::vector<Pt> pts{ {3, 1}, {0, 0}, {1, 2}, {2, -1} };
std::ranges::sort(pts);
pts.erase(std::ranges::unique(pts).begin(), pts.end());
auto hull = get_convex_hull(pts, false);
```
