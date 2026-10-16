#define PROBLEM "https://judge.yosupo.jp/problem/static_convex_hull"

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/Point.hpp"
#include "Geometry/ConvexHull.hpp"

using Pt = Point<int, 0, long long>;

void solve() {

    int n;
    std::cin >> n;

    std::vector<Pt> pts(n);
    for (int i = 0; i < n; i++) std::cin >> pts[i].x >> pts[i].y;

    auto convex_hull = get_convex_hull(pts);

    std::cout << std::ssize(convex_hull) << "\n";
    for (auto id : convex_hull) {
        auto p = pts[id];
        std::cout << p.x << " " << p.y << "\n";
    }

}

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);
    
    int T;
    std::cin >> T;
    while (T--) solve();

}
