#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/HalfPlaneIntersection.hpp"

// Checks half_plane_intersection and half_plane_intersection_unbounded against clipping a polygon
// by every half-plane, with small coordinates and many parallel, duplicated and concurrent lines.

using Ln = Line<long long, 100>;
using Pt = Ln::Pt;
using FP = Point<long double>;

std::mt19937 rng(1);
int rnd(int l, int r) { return std::uniform_int_distribution<int>(l, r)(rng); }

long double poly_area(const std::vector<FP> &v) {
    long double s = 0;
    for (int i = 0; i < std::ssize(v); i++) s += cross(v[i], v[(i + 1) % std::ssize(v)]);
    return s / 2;
}

// keeps the part on the left of l (boundary included)
std::vector<FP> clip(const std::vector<FP> &poly, const Ln &l) {
    FP a(l.a), d(l.direction());
    auto val = [&](const FP &p) { return cross(d, p - a); };
    std::vector<FP> res;
    for (int i = 0; i < std::ssize(poly); i++) {
        const FP &p = poly[i], &q = poly[(i + 1) % std::ssize(poly)];
        long double vp = val(p), vq = val(q);
        if (vp >= 0) res.emplace_back(p);
        if ((vp > 0 && vq < 0) || (vp < 0 && vq > 0)) res.emplace_back(p + (q - p) * (vp / (vp - vq)));
    }
    return res;
}

int main() {
    const int B = 20;
    std::vector<Ln> box{Ln(Pt(-B, -B), Pt(B, -B)), Ln(Pt(B, -B), Pt(B, B)), Ln(Pt(B, B), Pt(-B, B)),
                        Ln(Pt(-B, B), Pt(-B, -B))};
    int nonempty = 0;
    for (int it = 0; it < 200000; it++) {
        int c = it % 3 == 0 ? 2 : 10;
        std::vector<Ln> ls = box;
        int n = rnd(1, 8);
        for (int i = 0; i < n; i++) {
            Pt a(rnd(-c, c), rnd(-c, c)), b = a;
            while (b == a) b = Pt(rnd(-c, c), rnd(-c, c));
            ls.emplace_back(a, b);
            if (rnd(0, 3) == 0) ls.emplace_back(b, a);                             // the opposite side
            if (rnd(0, 3) == 0) ls.emplace_back(Pt(a.x + 1, a.y), Pt(b.x + 1, b.y));   // parallel
            if (rnd(0, 5) == 0) ls.emplace_back(ls.back());                          // duplicate
        }
        std::ranges::shuffle(ls, rng);

        std::vector<FP> poly{FP(-2 * B, -2 * B), FP(2 * B, -2 * B), FP(2 * B, 2 * B), FP(-2 * B, 2 * B)};
        for (auto &l : ls) poly = clip(poly, l);
        long double expect = poly.size() >= 3 ? poly_area(poly) : 0;

        auto res = half_plane_intersection(ls);
        int k = std::ssize(res);
        if (k < 3) {
            assert(expect < 1e-9);
            continue;
        }
        nonempty++;
        assert(expect > 1e-9);
        std::vector<FP> v;
        for (int i = 0; i < k; i++) {
            assert(!parallel(res[i], res[(i + 1) % k]));
            v.emplace_back(line_intersection<long double>(res[i], res[(i + 1) % k]));
        }
        assert(std::abs(poly_area(v) - expect) < 1e-6);
        // no redundant lines: each one gives an edge of positive length
        for (int i = 0; i < k; i++) assert(dist(v[i], v[(i + 1) % k]) > 1e-9);
    }
    assert(nonempty > 10000);

    // half_plane_unbounded: the directions lie within a closed half-circle (some d among the +-u with
    // cross(u, d) >= 0 for the direction u of every line) and the intersection has an interior; then
    // its area grows with the box. half_plane_intersection_unbounded is checked against clipping.
    int unbounded = 0, bounded = 0, strips = 0, no_interior = 0;
    auto area = [&](const std::vector<Ln> &ls, long double s) {
        std::vector<FP> poly{FP(-s, -s), FP(s, -s), FP(s, s), FP(-s, s)};
        for (auto &l : ls) poly = clip(poly, l);
        return poly.size() >= 3 ? poly_area(poly) : 0;
    };
    for (int it = 0; it < 100000; it++) {
        int c = it % 3 == 0 ? 2 : 10;
        std::vector<Ln> ls;
        auto rnd_line = [&] {
            Pt a(rnd(-c, c), rnd(-c, c)), b = a;
            while (b == a) b = Pt(rnd(-c, c), rnd(-c, c));
            return Ln(a, b);
        };
        if (it % 2 == 0) {
            int n = rnd(0, 6);
            for (int i = 0; i < n; i++) {
                auto [a, b] = rnd_line();
                ls.emplace_back(a, b);
                Pt p(b.x, b.y + rnd(-1, 1)), q(a.x, a.y + rnd(-1, 1));
                if (rnd(0, 4) == 0 && p != q) ls.emplace_back(p, q);   // nearly opposite
            }
        } else {
            // a strip (possibly empty or without interior), and lines holding far along its direction
            auto [a, b] = rnd_line();
            auto d = b - a;
            Pt sh(rnd(-2, 2), rnd(-2, 2));
            ls.emplace_back(a, b);
            ls.emplace_back(Pt(b + sh), Pt(a + sh));
            int n = rnd(0, 4);
            while (n) {
                Ln l = rnd_line();
                if (cross(l.direction(), d) > 0 || (rnd(0, 3) == 0 && parallel(l.direction(), d))) ls.emplace_back(l), n--;
            }
            if (rnd(0, 3) == 0) ls.emplace_back(ls[rnd(0, std::ssize(ls) - 1)]);   // duplicate
        }
        std::ranges::shuffle(ls, rng);

        bool dir = ls.empty();
        for (auto &l : ls)
            for (auto d : {l.direction(), -l.direction()})
                dir |= std::ranges::all_of(ls, [&](const Ln &m) { return cross(m.direction(), d) >= 0; });
        long double a1 = area(ls, 1e4), a2 = area(ls, 2e4);
        bool got = half_plane_unbounded(ls);
        assert(got == (ls.empty() || (dir && a1 > 1)));
        if (a1 > 1e-6) assert(got == (a2 > a1 * (1 + 1e-9)));
        if (dir && a1 <= 1 && !ls.empty()) no_interior++;
        if (!got) {
            bounded++;
            continue;
        }
        unbounded++;

        auto h = half_plane_intersection_unbounded(ls);
        int k = std::ssize(h);
        assert(k >= 1 || ls.empty());
        if (k == 2 && parallel(h[0], h[1])) {
            assert(!same_direction(h[0], h[1]));
            strips++;
        } else {
            std::vector<FP> v;
            for (int i = 0; i + 1 < k; i++) {
                assert(!parallel(h[i], h[i + 1]));
                v.emplace_back(line_intersection<long double>(h[i], h[i + 1]));
            }
            // each middle line gives an edge of positive length, in its direction
            for (int i = 1; i + 1 < k; i++) assert(dot(v[i] - v[i - 1], FP(h[i].direction())) > 1e-9);
        }
        for (long double s : {1e4L, 2e4L}) assert(std::abs(area(h, s) - area(ls, s)) < 1e-6);
    }
    assert(unbounded > 10000 && bounded > 10000 && strips > 1000 && no_interior > 1000);

    // gaps of exactly pi
    auto hl = [](int y, int dir) { return dir > 0 ? Ln(Pt(0, y), Pt(1, y)) : Ln(Pt(1, y), Pt(0, y)); };
    assert(!half_plane_unbounded(std::vector{hl(1, 1), hl(0, -1)}));   // y >= 1, y <= 0
    assert(!half_plane_unbounded(std::vector{hl(0, 1), hl(0, -1)}));   // y = 0: no interior
    assert(half_plane_unbounded(std::vector{hl(0, 1), hl(1, -1)}));    // 0 <= y <= 1
    assert(std::ssize(half_plane_intersection_unbounded(std::vector{hl(0, 1), hl(1, -1), hl(-1, 1)})) == 2);
    assert(half_plane_unbounded(std::vector<Ln>{}) && half_plane_intersection_unbounded(std::vector<Ln>{}).empty());

    // large coordinates: 64C^4 fits in __int128 with C = 1e9, and the predicates are exact
    using BigLn = Line<long long, 1e9>;
    using BigPt = BigLn::Pt;
    const long long L = 1'000'000'000;
    // 0 <= y <= x / L, x <= L: a triangle of height 1
    std::vector<BigLn> big{BigLn(BigPt(0, 0), BigPt(1, 0)), BigLn(BigPt(L, 1), BigPt(0, 0)), BigLn(BigPt(L, 0), BigPt(L, 1)),
                           BigLn(BigPt(-L, -L), BigPt(L, -L)), BigLn(BigPt(L, -L), BigPt(L, L)),
                           BigLn(BigPt(L, L), BigPt(-L, L)), BigLn(BigPt(-L, L), BigPt(-L, -L))};
    assert(std::ssize(half_plane_intersection(big)) == 3);
    big.emplace_back(BigPt(-L, 1), BigPt(L, 2));   // y >= 1.5 + x / (2L) misses the triangle
    assert(std::ssize(half_plane_intersection(big)) < 3);
}
