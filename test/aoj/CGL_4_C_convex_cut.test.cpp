#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/4/CGL/all/CGL_4_C"
#define ERROR 0.00001

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/Convex.hpp"
#include "Geometry/ConvexHull.hpp"
#include "Geometry/Polygon.hpp"
#include "Misc/Views.hpp"

using Pt = Point<int>;

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);
    int n;
    std::cin >> n;
    std::vector<Pt> poly(n);
    for (auto &[x, y] : poly) std::cin >> x >> y;
    // the input may have collinear vertices
    poly = get_convex_hull(poly) | vw::index_into(poly) | vw::to_vector;
    n = std::ssize(poly);
    int q;
    std::cin >> q;
    std::cout << std::fixed << std::setprecision(10);
    while (q--) {
        Line<int> l;
        std::cin >> l.a.x >> l.a.y >> l.b.x >> l.b.y;
        auto [i, j] = line_convex_intersection(l, poly);
        if (j == -1 || i == j) {
            // not cut: entirely on one side
            bool left = std::ranges::any_of(poly, [&](const Pt &p) { return side(p, l) > 0; });
            std::cout << (left ? twice_area(poly) / 2.0 : 0.0) << '\n';
            continue;
        }
        std::vector<Point<double>> cut{ line_intersection(l, Line<int>(poly[j], poly[(j + 1) % n])) };
        for (int k = (j + 1) % n; k != (i + 1) % n; k = (k + 1) % n) cut.emplace_back(poly[k]);
        cut.emplace_back(line_intersection(l, Line<int>(poly[i], poly[(i + 1) % n])));
        std::cout << twice_area(cut) / 2 << '\n';
    }
}
