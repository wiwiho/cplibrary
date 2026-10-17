#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/4/CGL/all/CGL_7_E"
#define ERROR 0.000001

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/Circle.hpp"

using C = Circle<long long>;

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);
    C c1, c2;
    std::cin >> c1.o.x >> c1.o.y >> c1.r >> c2.o.x >> c2.o.y >> c2.r;
    auto res = circle_intersection(c1, c2);
    std::ranges::sort(res);
    std::cout << std::fixed << std::setprecision(10);
    std::cout << res[0].x << ' ' << res[0].y << ' ' << res[1].x << ' ' << res[1].y << '\n';
}
