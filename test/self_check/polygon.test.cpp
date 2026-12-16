#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/Polygon.hpp"
#include "Geometry/PolarAngle.hpp"

std::mt19937 rng(7122);
int rnd(int l, int r) { return std::uniform_int_distribution<int>(l, r)(rng); }

// a counterclockwise star-shaped polygon around (cx, cy) with positive area, or empty
template<typename P>
std::vector<P> random_star(int n, int lo, int hi) {
    P o(rnd(lo + 1, hi - 1), rnd(lo + 1, hi - 1));
    std::vector<P> v;
    for (int i = 0; i < n; i++) {
        P p(rnd(lo, hi), rnd(lo, hi));
        if (p != o) v.emplace_back(p);
    }
    std::ranges::sort(v, [&](const P &a, const P &b) { return polar_compare(a - o, b - o); });
    // keep the farthest point of each direction
    std::vector<P> res;
    for (auto p : v) {
        if (!res.empty() && same_direction(res.back() - o, p - o)) res.back() = p;
        else res.emplace_back(p);
    }
    if (std::ssize(res) < 3) return {};
    // every angle between consecutive points must be less than pi
    for (int i = 0; i < std::ssize(res); i++)
        if (ori(o, res[i], res[(i + 1) % std::ssize(res)]) <= 0) return {};
    return res;
}

// even-odd rule, with a ray in direction (100, 1) that misses all lattice points within the box
int brute_point_to_polygon(Point<int, 20> p, const std::vector<Point<int, 20>> &poly) {
    using L = Line<int, 5000>;
    int n = std::ssize(poly), cnt = 0;
    for (int i = 0; i < n; i++) {
        if (point_on_seg(p, Line<int, 20>(poly[i], poly[(i + 1) % n]))) return 0;
        cnt += seg_strictly_intersect(L(poly[i], poly[(i + 1) % n]), L(p, Point<int, 5000>(p.x + 4000, p.y + 40)));
    }
    return cnt % 2 ? -1 : 1;
}

// union area by vertical slabs, in which the covered length is linear in x
double brute_union_area(const std::vector<std::vector<Point<int, 20>>> &polys) {
    using P = Point<double>;
    std::vector<std::pair<P, P>> edges;
    for (auto &p : polys)
        for (int i = 0; i < std::ssize(p); i++) edges.emplace_back(p[i], p[(i + 1) % std::ssize(p)]);
    std::vector<double> xs;
    for (auto [a, b] : edges) xs.emplace_back(a.x);
    for (auto [a, b] : edges)
        for (auto [c, d] : edges)
            if (std::abs(cross(b - a, d - c)) > 1e-12) {
                double t = cross(c - a, d - c) / cross(b - a, d - c), s = cross(c - a, b - a) / cross(b - a, d - c);
                if (t > 0 && t < 1 && s > 0 && s < 1) xs.emplace_back(a.x + (b.x - a.x) * t);
            }
    std::ranges::sort(xs);
    double res = 0;
    for (int k = 0; k + 1 < std::ssize(xs); k++) {
        double l = xs[k], r = xs[k + 1];
        if (r - l < 1e-12) continue;
        double m = (l + r) / 2;
        std::vector<std::pair<double, double>> iv;
        for (auto &p : polys) {
            std::vector<double> ys;
            for (int i = 0; i < std::ssize(p); i++) {
                P a(p[i]), b(p[(i + 1) % std::ssize(p)]);
                if ((a.x < m) != (b.x < m)) ys.emplace_back(a.y + (b.y - a.y) * (m - a.x) / (b.x - a.x));
            }
            std::ranges::sort(ys);
            for (int i = 0; i + 1 < std::ssize(ys); i += 2) iv.emplace_back(ys[i], ys[i + 1]);
        }
        std::ranges::sort(iv);
        double len = 0, cur = -1e18;
        for (auto [a, b] : iv) {
            if (b <= cur) continue;
            len += b - std::max(a, cur);
            cur = b;
        }
        res += len * (r - l);
    }
    return res;
}

int main() {
    // twice_area of star-shaped polygons near the bound, against __int128
    for (int it = 0; it < 2000; it++) {
        const int M = 1'000'000'000;
        auto poly = random_star<Point<int>>(rnd(3, 30), -M, M);
        if (poly.empty()) continue;
        __int128 s = 0;
        for (int i = 0; i < std::ssize(poly); i++) {
            auto a = poly[i], b = poly[(i + 1) % std::ssize(poly)];
            s += __int128(a.x) * b.y - __int128(a.y) * b.x;
        }
        static_assert(std::same_as<decltype(twice_area(poly)), long long>);
        assert(twice_area(poly) == s && s > 0);
    }
    // partial sums beyond long long, with a final sum that fits
    {
        const int M = 1'000'000'000;
        std::vector<Point<int>> sq{ {M, -M}, {M, M}, {-M, M}, {-M, -M} }, poly;
        for (int k = 0; k < 3; k++) poly.insert(poly.end(), sq.begin(), sq.end());
        for (int k = 0; k < 3; k++) poly.insert(poly.end(), sq.rbegin(), sq.rend());
        assert(twice_area(poly) == 0);
        assert(twice_area(sq) == 8LL * M * M);
    }
    // floating-point coordinates
    {
        std::vector<Point<double>> tri{ {0, 0}, {1, 0}, {0, 0.5} };
        assert(std::abs(twice_area(tri) - 0.5) < 1e-12);
    }

    // point_to_polygon on arbitrary (possibly self-intersecting) polygons
    for (int it = 0; it < 100000; it++) {
        using P = Point<int, 20>;
        int n = rnd(1, 8), m = rnd(1, 10);
        std::vector<P> poly(n);
        for (auto &p : poly) p = P(rnd(-m, m), rnd(-m, m));
        P p(rnd(-m, m), rnd(-m, m));
        assert(point_to_polygon(p, poly) == brute_point_to_polygon(p, poly));
    }

    // vertex_ray_inside: a point a small step from the vertex towards p, in coordinates scaled by K
    for (int it = 0; it < 100000; it++) {
        using P = Point<int, 20>;
        using Q = Point<long long, 1e6>;
        const int K = 10000;
        int m = rnd(1, 8);
        auto poly = random_star<P>(rnd(3, 8), -m, m);
        if (poly.empty()) continue;
        int i = rnd(0, std::ssize(poly) - 1);
        P p(rnd(-m, m), rnd(-m, m));
        if (p == poly[i]) continue;
        std::vector<Q> big;
        for (auto &v : poly) big.emplace_back(Q(v) * K);
        Q q(Q(poly[i]) * K + (p - poly[i]));
        int pos = point_to_polygon(q, big);
        assert(vertex_ray_inside(poly, i, p, true) == (pos < 0));
        assert(vertex_ray_inside(poly, i, p, false) == (pos <= 0));
    }

    // polygon_union_area against the slab method
    for (int it = 0; it < 3000; it++) {
        int k = rnd(1, 4), m = rnd(2, 8);
        std::vector<std::vector<Point<int, 20>>> polys;
        while (std::ssize(polys) < k) {
            auto p = random_star<Point<int, 20>>(rnd(3, 8), 0, m);
            if (p.empty()) continue;
            polys.emplace_back(p);
            if (rnd(0, 3) == 0) polys.emplace_back(p);   // identical polygons share all edges
        }
        double a = polygon_union_area(polys), b = brute_union_area(polys);
        assert(std::abs(a - b) < 1e-6);
    }
}
