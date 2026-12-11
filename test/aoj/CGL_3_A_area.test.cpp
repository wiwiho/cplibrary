#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/4/CGL/all/CGL_3_A"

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
    long long s = twice_area(poly);
    std::cout << s / 2 << '.' << (s % 2 ? 5 : 0) << '\n';
}
