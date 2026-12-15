#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/Line.hpp"

// Checks the exact predicates of Line against parametric brute force with small coordinates,
// and the chosen product types and exactness with large coordinates.

using Pt = Point<long long, 1e5>;
using Ln = Line<long long, 1e5>;

std::mt19937_64 rng(1);
long long rnd(long long l, long long r) { return std::uniform_int_distribution<long long>(l, r)(rng); }
Pt rnd_pt(long long c) { return Pt(rnd(-c, c), rnd(-c, c)); }

using i128 = __int128;
i128 cr(i128 ax, i128 ay, i128 bx, i128 by) { return ax * by - ay * bx; }

// whether t / d is in [0, 1] (d != 0)
bool unit(i128 t, i128 d) {
    if (d < 0) t = -t, d = -d;
    return 0 <= t && t <= d;
}

// segments a + s(b - a) and c + t(d - c), solved by Cramer's rule, or projected if parallel
bool brute_seg_intersect(const Ln &l1, const Ln &l2) {
    i128 dx = l1.b.x - l1.a.x, dy = l1.b.y - l1.a.y, ex = l2.b.x - l2.a.x, ey = l2.b.y - l2.a.y;
    i128 fx = l2.a.x - l1.a.x, fy = l2.a.y - l1.a.y;
    i128 den = cr(dx, dy, ex, ey);
    if (den != 0) return unit(cr(fx, fy, ex, ey), den) && unit(cr(fx, fy, dx, dy), den);
    if (cr(dx, dy, fx, fy) != 0 || cr(ex, ey, fx, fy) != 0) return false;
    // collinear (or degenerate): project onto a nonzero direction
    i128 ux = dx, uy = dy;
    if (ux == 0 && uy == 0) ux = ex, uy = ey;
    if (ux == 0 && uy == 0) return fx == 0 && fy == 0;
    auto proj = [&](const Pt &p) { return i128(p.x) * ux + i128(p.y) * uy; };
    i128 a1 = proj(l1.a), b1 = proj(l1.b), a2 = proj(l2.a), b2 = proj(l2.b);
    return std::max(std::min(a1, b1), std::min(a2, b2)) <= std::min(std::max(a1, b1), std::max(a2, b2));
}

// line a + s(b - a) (a != b) and segment c + t(d - c), t in [0, 1], or (0, 1) if strict
bool brute_line_seg_intersect(const Ln &l1, const Ln &l2, bool strict) {
    i128 dx = l1.b.x - l1.a.x, dy = l1.b.y - l1.a.y, ex = l2.b.x - l2.a.x, ey = l2.b.y - l2.a.y;
    i128 fx = l2.a.x - l1.a.x, fy = l2.a.y - l1.a.y;
    i128 den = cr(dx, dy, ex, ey);
    if (den == 0) return !strict && cr(dx, dy, fx, fy) == 0;
    i128 t = cr(fx, fy, dx, dy);
    if (den < 0) t = -t, den = -den;
    return strict ? 0 < t && t < den : 0 <= t && t <= den;
}

// min over s in [0, 1] of |a + s(b - a) - p|^2, as num / den
std::pair<i128, i128> brute_point_seg_dist2(const Pt &p, const Ln &l) {
    i128 dx = l.b.x - l.a.x, dy = l.b.y - l.a.y, wx = p.x - l.a.x, wy = p.y - l.a.y;
    i128 dd = dx * dx + dy * dy, t = dx * wx + dy * wy;
    if (dd == 0 || t <= 0) return {wx * wx + wy * wy, 1};
    if (t >= dd) {
        i128 vx = p.x - l.b.x, vy = p.y - l.b.y;
        return {vx * vx + vy * vy, 1};
    }
    // |w|^2 - t^2 / dd
    return {(wx * wx + wy * wy) * dd - t * t, dd};
}

template<typename R>
bool equal(const R &r, std::pair<i128, i128> b) { return i128(r.num) * b.second == b.first * i128(r.den); }

int main() {
    // product types follow the bounds
    static_assert(std::same_as<decltype(Point<int>() - Point<int>()), Point<int, 2e9>>);
    static_assert(std::same_as<decltype(Point<int>() - Point<int>() - Point<int>()), Point<long long, 3e9>>);
    static_assert(std::same_as<Point<long long, 1'000'000'000>, Point<long long, 1e9>>);
    static_assert(std::same_as<decltype(cross(Point<int>(), Point<int>(), Point<int>())), long long>);
    static_assert(std::same_as<decltype(cross(Point<int, 1000>(), Point<int, 1000>())), int>);
    static_assert(std::same_as<decltype(cross(Point<long long>(), Point<long long>())), __int128>);
    static_assert(std::same_as<decltype(dot(Point<double>(), Point<double>())), double>);
    static_assert(std::is_convertible_v<Point<int>, Point<long long>>);
    static_assert(!std::is_convertible_v<Point<long long>, Point<int>>);
    static_assert(std::is_convertible_v<Point<int>, Point<double>>);
    static_assert(!std::is_convertible_v<Point<double>, Point<int>>);

    for (int it = 0; it < 200000; it++) {
        long long c = it % 2 ? 3 : 20;
        Ln l1(rnd_pt(c), rnd_pt(c)), l2(rnd_pt(c), rnd_pt(c));
        Pt p = rnd_pt(c);
        if (it % 5 == 0) l2.a = l1.a;// share an endpoint
        if (it % 7 == 0) l2.b = l2.a;                       // degenerate
        assert(seg_intersect(l1, l2) == brute_seg_intersect(l1, l2));
        assert(seg_intersect(l1, l2) == seg_intersect(l2, l1));
        if (seg_strictly_intersect(l1, l2)) assert(seg_intersect(l1, l2));
        if (l1.a != l1.b) {
            assert(line_seg_intersect(l1, l2) == brute_line_seg_intersect(l1, l2, false));
            assert(line_seg_strictly_intersect(l1, l2) == brute_line_seg_intersect(l1, l2, true));
            if (seg_intersect(l1, l2)) assert(line_seg_intersect(l1, l2));
        }

        bool on = brute_seg_intersect(l1, Ln(p, p));
        assert(point_on_seg(p, l1) == on);
        if (l1.a != l1.b)
            assert(point_on_line(p, l1) == (cr(l1.b.x - l1.a.x, l1.b.y - l1.a.y, p.x - l1.a.x, p.y - l1.a.y) == 0));
        assert(point_strictly_on_seg(p, l1) == (on && p != l1.a && p != l1.b));

        auto d = point_to_seg_dist2(p, l1);
        assert(equal(d, brute_point_seg_dist2(p, l1)));
        assert(std::abs(double(d) - std::pow(point_to_seg_dist(p, l1), 2)) < 1e-6);
        auto sd = seg_dist2(l1, l2);
        if (seg_intersect(l1, l2)) assert(sd.num == 0);
        else {
            auto best = std::min({point_to_seg_dist2(l1.a, l2), point_to_seg_dist2(l1.b, l2),
                                  point_to_seg_dist2(l2.a, l1), point_to_seg_dist2(l2.b, l1)});
            assert(sd == best && sd.num > 0);
        }

        if (l1.a != l1.b && l2.a != l2.b && !parallel(l1, l2)) {
            auto q = line_intersection<long double>(l1, l2);
            Ln l(rnd_pt(c), rnd_pt(c));
            if (l.a != l.b) {
                long double s = cross(Point<long double>(l.direction()), q - Point<long double>(l.a));
                if (std::abs(s) > 1e-6) assert(intersection_side(l1, l2, l) == (s > 0 ? 1 : -1));
            }
            assert(point_to_line_dist(q, Line<long double>(l1)) < 1e-9);
        }
    }

    // large coordinates: intersection_side needs 64C^4 < 2^127
    using BigLn = Line<long long, 1e9>;
    using BigPt = BigLn::Pt;
    const long long B = 1'000'000'000;
    BigLn l1(BigPt(-B, -B), BigPt(B, B - 1)), l2(BigPt(-B, B), BigPt(B, -B)), l(BigPt(-B, 0), BigPt(B, 0));
    // l1 and l2 meet slightly below y = 0
    assert(intersection_side(l1, l2, l) == -1);
    assert(seg_intersect(l1, l2));
    assert(ray_intersect(BigLn(BigPt(0, 0), BigPt(1, 0)), BigLn(BigPt(B, B), BigPt(B, B - 1))));
}
