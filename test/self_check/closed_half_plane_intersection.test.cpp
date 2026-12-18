#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/ClosedHalfPlaneIntersection.hpp"

// Checks closed_half_plane_intersection against a brute force with exact rational points: the
// vertices of the intersection with a large box are the pairwise intersections that satisfy every
// closed half-plane. The lines pass through a few common points to make many degenerate cases.

using Ln = Line<long long, 100>;
using Pt = Ln::Pt;
using i128 = __int128;
using enum HalfPlaneShape;

std::mt19937 rng(1);
int rnd(int l, int r) { return std::uniform_int_distribution<int>(l, r)(rng); }

struct Q {   // (x / d, y / d), d > 0
    i128 x, y, d;
};
bool operator==(const Q &p, const Q &q) { return p.x * q.d == q.x * p.d && p.y * q.d == q.y * p.d; }

struct RawLine {
    i128 ax, ay, bx, by;
    i128 ux() const { return bx - ax; }
    i128 uy() const { return by - ay; }
};
RawLine raw(const Ln &l) { return {l.a.x, l.a.y, l.b.x, l.b.y}; }
i128 cr(i128 ax, i128 ay, i128 bx, i128 by) { return ax * by - ay * bx; }

bool par(const RawLine &l, const RawLine &m) { return cr(l.ux(), l.uy(), m.ux(), m.uy()) == 0; }
Q meet(const RawLine &l, const RawLine &m) {
    i128 num = cr(m.ux(), m.uy(), l.ax - m.ax, l.ay - m.ay), den = cr(l.ux(), l.uy(), m.ux(), m.uy());
    // l.a + u * t with cross(m.u, l.a + u t - m.a) = 0: t = -cross(m.u, l.a - m.a) / cross(m.u, l.u)
    Q p{l.ax * den + l.ux() * num, l.ay * den + l.uy() * num, den};
    if (p.d < 0) p.x = -p.x, p.y = -p.y, p.d = -p.d;
    return p;
}
int side_q(const Q &p, const RawLine &l) {
    i128 v = cr(l.ux(), l.uy(), p.x - l.ax * p.d, p.y - l.ay * p.d);
    return (v > 0) - (v < 0);
}

// the distinct vertices of the intersection of ls
std::vector<Q> vertices(const std::vector<RawLine> &ls) {
    std::vector<Q> v;
    for (int i = 0; i < std::ssize(ls); i++)
        for (int j = i + 1; j < std::ssize(ls); j++) {
            if (par(ls[i], ls[j])) continue;
            Q p = meet(ls[i], ls[j]);
            if (std::ranges::all_of(ls, [&](const RawLine &l) { return side_q(p, l) >= 0; }) &&
                std::ranges::find(v, p) == v.end())
                v.emplace_back(p);
        }
    return v;
}
bool same_set(const std::vector<Q> &a, const std::vector<Q> &b) {
    return a.size() == b.size() && std::ranges::all_of(a, [&](const Q &p) { return std::ranges::find(b, p) != b.end(); });
}

const i128 M = 1'000'000;
std::vector<RawLine> with_box(const std::vector<Ln> &ls) {
    std::vector<RawLine> r{{-M, -M, M, -M}, {M, -M, M, M}, {M, M, -M, M}, {-M, M, -M, -M}};
    for (auto &l : ls) r.emplace_back(raw(l));
    return r;
}
// whether d is in the recession cone of the intersection
bool recedes(const std::vector<Ln> &ls, i128 dx, i128 dy) {
    return std::ranges::all_of(ls, [&](const Ln &l) { return cr(l.direction().x, l.direction().y, dx, dy) >= 0; });
}

HalfPlaneShape brute(const std::vector<Ln> &ls, std::vector<Q> &v) {
    v = vertices(with_box(ls));
    if (v.empty()) return empty;
    bool cone = ls.empty();
    for (auto &l : ls) cone |= recedes(ls, l.direction().x, l.direction().y) || recedes(ls, -l.direction().x, -l.direction().y);
    if (v.size() == 1) {
        assert(!cone);
        return point;
    }
    i128 ex = v[1].x * v[0].d - v[0].x * v[1].d, ey = v[1].y * v[0].d - v[0].y * v[1].d;
    bool flat = std::ranges::all_of(v, [&](const Q &p) {
        return cr(ex, ey, p.x * v[0].d - v[0].x * p.d, p.y * v[0].d - v[0].y * p.d) == 0;
    });
    if (!flat) return cone ? unbounded : polygon;
    if (!cone) return segment;
    return recedes(ls, ex, ey) && recedes(ls, -ex, -ey) ? line : ray;
}

std::vector<Ln> gen() {
    int c = rnd(0, 2) == 0 ? 2 : 5;
    auto rp = [&] { return Pt(rnd(-c, c), rnd(-c, c)); };
    std::vector<Pt> anchors(rnd(1, 3));
    for (auto &p : anchors) p = rp();
    std::vector<Ln> ls;
    int n = rnd(0, 7);
    for (int i = 0; i < n; i++) {
        Pt a = rnd(0, 4) ? anchors[rnd(0, std::ssize(anchors) - 1)] : rp(), b = a;
        Pt to = anchors[rnd(0, std::ssize(anchors) - 1)];
        if (rnd(0, 1) && to != a) b = to;   // through two anchors
        while (b == a) b = Pt(a.x + rnd(-3, 3), a.y + rnd(-3, 3));
        if (rnd(0, 1)) std::swap(a, b);
        ls.emplace_back(a, b);
        if (rnd(0, 3) == 0) ls.emplace_back(b, a);   // the opposite side
        if (rnd(0, 5) == 0) ls.emplace_back(Pt(a.x + rnd(-1, 1), a.y + rnd(-1, 1)), Pt(b.x + rnd(-1, 1), b.y + rnd(-1, 1)));
        if (rnd(0, 5) == 0) ls.emplace_back(a, Pt(2 * b.x - a.x, 2 * b.y - a.y));   // the same line, longer
        if (rnd(0, 7) == 0) ls.emplace_back(ls.back());                           // duplicate
    }
    std::erase_if(ls, [](const Ln &l) { return l.a == l.b; });
    if (rnd(0, 5) == 0) {
        const int B = 20;
        for (Pt p : {Pt(-B, -B), Pt(B, -B), Pt(B, B), Pt(-B, B)}) ls.emplace_back(p, Pt(-p.y, p.x));
    }
    std::ranges::shuffle(ls, rng);
    return ls;
}

int main() {
    // intersection_side_relaxed against moving each line outward by a small eps in long double
    for (int it = 0; it < 300000; it++) {
        auto ls = gen();
        if (ls.size() < 3) continue;
        Ln &l1 = ls[0], &l2 = ls[1], &l = ls[2];
        if (parallel(l1, l2)) continue;
        const long double eps = 1e-9;
        auto moved = [&](const Ln &m) {
            // cross(u, p - a') = cross(u, p - a) + eps
            Point<long double> u(m.direction()), w(u.y, -u.x);
            Point<long double> a = Point<long double>(m.a) + w * (eps / dist2(u));
            return Line<long double>(a, a + u);
        };
        auto p = line_intersection<long double>(moved(l1), moved(l2));
        auto m = moved(l);
        long double val = cross(m.direction(), p - m.a);
        int expect = val > 1e-14 ? 1 : val < -1e-14 ? -1 : 0;
        assert(intersection_side_relaxed(l1, l2, l) == expect);
    }

    std::map<HalfPlaneShape, int> cnt;
    for (int it = 0; it < 100000; it++) {
        auto ls = gen();
        std::vector<Q> v;
        auto expect = brute(ls, v);
        auto [kind, h] = closed_half_plane_intersection(ls);
        assert(kind == expect);
        assert(half_plane_unbounded(ls) == (kind == unbounded));
        cnt[kind]++;
        std::vector<RawLine> r;
        for (auto &l : h) r.emplace_back(raw(l));
        int k = std::ssize(h);
        if (kind == empty) {
            assert(k == 0);
        } else if (kind == point) {
            assert(k == 2 && !parallel(h[0], h[1]) && meet(r[0], r[1]) == v[0]);
        } else if (kind == segment) {
            assert(k == 3 && !parallel(h[0], h[1]) && !parallel(h[0], h[2]));
            Q p = meet(r[0], r[1]), q = meet(r[0], r[2]);
            assert(!(p == q) && same_set(v, {p, q}));
        } else if (kind == ray) {
            assert(k == 2 && !parallel(h[0], h[1]));
            Q p = meet(r[0], r[1]);
            assert(v.size() == 2 && (v[0] == p || v[1] == p));
            Q q = v[0] == p ? v[1] : v[0];
            i128 dx = q.x * p.d - p.x * q.d, dy = q.y * p.d - p.y * q.d;
            assert(cr(r[0].ux(), r[0].uy(), dx, dy) == 0 && r[0].ux() * dx + r[0].uy() * dy > 0);
        } else if (kind == line) {
            assert(k == 1 && v.size() == 2 && side_q(v[0], r[0]) == 0 && side_q(v[1], r[0]) == 0);
        } else if (kind == polygon) {
            assert(k >= 3 && k == std::ssize(half_plane_intersection(ls)));
            std::vector<Q> w;
            for (int i = 0; i < k; i++) w.emplace_back(meet(r[i], r[(i + 1) % k]));
            for (int i = 0; i < k; i++) assert(!(w[i] == w[(i + 1) % k]));
            assert(same_set(v, w));
        } else {
            // the same region as the chain, which has no redundant line
            auto hl = h;
            std::vector<Ln> all = ls;
            assert(same_set(vertices(with_box(hl)), v));
            bool strip = k == 2 && parallel(h[0], h[1]);
            for (int i = 0; i + 1 < k && !strip; i++) assert(!parallel(h[i], h[i + 1]));
            for (int i = 1; i + 1 < k; i++) {
                Q p = meet(r[i - 1], r[i]), q = meet(r[i], r[i + 1]);
                i128 dx = q.x * p.d - p.x * q.d, dy = q.y * p.d - p.y * q.d;
                assert(r[i].ux() * dx + r[i].uy() * dy > 0);
            }
        }
    }
    for (auto kind : {empty, point, segment, ray, line, polygon, unbounded}) assert(cnt[kind] > 1000);

    // large coordinates: B of intersection_side_relaxed needs __int128 with C = 1e9
    using BigLn = Line<long long, 1e9>;
    using BigPt = BigLn::Pt;
    const long long L = 1'000'000'000;
    BigPt p(L - 1, L - 1);
    std::vector<BigLn> big{BigLn(BigPt(L - 2, L - 1), p), BigLn(p, BigPt(L - 2, L - 2)), BigLn(p, BigPt(L - 2, L))};
    assert(closed_half_plane_intersection(big).first == point);   // y >= L - 1, y <= x, x + y <= 2L - 2
    big[0] = BigLn(BigPt(L - 3, L - 2), BigPt(L - 2, L - 2));
    assert(closed_half_plane_intersection(big).first == polygon);
    big = {BigLn(BigPt(-L, L - 1), BigPt(L, L - 1)), BigLn(BigPt(L, L - 1), BigPt(-L, L - 1)),
           BigLn(BigPt(-L, L), BigPt(-L, -L)), BigLn(BigPt(L - 1, -L), BigPt(L - 1, L))};
    assert(closed_half_plane_intersection(big).first == segment);   // y = L - 1, -L <= x <= L - 1
    big.pop_back();   // x >= -L only
    assert(closed_half_plane_intersection(big).first == ray);
    big.pop_back();
    assert(closed_half_plane_intersection(big).first == line);
}
