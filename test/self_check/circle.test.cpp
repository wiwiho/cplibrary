#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/Circle.hpp"
#include "Geometry/Centers.hpp"

std::mt19937 rng(7122);
int rnd(int l, int r) { return std::uniform_int_distribution<int>(l, r)(rng); }

// whether |a + t(b - a) - o| = r for some t in [0, 1], by the quadratic in t
bool brute_seg_circle(long long ax, long long ay, long long bx, long long by, long long ox, long long oy, long long r) {
    long long dx = bx - ax, dy = by - ay, px = ax - ox, py = ay - oy;
    long long A = dx * dx + dy * dy, B = 2 * (px * dx + py * dy), C = px * px + py * py - r * r;
    long long f0 = C, f1 = A + B + C;
    if (std::max(f0, f1) < 0) return false;
    if (std::min(f0, f1) <= 0) return true;
    // both ends outside: the minimum is at t = -B / 2A
    if (A == 0 || B >= 0 || -B >= 2 * A) return false;
    return 4 * A * C - B * B <= 0;
}

// -1: in, 0: on, 1: out, by comparing distances to the circumcenter N / D
int brute_in_circumcircle(std::array<long long, 2> a, std::array<long long, 2> b, std::array<long long, 2> c,
                          std::array<long long, 2> q) {
    long long bx = b[0] - a[0], by = b[1] - a[1], cx = c[0] - a[0], cy = c[1] - a[1];
    long long db = bx * bx + by * by, dc = cx * cx + cy * cy, D = 2 * (bx * cy - by * cx);
    long long nx = cy * db - by * dc, ny = bx * dc - cx * db;
    long long qx = (q[0] - a[0]) * D - nx, qy = (q[1] - a[1]) * D - ny;
    long long d1 = qx * qx + qy * qy, d2 = nx * nx + ny * ny;
    return (d1 > d2) - (d1 < d2);
}

int main() {
    // seg_circle_intersect on small coordinates
    for (int it = 0; it < 200000; it++) {
        using C = Circle<int, 20>;
        C c(C::Pt(rnd(-6, 6), rnd(-6, 6)), rnd(0, 6));
        C::Ln l(C::Pt(rnd(-10, 10), rnd(-10, 10)), C::Pt(rnd(-10, 10), rnd(-10, 10)));
        assert(seg_circle_intersect(l, c) == brute_seg_circle(l.a.x, l.a.y, l.b.x, l.b.y, c.o.x, c.o.y, c.r));
    }
    // tangent to the line 3x + 4y = 5r at (3r/5, 4r/5), with exact comparisons near 1e9
    for (int k : {1, 100'000'000, 200'000'000}) {
        using C = Circle<int>;
        C::Ln l(C::Pt(0, 5 * k / 4), C::Pt(4 * k, -7 * k / 4));
        if (k == 1) l = C::Ln(C::Pt(-1, 2), C::Pt(3, -1));
        assert(seg_circle_intersect(l, C(C::Pt(), k)));
        assert(!seg_circle_intersect(l, C(C::Pt(), k - 1)));
        assert(seg_circle_intersect(l, C(C::Pt(), k + 1)));
    }

    // point_in_circumcircle on small coordinates
    for (int it = 0; it < 200000; it++) {
        using P = Point<int, 10>;
        P a(rnd(-10, 10), rnd(-10, 10)), b(rnd(-10, 10), rnd(-10, 10)), c(rnd(-10, 10), rnd(-10, 10));
        P q(rnd(-10, 10), rnd(-10, 10));
        int o = ori(a, b, c);
        if (o == 0) continue;
        if (o < 0) std::swap(b, c);
        assert(point_in_circumcircle(a, b, c, q) == brute_in_circumcircle({a.x, a.y}, {b.x, b.y}, {c.x, c.y}, {q.x, q.y}));
    }
    // near the bound of Point<int>
    {
        using P = Point<int>;
        static_assert(std::same_as<decltype(dist2(P() - P())), long long>);
        const int M = 1'000'000'000;
        P a(M, 0), b(0, M), c(-M, 0);
        assert(point_in_circumcircle(a, b, c, P(600'000'000, 800'000'000)) == 0);
        assert(point_in_circumcircle(a, b, c, P(600'000'000, 799'999'999)) == -1);
        assert(point_in_circumcircle(a, b, c, P(600'000'000, 800'000'001)) == 1);
        assert(point_in_circumcircle(a, b, c, P(0, -M)) == 0);
        assert(point_in_circumcircle(a, b, c, P(-M, -M)) == 1);
        P s(M, -M), t(M, M), u(-M, M);
        assert(point_in_circumcircle(s, t, u, P(-M, -M)) == 0);
        assert(point_in_circumcircle(s, t, u, P(-M + 1, -M)) == -1);
        assert(point_in_circumcircle(s, t, u, P(0, 0)) == -1);
    }

    // centers
    {
        using P = Point<int>;
        P a(0, 0), b(4, 0), c(0, 3);
        auto close = [](Point<double> p, double x, double y) { return std::abs(p.x - x) < 1e-9 && std::abs(p.y - y) < 1e-9; };
        assert(close(circumcenter(a, b, c), 2, 1.5));
        assert(close(orthocenter(a, b, c), 0, 0));
        assert(close(incenter(a, b, c), 1, 1));
        assert(close(centroid(a, b, c), 4.0 / 3, 1));
        static_assert(std::same_as<decltype(circumcenter<long double>(a, b, c)), Point<long double>>);
        const int M = 1'000'000'000;
        assert(close(circumcenter(P(M, 0), P(0, M), P(-M, 0)), 0, 0));
    }

    // external_tangent and internal_tangent: the number of lines, tangency, the sides of the centers,
    // and the tangent points; the tangent at a touching point is included
    for (int it = 0; it < 200000; it++) {
        using C = Circle<int, 20>;
        using P = Point<long double>;
        int m = rnd(1, 8);
        C c1(C::Pt(rnd(-m, m), rnd(-m, m)), rnd(1, m)), c2(C::Pt(rnd(-m, m), rnd(-m, m)), rnd(1, m));
        if (c1 == c2) continue;
        int type = count_common_tangents(c1, c2);
        auto ext = external_tangent<long double>(c1, c2), in = internal_tangent<long double>(c1, c2);
        assert(std::ssize(ext) == (type == 0 ? 0 : type == 1 ? 1 : 2));
        assert(std::ssize(in) == (type == 4 ? 2 : type == 3 ? 1 : 0));
        const long double eps = 1e-9;
        for (int k = 0; k < 2; k++)
            for (auto &l : k ? in : ext) {
                P o1(c1.o), o2(c2.o), d = l.direction();
                long double len = dist(d);
                assert(len > eps);
                long double s1 = cross(d, o1 - l.a) / len, s2 = cross(d, o2 - l.a) / len;
                assert(std::abs(std::abs(s1) - c1.r) < eps && std::abs(std::abs(s2) - c2.r) < eps);
                assert(k ? s1 * s2 < 0 : s1 * s2 > 0);
                assert(std::abs(dist(l.a, o1) - c1.r) < eps);
                if (type == (k ? 3 : 1)) assert(std::abs(dist(l.a, o2) - c2.r) < eps);
                else assert(std::abs(dist(l.b, o2) - c2.r) < eps);
            }
    }

    // count_common_tangents and point_to_circle near the bound
    {
        using C = Circle<int>;
        const int M = 1'000'000'000;
        assert(count_common_tangents(C(C::Pt(-M, 0), M), C(C::Pt(M, 0), M)) == 3);
        assert(count_common_tangents(C(C::Pt(-M, 0), M), C(C::Pt(M, 0), M - 1)) == 4);
        assert(count_common_tangents(C(C::Pt(-M, -M), M), C(C::Pt(M, M), M)) == 4);
        assert(count_common_tangents(C(C::Pt(0, 0), M), C(C::Pt(1, 0), M - 1)) == 1);
        assert(point_to_circle(C::Pt(M, M), C(C::Pt(-M, -M), M)) == 1);
        assert(point_to_circle(C::Pt(0, M), C(C::Pt(0, -M), M)) == 1);
        assert(point_to_circle(C::Pt(0, M), C(C::Pt(0, 0), M)) == 0);
    }

    // floating circles
    {
        using C = Circle<double>;
        C c(C::Pt(0, 0), 1);
        assert(point_to_circle(C::Pt(0.6, 0.8), c) == 0);
        assert(seg_circle_intersect(C::Ln(C::Pt(-2, 1), C::Pt(2, 1)), c));
        assert(!seg_circle_intersect(C::Ln(C::Pt(-0.5, 0), C::Pt(0.5, 0)), c));
    }
}
