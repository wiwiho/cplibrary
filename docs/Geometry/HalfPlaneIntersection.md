---
title: Half-Plane Intersection
documentation_of: ../../Geometry/HalfPlaneIntersection.hpp
---

The intersection of half-planes, each given as the left side of a directed [line](Line.hpp). It is computed exactly with integer coordinates: only the sides of intersections are tested, never the intersections themselves.

:::function[$O(n \log n)$]{name="half_plane_intersection"}

```cpp
template<typename T, Bound C>
std::vector<Line<T, C>> half_plane_intersection(std::vector<Line<T, C>> arr, bool need_sort = true);
```

The lines on the boundary of the intersection, in counterclockwise order. The vertices are the intersections of consecutive lines, cyclically: `line_intersection(res[i], res[(i + 1) % k])`. Fewer than three lines in the result mean that the intersection is empty or has zero area.

- `arr`: the lines; the half-plane of each is on its left. Must not be empty, and each line needs `a != b`. Duplicates are fine.
- `need_sort`: `false` skips sorting, in $O(n)$; then `arr` must already be sorted as by `half_plane_sort`.
- `Bound C`: must include the bounding box. For integer coordinates, $64C^4$ must fit in `__int128`, i.e. $C \le 1.27 \cdot 10^9$: `Line<int>` works with a box at $\pm 10^9$, while `Line<long long>` needs an explicit bound such as `Line<long long, 1e9>`.

It also works with floating-point coordinates, with the tolerance `geo_eps`.

> [!WARNING]
> The intersection must be bounded, or the result may be wrong. Add the four sides of a bounding box that is large enough.

> [!TIP]
> To tell an empty intersection from a point or a segment, or to avoid the box, use [closed_half_plane_intersection](ClosedHalfPlaneIntersection.hpp).

:::

:::function[$O(n \log n)$]{name="half_plane_unbounded"}

```cpp
template<typename T, Bound C>
bool half_plane_unbounded(std::vector<Line<T, C>> arr);
```

Whether the intersection of the half-planes on the left of `arr` has an interior and is unbounded. An intersection without interior (empty, a point, a segment, a ray or a line) counts as bounded, so this matches `half_plane_intersection`, which works with open half-planes. An empty `arr` is the whole plane, so the result is `true`.

It is unbounded exactly when the directions of the lines lie within a closed half-circle and the intersection has an interior. When they lie within an open half-circle the interior is never empty; when two of them are opposite and the others lie on one side, it is checked whether the strip between the two opposite sides has an interior.

Exact for integer coordinates, and it needs no bounding box.
:::

:::function[$O(n \log n)$]{name="half_plane_intersection_unbounded"}

```cpp
template<typename T, Bound C>
std::vector<Line<T, C>> half_plane_intersection_unbounded(std::vector<Line<T, C>> arr);
```

The boundary of an unbounded intersection, as a chain of lines `h[0..k-1]` in counterclockwise order: the vertices are `line_intersection(h[i], h[i + 1])` for `i < k - 1`, the edge on `h[0]` comes from infinity, and the edge on `h[k - 1]` goes to infinity, in the direction of each line. One line is a half-plane, and an empty `arr` gives an empty chain (the whole plane).

- `arr`: the lines, as in `half_plane_intersection`. `half_plane_unbounded(arr)` must be `true`.

Needs no bounding box, and the bound `C` only needs to include the lines.

> [!WARNING]
> A strip is returned as its two opposite lines, `k == 2` and `parallel(h[0], h[1])`, with no vertex. Check it before calling `line_intersection`.

:::

:::function[$O(n \log n)$]{name="half_plane_sort, half_plane_sort_from_gap"}

```cpp
template<typename T, Bound C>
void half_plane_sort(std::vector<Line<T, C>> &arr);
template<typename T, Bound C>
bool half_plane_sort_from_gap(std::vector<Line<T, C>> &arr);
```

`half_plane_sort` sorts the lines by [polar_compare](PolarAngle.hpp) of the direction, and lines with the same direction from the innermost one. This is the order `half_plane_intersection` with `need_sort = false` expects.

`half_plane_sort_from_gap` sorts the same way, then rotates `arr` to start right after a gap of at least $\pi$ between consecutive directions, as `half_plane_intersection_unbounded` uses it. It returns whether there is such a gap (always for an empty `arr` or a single direction); without one, `arr` is only sorted.
:::

:::function[$O(1)$]{name="line_contain"}

```cpp
template<typename F = void, GeoLine L0, GeoLine L1, GeoLine L2>
bool line_contain(const L0 &l0, const L1 &l1, const L2 &l2, bool strict = true);
```

Whether the intersection of `l1` and `l2` is on the left of `l0`, strictly if `strict`. `l1` and `l2` must not be parallel. See `intersection_side` in [Line](Line.hpp), including `F` and the conversion of the lines.
:::

## Examples

### Example: area of the intersection, with a bounding box

```cpp
using Ln = Line<int>;
using Pt = Ln::Pt;
const int B = 1'000'000'000;   // within the bound of Line<int>
std::vector<Ln> ls{
    Ln(Pt(0, 0), Pt(4, 0)), Ln(Pt(4, 0), Pt(0, 4)), Ln(Pt(1, 5), Pt(1, -5)) // x >= 1 is on the left
};
for (Pt p : {Pt(-B, -B), Pt(B, -B), Pt(B, B), Pt(-B, B)}) ls.emplace_back(p, rotate90(p));
auto res = half_plane_intersection(ls);
double s = 0;
int k = std::ssize(res);
if (k >= 3) {
    std::vector<Point<double>> v;
    for (int i = 0; i < k; i++) v.emplace_back(line_intersection(res[i], res[(i + 1) % k]));
    for (int i = 0; i < k; i++) s += cross(v[i], v[(i + 1) % k]);
    s /= 2;   // 4.5
}
```

### Example: bounded or not

```cpp
using Ln = Line<int>;
using Pt = Ln::Pt;
std::vector<Ln> ls{ Ln(Pt(0, 0), Pt(1, 0)), Ln(Pt(1, 0), Pt(1, 1)) };   // y >= 0, x <= 1
bool a = half_plane_unbounded(ls);                                      // true
ls.emplace_back(Pt(1, 1), Pt(0, 0));                                    // y <= x: a triangle
bool b = half_plane_unbounded(ls);                                      // false
```

### Example: the boundary of an unbounded intersection

```cpp
using Ln = Line<int>;
using Pt = Ln::Pt;
std::vector<Ln> ls{
    Ln(Pt(0, 0), Pt(1, 0)),   // y >= 0
    Ln(Pt(1, 0), Pt(1, 1)),   // x <= 1
    Ln(Pt(0, 2), Pt(1, 3)),   // y >= x + 2
};
if (half_plane_unbounded(ls)) {
    auto h = half_plane_intersection_unbounded(ls);   // y >= 0, y >= x + 2, x <= 1
    // from infinity along y = 0, then (-2, 0), (1, 3), and up along x = 1 to infinity
    std::vector<Point<double>> v;
    for (int i = 0; i + 1 < std::ssize(h); i++) v.emplace_back(line_intersection(h[i], h[i + 1]));   // {(-2, 0), (1, 3)}
}
```

### Example: whether the intersection is nonempty

```cpp
using Ln = Line<int>;
using Pt = Ln::Pt;
std::vector<Ln> ls{
    Ln(Pt(0, 0), Pt(1, 0)), Ln(Pt(1, 0), Pt(1, 1)), Ln(Pt(1, 1), Pt(0, 1)), Ln(Pt(0, 1), Pt(0, 0)),
    Ln(Pt(2, 0), Pt(2, 1)),   // x <= 2: does not cut the square
    Ln(Pt(0, 2), Pt(1, 2)),   // y >= 2: empties it
};
bool empty = std::ssize(half_plane_intersection(ls)) < 3;   // true
```
