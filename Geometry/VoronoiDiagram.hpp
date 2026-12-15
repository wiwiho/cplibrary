#pragma once

#include "Point.hpp"
#include "Line.hpp"
#include "HalfPlaneIntersection.hpp"
#include "DelaunayTriangulation.hpp"

// for each point, the bisectors with its Delaunay neighbours, with the point on the left, in doubled
// coordinates (2x, 2y) to keep midpoints exact; their half-planes cut out the Voronoi cell
// of equal points only the smallest index gets lines, as in delaunay_triangulation
template<typename T, Bound C>
auto voronoi_bisectors(const std::vector<Point<T, C>> &pts) {
    // the points of the lines are within 4C
    constexpr double B = 4 * C.v;
    std::vector<std::vector<Line<Fit<T, B>, B>>> ls(std::ssize(pts));
    for (auto [u, v] : delaunay_triangulation(pts)) {
        auto m = pts[u] + pts[v], d = rotate90(pts[v] - pts[u]);
        ls[u].emplace_back(m, m + d);
        ls[v].emplace_back(m, m - d);
    }
    return ls;
}

// the Voronoi cell of each point clipped to the box [lo.x, hi.x] x [lo.y, hi.y], as counterclockwise
// vertices; equal points get the same cell, and a cell with zero area (e.g. of a point outside the
// box) is empty
template<typename F = void, typename T, Bound C>
auto voronoi_cells(const std::vector<Point<T, C>> &pts, const Point<T, C> &lo, const Point<T, C> &hi) {
    using R = FloatOr<F, T>;
    auto ls = voronoi_bisectors(pts);
    using L2 = typename decltype(ls)::value_type::value_type;
    using W = typename L2::value_type;
    using Pt = typename L2::Pt;
    // exact if half_plane_intersection can be, otherwise in R
    constexpr double B = L2::bound;
    using Ln = std::conditional_t<ExactInt<T> && 64 * B * B * B * B < 0x1p127, L2, Line<R>>;
    W x0 = W(lo.x) * 2, y0 = W(lo.y) * 2, x1 = W(hi.x) * 2, y1 = W(hi.y) * 2;
    std::array<Pt, 4> box{Pt(x0, y0), Pt(x1, y0), Pt(x1, y1), Pt(x0, y1)};
    int n = std::ssize(pts);
    std::vector<int> id(n);
    std::ranges::iota(id, 0);
    std::ranges::stable_sort(id, [&](int x, int y) { return pts[x] < pts[y]; });
    std::vector<std::vector<Point<R>>> res(n);
    for (int i = 0; i < n; i++) {
        int u = id[i];
        if (i > 0 && pts[id[i - 1]] == pts[u]) {
            res[u] = res[id[i - 1]];
            continue;
        }
        std::vector<Ln> cur(ls[u].begin(), ls[u].end());
        for (int j = 0; j < 4; j++) cur.emplace_back(L2(box[j], box[(j + 1) % 4]));
        auto h = half_plane_intersection(cur);
        int k = std::ssize(h);
        if (k >= 3)
            for (int j = 0; j < k; j++) res[u].emplace_back(line_intersection<R>(h[j], h[(j + 1) % k]) / R(2));
    }
    return res;
}
