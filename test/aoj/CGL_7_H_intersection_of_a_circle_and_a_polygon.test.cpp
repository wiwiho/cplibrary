#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/4/CGL/all/CGL_7_H"
#define ERROR 0.00001

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/Circle.hpp"

using C = Circle<long long>;

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);
    int n;
    C c;
    std::cin >> n >> c.r;
    std::vector<C::Pt> pts(n);
    for (auto &p : pts) std::cin >> p.x >> p.y;
    double ans = 0;
    for (int i = 0; i < n; i++)
        ans += triangle_circle_intersection_area(c, pts[i], pts[(i + 1) % n]);
    std::cout << std::fixed << std::setprecision(10) << ans << '\n';
}
