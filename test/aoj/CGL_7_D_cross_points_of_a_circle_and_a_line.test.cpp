#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/4/CGL/all/CGL_7_D"
#define ERROR 0.000001

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/Circle.hpp"

using C = Circle<long long>;

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);
    C c;
    int q;
    std::cin >> c.o.x >> c.o.y >> c.r >> q;
    std::cout << std::fixed << std::setprecision(10);
    while (q--) {
        C::Ln l;
        std::cin >> l.a.x >> l.a.y >> l.b.x >> l.b.y;
        auto res = circle_line_intersection(c, l);
        std::ranges::sort(res);
        std::cout << res[0].x << ' ' << res[0].y << ' ' << res[1].x << ' ' << res[1].y << '\n';
    }
}
