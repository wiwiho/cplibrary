#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/4/CGL/all/CGL_7_B"
#define ERROR 0.000001

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/Centers.hpp"

using Pt = Point<long long>;

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);
    Pt a, b, c;
    std::cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y;
    auto o = incenter(a, b, c);
    double r = std::abs(cross(b - a, c - a)) / (dist(a, b) + dist(b, c) + dist(c, a));
    std::cout << std::fixed << std::setprecision(10) << o.x << ' ' << o.y << ' ' << r << '\n';
}
