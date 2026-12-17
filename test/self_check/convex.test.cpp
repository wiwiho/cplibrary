#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/Convex.hpp"
#include "Geometry/ConvexHull.hpp"
#include "Geometry/Polygon.hpp"
#include "Misc/Views.hpp"

using Pt = Point<int, 100>;
using Ln = Line<int, 100>;

std::mt19937 rng(7122);
int rnd(int l, int r) { return std::uniform_int_distribution<int>(l, r)(rng); }

std::vector<Pt> random_convex(int n, int m) {
    std::vector<Pt> pts(n);
    for (auto &p : pts) p = Pt(rnd(-m, m), rnd(-m, m));
    return get_convex_hull(pts) | vw::index_into(pts) | vw::to_vector;
}

int main() {
    for (int it = 0; it < 100000; it++) {
        int m = rnd(1, 8);
        auto poly = random_convex(rnd(1, 12), m);
        int n = std::ssize(poly);
        Pt p(rnd(-m - 2, m + 2), rnd(-m - 2, m + 2));

        assert(point_to_convex(p, poly) == point_to_polygon(p, poly));

        Pt dir(rnd(-3, 3), rnd(-3, 3));
        int e = convex_extreme(poly, dir);
        for (auto &q : poly) assert(dot(dir, q) <= dot(dir, poly[e]));

        if (n >= 2 && point_to_convex(p, poly) == 1) {
            auto [i, j] = convex_tangents(p, poly);
            for (auto &q : poly) assert(ori(p, poly[i], q) >= 0 && ori(p, poly[j], q) <= 0);
        }

        if (n >= 3) {
            Pt a(rnd(-m - 2, m + 2), rnd(-m - 2, m + 2)), b(rnd(-m - 2, m + 2), rnd(-m - 2, m + 2));
            if (a == b) continue;
            Ln l(a, b);
            auto pos = [&](int k) { return -side(poly[k % n], l); };
            auto [i, j] = line_convex_intersection(l, poly);
            int lo = 1, hi = -1, zeros = 0;
            for (int k = 0; k < n; k++) lo = std::min(lo, pos(k)), hi = std::max(hi, pos(k)), zeros += pos(k) == 0;
            if (i == -1) {
                assert(j == -1 && (lo > 0 || hi < 0));
            } else if (j == -1) {
                assert(zeros == 1 && pos(i) == 0 && (lo == 0 || hi == 0));
            } else if (i == j) {
                assert(pos(i) == 0 && pos(i + 1) == 0 && (lo == 0 || hi == 0));
            } else {
                assert(lo < 0 && hi > 0);
                // vertices j + 1, ..., i are on the left or on l, and the others on the right or on l
                std::vector<bool> left(n);
                for (int k = (j + 1) % n;; k = (k + 1) % n) {
                    left[k] = true;
                    if (k == i) break;
                }
                for (int k = 0; k < n; k++) assert(left[k] ? pos(k) <= 0 : pos(k) >= 0);
                // edges i and j cross l, and l hits edge i first
                assert(pos(i) <= 0 && pos(i + 1) > 0 && pos(j) >= 0 && pos(j + 1) < 0);
                auto x = line_intersection(l, Ln(poly[i], poly[(i + 1) % n]));
                auto y = line_intersection(l, Ln(poly[j], poly[(j + 1) % n]));
                assert(dot(l.direction(), y - x) > 0);
            }
        }

        auto other = random_convex(rnd(1, 8), rnd(1, 5));
        auto sum = minkowski_sum(poly, other);
        std::vector<decltype(poly[0] + other[0])> all;
        for (auto &u : poly)
            for (auto &v : other) all.emplace_back(u + v);
        assert(sum == (get_convex_hull(all) | vw::index_into(all) | vw::to_vector));
    }

    // near the bound of Point<int>
    {
        const int M = 1'000'000'000;
        std::vector<Point<int>> sq{ {-M, -M}, {M, -M}, {M, M}, {-M, M} };
        assert(point_to_convex(Point<int>(M, 0), sq) == 0);
        assert(point_to_convex(Point<int>(M - 1, M - 1), sq) == -1);
        assert(convex_extreme(sq, Point<int>(1, 1)) == 2);
        auto big = minkowski_sum(sq, sq);
        static_assert(std::same_as<decltype(big)::value_type, Point<int, 2e9>>);
        assert(big[2] == Point<int>(2 * M - 1, 2 * M - 1) + Point<int>(1, 1));
        auto [i, j] = line_convex_intersection(Line<int>(Point<int>(-M, -M), Point<int>(M, M)), sq);
        assert(i == 0 && j == 2);
    }
}
