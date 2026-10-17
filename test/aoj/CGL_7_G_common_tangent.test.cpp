#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/4/CGL/all/CGL_7_G"
#define ERROR 0.00001

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/Circle.hpp"

using C = Circle<long long>;

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);
    C c1, c2;
    std::cin >> c1.o.x >> c1.o.y >> c1.r >> c2.o.x >> c2.o.y >> c2.r;
    std::vector<Point<double>> res;
    for (auto l : external_tangent(c1, c2)) res.push_back(l.a);
    for (auto l : internal_tangent(c1, c2)) res.push_back(l.a);
    if (int type = count_common_tangents(c1, c2); type == 1 || type == 3)
        res.push_back(circle_intersection(c1, c2)[0]);
    std::ranges::sort(res);
    std::cout << std::fixed << std::setprecision(10);
    for (auto q : res) std::cout << q.x << ' ' << q.y << '\n';
}
