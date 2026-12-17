#define PROBLEM "https://oj.ntucpc.org/problems/121"
#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/Point.hpp"
#include "Geometry/Line.hpp"
#include "Geometry/ConvexHull.hpp"
#include "Geometry/Convex.hpp"
#include "Misc/Views.hpp"

using T = long double;

T solve(Point<int> A, Point<int> B, const std::vector<Point<int>> &hull) {
    T ans = 49;
    int n = std::ssize(hull);

    auto get_angle = [&](auto a, auto b, auto c) {
        auto v1 = b - a;
        auto v2 = c - a;
        return dot(v1, v2) / dist(v1) / dist(v2);
    };

    std::vector<Point<T>> pt;
    Line<T> road(A, B);
    for (int i = 0; i < n; i++) {
        Line<T> edge(hull[i], hull[(i + 1) % n]);
        if (point_on_line(hull[i], road))
            ans = std::min<T>(ans, get_angle(hull[i], hull[(i + 1) % n], hull[(i - 1 + n) % n]));
        if (line_seg_strictly_intersect(road, edge)) ans = -1;
        if (!parallel(road, edge)) pt.emplace_back(line_intersection<T>(road, edge));
    }

    if (ans < 49) return ans;

    pt.emplace_back(A);
    pt.emplace_back(B);
    std::ranges::sort(pt, [&](Point<T> x, Point<T> y) { return dot(A, B, x) < dot(A, B, y); });

    for (int i = 0; i + 1 < std::ssize(pt); i++) {
        Point<T> cur = pt[i], nxt = pt[i + 1];
        Point<T> midp = (cur + nxt) / 2;
        auto [x, y] = convex_tangents(midp, hull);
        auto eval = [&](T m) {
            auto p = cur * m + nxt * (1 - m);
            return get_angle(p, hull[x], hull[y]);
        };
        T l = 0, r = 1;
        for (int _ = 0; _ < 100; _++) {
            T m1 = (l * 2 + r) / 3;
            T m2 = (l + r * 2) / 3;
            if (eval(m1) < eval(m2)) r = m2;
            else l = m1;
        }
        ans = std::min(ans, eval((l + r) / 2));
    }

    auto gao = [&](auto st, auto dir) {
        Point<T> tmp = st + dir;
        auto [x, y] = convex_tangents(tmp, hull);
        auto eval = [&](T m) {
            auto p = st + dir * m;
            return get_angle(p, hull[x], hull[y]);
        };
        T l = 0, r = 2;
        while (eval(r - 1) > eval(r)) r *= 2;
        for (int _ = 0; _ < 100; _++) {
            T m1 = (l * 2 + r) / 3;
            T m2 = (l + r * 2) / 3;
            if (eval(m1) < eval(m2)) r = m2;
            else l = m1;
        }
        ans = std::min(ans, eval((l + r) / 2));
    };
    gao(pt.front(), A - B);
    gao(pt.back(), B - A);

    return ans;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n;
    std::cin >> n;
    Point<int> A, B;
    std::cin >> A.x >> A.y >> B.x >> B.y;
    std::vector<Point<int>> hull(n);
    for (auto &p : hull) std::cin >> p.x >> p.y;

    hull = get_convex_hull(hull) | vw::index_into(hull) | vw::to_vector;

    std::cout << std::fixed << std::setprecision(20) << solve(A, B, hull) << "\n";
}
