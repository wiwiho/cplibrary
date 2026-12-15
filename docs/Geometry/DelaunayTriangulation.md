---
title: Delaunay Triangulation
documentation_of: ../../Geometry/DelaunayTriangulation.hpp
---

A Delaunay triangulation of a set of [points](Point.hpp): no point is strictly inside the circumcircle of any triangle. It is built by divide and conquer on a quad-edge structure, with exact predicates for integer coordinates.

:::function[$O(n \log n)$]{name="delaunay_triangulation"}

```cpp
template<typename T, Bound C>
std::vector<std::pair<int, int>> delaunay_triangulation(const std::vector<Point<T, C>> &pts);
```

The edges of the triangulation as pairs of indices into `pts`, each edge once, in no particular order. With $m$ distinct points, $h$ of them on the hull boundary, there are $3m - 3 - h$ edges, or $m - 1$ (a path) if all the points are collinear.

Of equal points only the smallest index appears; the others have no edges. When four or more points are cocircular, the result is one of the Delaunay triangulations.

- `Bound C`: the circumcircle test (`point_in_circumcircle` in [Centers](Centers.hpp)) needs $128C^4$ to fit in `__int128` for integer coordinates, i.e. $C \le 2^{30} \approx 1.07 \cdot 10^9$: `Point<int>` works, `Point<long long>` needs an explicit bound such as `Point<long long, 1e9>`.

It also works with floating-point coordinates, with the tolerance `geo_eps`.

> [!TIP]
> The Euclidean minimum spanning tree is a subgraph of the Delaunay triangulation, and the nearest neighbour of each point is one of its neighbours.

:::

## Examples

### Example: Euclidean minimum spanning tree

```cpp
std::vector<Point<int>> pts{ {0, 0}, {3, 0}, {0, 4}, {3, 4}, {1, 1}, {0, 0} };
int n = std::ssize(pts);
std::vector<std::tuple<long long, int, int>> es;
for (auto [u, v] : delaunay_triangulation(pts)) es.emplace_back(dist2(pts[u], pts[v]), u, v);
// equal points are left out, so join them with weight 0
std::vector<int> id(n);
std::ranges::iota(id, 0);
std::ranges::sort(id, [&](int x, int y) { return pts[x] < pts[y]; });
for (int i = 1; i < n; i++)
    if (pts[id[i - 1]] == pts[id[i]]) es.emplace_back(0, id[i - 1], id[i]);
std::ranges::sort(es);
DSU dsu(n);
double total = 0;
for (auto [w, u, v] : es)
    if (dsu.unionDSU(u, v)) total += std::sqrt(double(w));   // sqrt(2) + sqrt(5) + 3 + sqrt(10)
```

### Example: the triangles

```cpp
std::vector<Point<int>> pts{ {0, 0}, {4, 0}, {4, 4}, {0, 4}, {2, 1} };
int n = std::ssize(pts);
std::vector<std::vector<int>> adj(n);
for (auto [u, v] : delaunay_triangulation(pts)) adj[u].emplace_back(v), adj[v].emplace_back(u);
// sort the neighbours of each point counterclockwise; consecutive ones form a triangle with it
// unless the angle between them is a reflex angle (at a hull point)
std::vector<std::array<int, 3>> tri;
for (int u = 0; u < n; u++) {
    auto &a = adj[u];
    std::ranges::sort(a, [&](int x, int y) { return polar_compare(pts[x] - pts[u], pts[y] - pts[u]); });
    for (int i = 0; i < std::ssize(a); i++) {
        int v = a[i], w = a[(i + 1) % std::ssize(a)];
        if (u < v && u < w && ori(pts[u], pts[v], pts[w]) > 0) tri.push_back({u, v, w});   // each once
    }
}
// tri: 4 triangles
```
