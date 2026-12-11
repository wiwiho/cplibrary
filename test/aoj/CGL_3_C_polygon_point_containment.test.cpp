#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/4/CGL/all/CGL_3_C"

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/Polygon.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);
    int n;
    std::cin >> n;
    std::vector<Point<int>> poly(n);
    for (auto &[x, y] : poly) std::cin >> x >> y;
    int q;
    std::cin >> q;
    while (q--) {
        Point<int> p;
        std::cin >> p.x >> p.y;
        std::cout << 1 - point_to_polygon(p, poly) << '\n';
    }
}
