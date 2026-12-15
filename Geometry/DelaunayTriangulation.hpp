#pragma once

#include "Point.hpp"
#include "Centers.hpp"

// edges of a Delaunay triangulation as index pairs, each edge once, by divide and conquer on a
// quad-edge structure; of equal points only the smallest index is used
// cocircular points give one of the triangulations, collinear points a path
template<typename T, Bound C>
std::vector<std::pair<int, int>> delaunay_triangulation(const std::vector<Point<T, C>> &pts) {
    std::vector<int> id(std::ssize(pts));
    std::ranges::iota(id, 0);
    std::ranges::stable_sort(id, [&](int x, int y) { return pts[x] < pts[y]; });
    id.erase(std::ranges::unique(id, [&](int x, int y) { return pts[x] == pts[y]; }).begin(), id.end());
    // edge e goes from org[e] to org[e ^ 1]; nxt / prv: the next edge counterclockwise / clockwise
    // around org[e]; deleted edges have org -1
    std::vector<int> org, nxt, prv;
    auto make_edge = [&](int u, int v) {
        int e = std::ssize(org);
        for (int i : {0, 1}) org.emplace_back(i ? v : u), nxt.emplace_back(e + i), prv.emplace_back(e + i);
        return e;
    };
    auto dest = [&](int e) { return org[e ^ 1]; };
    auto lnext = [&](int e) { return prv[e ^ 1]; };
    auto rprev = [&](int e) { return nxt[e ^ 1]; };
    auto splice = [&](int a, int b) {
        std::swap(nxt[a], nxt[b]);
        prv[nxt[a]] = a, prv[nxt[b]] = b;
    };
    auto connect = [&](int a, int b) {
        int e = make_edge(dest(a), org[b]);
        splice(e, lnext(a)), splice(e ^ 1, b);
        return e;
    };
    auto remove = [&](int e) {
        splice(e, prv[e]), splice(e ^ 1, prv[e ^ 1]);
        org[e] = org[e ^ 1] = -1;
    };
    auto ccw = [&](int a, int b, int c) { return ori(pts[a], pts[b], pts[c]) > 0; };
    auto right_of = [&](int x, int e) { return ccw(x, dest(e), org[e]); };
    auto left_of = [&](int x, int e) { return ccw(x, org[e], dest(e)); };
    auto in_circle = [&](int a, int b, int c, int p) {
        return point_in_circumcircle(pts[a], pts[b], pts[c], pts[p]) < 0;
    };
    // triangulates id[l..r]; returns the hull edge out of the leftmost point (counterclockwise) and
    // the one out of the rightmost point (clockwise)
    auto solve = [&](this auto &&self, int l, int r) -> std::pair<int, int> {
        if (r - l == 1) {
            int a = make_edge(id[l], id[r]);
            return {a, a ^ 1};
        }
        if (r - l == 2) {
            int a = make_edge(id[l], id[l + 1]), b = make_edge(id[l + 1], id[r]);
            splice(a ^ 1, b);
            if (ccw(id[l], id[l + 1], id[r])) {
                connect(b, a);
                return {a, b ^ 1};
            }
            if (ccw(id[l], id[r], id[l + 1])) {
                int c = connect(b, a);
                return {c ^ 1, c};
            }
            return {a, b ^ 1};
        }
        int mid = (l + r) / 2;
        auto [ldo, ldi] = self(l, mid);
        auto [rdi, rdo] = self(mid + 1, r);
        // the lower common tangent
        while (true) {
            if (left_of(org[rdi], ldi)) ldi = lnext(ldi);
            else if (right_of(org[ldi], rdi)) rdi = rprev(rdi);
            else break;
        }
        int base = connect(rdi ^ 1, ldi);
        if (org[ldi] == org[ldo]) ldo = base ^ 1;
        if (org[rdi] == org[rdo]) rdo = base;
        // zip upwards, deleting the edges whose circumcircles contain the new candidate
        while (true) {
            int lc = rprev(base);
            bool lv = right_of(dest(lc), base);
            if (lv) {
                while (right_of(dest(nxt[lc]), base) && in_circle(dest(base), org[base], dest(lc), dest(nxt[lc]))) {
                    int t = nxt[lc];
                    remove(lc), lc = t;
                }
            }
            int rc = prv[base];
            bool rv = right_of(dest(rc), base);
            if (rv) {
                while (right_of(dest(prv[rc]), base) && in_circle(dest(base), org[base], dest(rc), dest(prv[rc]))) {
                    int t = prv[rc];
                    remove(rc), rc = t;
                }
            }
            if (!lv && !rv) break;
            if (!lv || (rv && in_circle(dest(lc), org[lc], org[base], dest(rc)))) base = connect(rc, base ^ 1);
            else base = connect(base ^ 1, lc ^ 1);
        }
        return {ldo, rdo};
    };
    if (std::ssize(id) >= 2) solve(0, std::ssize(id) - 1);
    std::vector<std::pair<int, int>> res;
    for (int e = 0; e < std::ssize(org); e += 2)
        if (org[e] != -1) res.emplace_back(org[e], org[e + 1]);
    return res;
}
