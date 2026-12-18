---
title: Closed Half-Plane Intersection
documentation_of: ../../Geometry/ClosedHalfPlaneIntersection.hpp
---

The intersection of closed half-planes, each given as the left side of a directed [line](Line.hpp), classified as empty, a point, a segment, a ray, a line, a bounded polygon or an unbounded region. Unlike [half_plane_intersection](HalfPlaneIntersection.hpp), it needs no bounding box, and it is exact with integer coordinates.

:::type{name="HalfPlaneShape"}

```cpp
enum class HalfPlaneShape { empty, point, segment, ray, line, polygon, unbounded };
```

The shape of the intersection. `polygon` and `unbounded` have positive area; the others do not.
:::

:::function[$O(n \log n)$]{name="closed_half_plane_intersection"}

```cpp
template<typename T, Bound C>
std::pair<HalfPlaneShape, std::vector<Line<T, C>>> closed_half_plane_intersection(std::vector<Line<T, C>> arr);
```

The shape of the intersection of the closed half-planes on the left of `arr`, and lines that describe it. Points are given as intersections of these lines, so they stay exact: use `line_intersection<F>` for coordinates.

| Kind | Lines | Meaning |
| --- | --- | --- |
| `empty` | none | |
| `point` | `{l0, l1}` | the point is `line_intersection(l0, l1)` |
| `segment` | `{l, e1, e2}` | on `l`, with ends `line_intersection(l, e1)` and `line_intersection(l, e2)` |
| `ray` | `{l, e}` | starts at `line_intersection(l, e)` and goes in the direction of `l.direction()` |
| `line` | `{l}` | |
| `polygon` | the edges | as [half_plane_intersection](HalfPlaneIntersection.hpp) returns them |
| `unbounded` | a chain | as [half_plane_intersection_unbounded](HalfPlaneIntersection.hpp) returns it: a strip is two opposite lines with no vertex, and an empty `arr` (the whole plane) gives no line |

- `arr`: the lines; the half-plane of each is on its left. Each line needs `a != b`. Duplicates are fine.
- `Bound C`: only needs to include the lines. For integer coordinates, $64C^4$ must fit in `__int128`, as in `half_plane_intersection`.

> [!NOTE]
> Without positive area, it runs `half_plane_intersection` a second time with every line moved outward by a symbolic $\varepsilon$ (`intersection_side_relaxed`). The closed intersection is nonempty exactly when the moved lines leave an interior, and the moved lines that remain all touch it.

:::

:::function[$O(1)$]{name="intersection_side_relaxed"}

```cpp
template<typename F = void, GeoLine L1, GeoLine L2, GeoLine L3>
int intersection_side_relaxed(const L1 &l1, const L2 &l2, const L3 &l);
```

`intersection_side(l1, l2, l)` from [Line](Line.hpp) after moving every line outward (to its right) by the same infinitesimal $\varepsilon$, i.e. replacing $\mathrm{cross}(u, p - a) \ge 0$ by $\ge -\varepsilon$. A tie of `intersection_side` is broken by the sign of the coefficient of $\varepsilon$, $\mathrm{cross}(u, u_1) + \mathrm{cross}(u_1, u_2) + \mathrm{cross}(u_2, u)$ times $\mathrm{sgn}(\mathrm{cross}(u_1, u_2))$, where the $u$ are the directions; it is still $0$ when the moved lines stay concurrent. `l1` and `l2` must not be parallel.

The extra coefficient is at most $24C^2$, which needs `__int128` for $C = 10^9$.
:::

## Examples

### Example: classify the intersection

```cpp
using Ln = Line<int>;
using Pt = Ln::Pt;
using enum HalfPlaneShape;
std::vector<Ln> ls{
    Ln(Pt(0, 0), Pt(1, 0)),     // y >= 0
    Ln(Pt(0, 0), Pt(-1, -1)),   // y <= x
    Ln(Pt(0, 0), Pt(-1, 1)),    // y <= -x
};
auto [kind, h] = closed_half_plane_intersection(ls);   // point
Point<double> p = line_intersection(h[0], h[1]);       // (0, 0)
ls[0] = Ln(Pt(0, -1), Pt(1, -1));                      // y >= -1
auto [kind2, h2] = closed_half_plane_intersection(ls); // polygon, a triangle
```

### Example: the ends of a segment or a ray

```cpp
using Ln = Line<int>;
using Pt = Ln::Pt;
using enum HalfPlaneShape;
std::vector<Ln> ls{
    Ln(Pt(0, 2), Pt(1, 2)), Ln(Pt(1, 2), Pt(0, 2)),   // y = 2
    Ln(Pt(-1, 1), Pt(-1, 0)),                         // x >= -1
};
auto [kind, h] = closed_half_plane_intersection(ls);
if (kind == ray) {
    Point<double> start = line_intersection(h[0], h[1]);   // (-1, 2)
    auto dir = h[0].direction();                           // (1, 0)
}
ls.emplace_back(Pt(3, 0), Pt(3, 1));   // x <= 3
std::tie(kind, h) = closed_half_plane_intersection(ls);
if (kind == segment) {
    Point<double> e1 = line_intersection(h[0], h[1]), e2 = line_intersection(h[0], h[2]);   // (-1, 2) and (3, 2), in some order
}
```
