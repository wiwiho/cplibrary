#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/4/CGL/all/CGL_7_F"
#define ERROR 0.00001

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/Circle.hpp"

using C = Circle<long long>;

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);
    C::Pt p;
    C c;
    std::cin >> p.x >> p.y >> c.o.x >> c.o.y >> c.r;
    auto res = point_circle_tangent(p, c);
    std::ranges::sort(res);
    std::cout << std::fixed << std::setprecision(10);
    for (auto q : res) std::cout << q.x << ' ' << q.y << '\n';
}
