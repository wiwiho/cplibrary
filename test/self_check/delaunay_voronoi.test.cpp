#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/DelaunayTriangulation.hpp"
#include "Geometry/VoronoiDiagram.hpp"
#include "Geometry/ConvexHull.hpp"

// Checks delaunay_triangulation by brute force (a plane triangulation whose triangles have empty
// circumcircles) and voronoi_cells by nearest sites and areas, with small coordinates to get many
// equal, collinear and cocircular points.

std::mt19937 rng(1);
int rnd(int l, int r) { return std::uniform_int_distribution<int>(l, r)(rng); }

template<typename T, Bound C>
void check_delaunay(const std::vector<Point<T, C>> &pts) {
    int n = std::ssize(pts);
    auto es = delaunay_triangulation(pts);
    // distinct points, with the smallest index of equal ones
    std::vector<int> rep;
    for (int i = 0; i < n; i++)
        if (std::ranges::none_of(rep, [&](int j) { return pts[j] == pts[i]; })) rep.emplace_back(i);
    int m = std::ssize(rep);
    std::set<std::pair<int, int>> adj;
    for (auto [u, v] : es) {
        assert(std::ranges::count(rep, u) && std::ranges::count(rep, v) && u != v);
        assert(adj.emplace(u, v).second && adj.emplace(v, u).second);
    }
    for (auto [u, v] : es) {
        Line<T, C> s(pts[u], pts[v]);
        for (int w : rep) assert(!point_strictly_on_seg(pts[w], s));
        for (auto [x, y] : es) assert(!seg_strictly_intersect(s, Line<T, C>(pts[x], pts[y])));
    }
    // a maximal plane graph has 3m - 3 - h edges, h the points on the hull boundary
    int h = std::ssize(get_convex_hull(pts, false));
    bool line = m <= 2 || std::ranges::all_of(rep, [&](int j) { return collinear(pts[rep[0]], pts[rep[1]], pts[j]); });
    assert(std::ssize(es) == (line ? std::max(m - 1, 0) : 3 * m - 3 - h));
    for (int a : rep)
        for (int b : rep)
            for (int c : rep)
                if (adj.count({a, b}) && adj.count({b, c}) && adj.count({c, a}) && ori(pts[a], pts[b], pts[c]) > 0) {
                    // a face, unless it surrounds other points
                    auto in = [&](int q) { return ori(pts[a], pts[b], pts[q]) > 0 && ori(pts[b], pts[c], pts[q]) > 0 && ori(pts[c], pts[a], pts[q]) > 0; };
                    if (std::ranges::none_of(rep, in))
                        for (int q : rep) assert(point_in_circumcircle(pts[a], pts[b], pts[c], pts[q]) >= 0);
                }
    // a Voronoi cell is unbounded iff its point is on the hull boundary
    auto ls = voronoi_bisectors(pts);
    auto hull = get_convex_hull(pts, false);
    for (int i = 0; i < n; i++) {
        bool on_hull = std::ranges::any_of(hull, [&](int j) { return pts[j] == pts[i]; });
        if (std::ranges::count(rep, i)) assert(half_plane_unbounded(ls[i]) == on_hull);
        else assert(ls[i].empty());
    }
}

template<typename T, Bound C>
void check_voronoi(const std::vector<Point<T, C>> &pts, const Point<T, C> &lo, const Point<T, C> &hi) {
    using FP = Point<long double>;
    int n = std::ssize(pts);
    auto cells = voronoi_cells<long double>(pts, lo, hi);
    const long double eps = 1e-6;
    auto nearest = [&](const FP &p) {
        long double d = 1e100;
        for (auto &q : pts) d = std::min(d, dist2(p, FP(q)));
        return d;
    };
    long double total = 0;
    for (int i = 0; i < n; i++) {
        auto &c = cells[i];
        bool inside = lo.x <= pts[i].x && pts[i].x <= hi.x && lo.y <= pts[i].y && pts[i].y <= hi.y;
        if (inside) assert(std::ssize(c) >= 3);
        for (int j = 0; j < i; j++)
            if (pts[j] == pts[i]) assert(cells[j] == c);
        if (std::ranges::any_of(pts | std::views::take(i), [&](auto &q) { return q == pts[i]; })) continue;
        long double s = 0;
        for (int j = 0; j < std::ssize(c); j++) {
            FP v = c[j];
            s += cross(v, c[(j + 1) % std::ssize(c)]);
            assert(lo.x - eps <= v.x && v.x <= hi.x + eps && lo.y - eps <= v.y && v.y <= hi.y + eps);
            assert(dist2(v, FP(pts[i])) <= nearest(v) * (1 + 1e-9) + eps);
        }
        assert(s >= -eps);
        total += s / 2;
        // a point is in the cell of its nearest site
        for (int t = 0; t < 20 && std::ssize(c) >= 3; t++) {
            FP p(std::uniform_real_distribution<long double>(lo.x, hi.x)(rng),
                 std::uniform_real_distribution<long double>(lo.y, hi.y)(rng));
            bool in = true;
            for (int j = 0; j < std::ssize(c); j++) in &= cross(c[j], c[(j + 1) % std::ssize(c)], p) >= -eps;
            if (in) assert(dist2(p, FP(pts[i])) <= nearest(p) * (1 + 1e-9) + eps);
        }
    }
    long double box = (long double)(hi.x - lo.x) * (hi.y - lo.y);
    bool all_inside = std::ranges::all_of(pts, [&](auto &p) { return lo.x <= p.x && p.x <= hi.x && lo.y <= p.y && p.y <= hi.y; });
    if (all_inside) assert(std::abs(total - box) <= 1e-6 * box);
}

int main() {
    using Pt = Point<int, 100>;
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 30), b = rnd(1, 8), type = rnd(0, 3);
        std::vector<Pt> pts;
        for (int i = 0; i < n; i++) {
            if (type == 0) pts.emplace_back(rnd(-b, b), rnd(-b, b));
            else if (type == 1) {   // collinear
                int t = rnd(-b, b);
                pts.emplace_back(2 * t, 3 * t);
            } else if (type == 2) {   // cocircular: integer points on x^2 + y^2 = 25 or 65
                static const std::vector<Pt> c{{5, 0}, {4, 3}, {3, 4}, {0, 5}, {-3, 4}, {-4, 3}, {-5, 0}, {-4, -3},
                                               {-3, -4}, {0, -5}, {3, -4}, {4, -3}, {1, 8}, {8, 1}, {-7, 4}, {4, -7}};
                pts.emplace_back(c[rnd(0, std::ssize(c) - 1)]);
            } else pts.emplace_back(rnd(-50, 50), rnd(-50, 50));
        }
        check_delaunay(pts);
        int s = type == 3 ? 50 : 10;
        check_voronoi(pts, Pt(-s, -s), Pt(s, s));
        check_voronoi(pts, Pt(-rnd(1, s), -rnd(1, s)), Pt(rnd(1, s), rnd(1, s)));
    }
    // larger random inputs; voronoi in floating point for long long and double points
    for (int it = 0; it < 30; it++) {
        int n = rnd(50, 150);
        std::vector<Point<long long, 1e9>> a;
        std::vector<Point<double>> d;
        for (int i = 0; i < n; i++) {
            long long x = rnd(-1e9, 1e9), y = rnd(-1e9, 1e9);
            a.emplace_back(x, y), d.emplace_back(x * 1e-6, y * 1e-6);
        }
        check_delaunay(a);
        check_voronoi(a, Point<long long, 1e9>(-1e9, -1e9), Point<long long, 1e9>(1e9, 1e9));
        auto ca = voronoi_cells(a, Point<long long, 1e9>(-1e9, -1e9), Point<long long, 1e9>(1e9, 1e9));
        auto cd = voronoi_cells(d, Point<double>(-1e3, -1e3), Point<double>(1e3, 1e3));
        for (int i = 0; i < n; i++) assert(ca[i].size() == cd[i].size());
    }
    // a strictly convex input, the worst case of some simpler divide and conquer versions
    std::vector<Pt> par;
    for (int x = -10; x <= 10; x++) par.emplace_back(x, x * x - 50);
    std::ranges::shuffle(par, rng);
    check_delaunay(par);
    check_voronoi(par, Pt(-100, -100), Pt(100, 100));
}
