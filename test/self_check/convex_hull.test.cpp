#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/Point.hpp"
#include "Geometry/Line.hpp"
#include "Geometry/ConvexHull.hpp"

using Pt = Point<int>;

std::mt19937 rng(7122);
int rnd(int l, int r) { return std::uniform_int_distribution<int>(l, r)(rng); }

// the corners of the hull by brute force: points not in the hull of the others, without duplicates
std::vector<Pt> brute_corners(std::vector<Pt> pts) {
    std::ranges::sort(pts);
    pts.erase(std::ranges::unique(pts).begin(), pts.end());
    int n = std::ssize(pts);
    if (n <= 2) return pts;
    std::vector<Pt> res;
    for (int i = 0; i < n; i++) {
        // not a corner iff on a segment or in a triangle of other points
        bool inside = false;
        for (int a = 0; a < n && !inside; a++)
            for (int b = 0; b < n && !inside; b++) {
                if (a == i || b == i || a == b) continue;
                if (point_on_seg(pts[i], Line<int>(pts[a], pts[b]))) inside = true;
                for (int c = 0; c < n && !inside; c++) {
                    if (c == i || c == a || c == b) continue;
                    int s1 = ori(pts[a], pts[b], pts[i]), s2 = ori(pts[b], pts[c], pts[i]), s3 = ori(pts[c], pts[a], pts[i]);
                    if (ori(pts[a], pts[b], pts[c]) > 0 && s1 >= 0 && s2 >= 0 && s3 >= 0) inside = true;
                }
            }
        if (!inside) res.emplace_back(pts[i]);
    }
    return res;
}

// the points on the boundary, counterclockwise from the smallest, from the corners
std::vector<Pt> brute_boundary(std::vector<Pt> pts, const std::vector<Pt> &hull) {
    std::ranges::sort(pts);
    pts.erase(std::ranges::unique(pts).begin(), pts.end());
    if (std::ssize(hull) <= 1) return hull;
    if (std::ssize(hull) == 2) return pts;   // all collinear: the sorted points
    std::vector<Pt> res;
    int k = std::ssize(hull);
    for (int i = 0; i < k; i++) {
        Pt a = hull[i], b = hull[(i + 1) % k];
        std::vector<Pt> on;
        for (auto p : pts)
            if (point_on_seg(p, Line<int>(a, b)) && p != b) on.emplace_back(p);
        std::ranges::sort(on, [&](Pt p, Pt q) { return dist2(p, a) < dist2(q, a); });
        res.insert(res.end(), on.begin(), on.end());
    }
    return res;
}

int main() {
    for (int it = 0; it < 30000; it++) {
        int n = rnd(1, 12), m = rnd(1, 4);
        std::vector<Pt> pts(n);
        int mode = rnd(0, 2);
        for (auto &p : pts) {
            if (mode == 0) p = Pt(rnd(0, m), rnd(0, m));
            else if (mode == 1) { int t = rnd(-m, m); p = Pt(2 * t + 1, -t); }   // all on one line
            else p = Pt(rnd(0, m), rnd(0, 1) * m);                               // two horizontal lines
        }
        auto to_pts = [&](const std::vector<int> &id) {
            std::vector<Pt> res;
            for (int i : id) res.emplace_back(pts[i]);
            return res;
        };
        auto strict = to_pts(get_convex_hull(pts));
        auto corners = brute_corners(pts);
        assert(std::ranges::is_permutation(strict, corners));
        if (std::ssize(strict) >= 3) {
            assert(strict[0] == *std::ranges::min_element(corners));
            for (int i = 0; i < std::ssize(strict); i++)
                assert(ori(strict[i], strict[(i + 1) % std::ssize(strict)], strict[(i + 2) % std::ssize(strict)]) > 0);
        }
        assert(to_pts(get_convex_hull(pts, false)) == brute_boundary(pts, strict));
    }
    // presorted input
    std::vector<Pt> line{ {0, 0}, {1, 1}, {2, 2}, {3, 3} };
    assert(get_convex_hull(line, false, false) == std::vector<int>({0, 1, 2, 3}));
    assert(get_convex_hull(line, true, false) == std::vector<int>({0, 3}));
}
