#define PROBLEM "https://cses.fi/problemset/task/2195"
#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/Point.hpp"
#include "Geometry/ConvexHull.hpp"

using Pt = Point<int, 0, long long>;

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);
    
    int n;
    std::cin >> n;

    std::vector<Pt> pts(n);
    for (int i = 0; i < n; i++) std::cin >> pts[i].x >> pts[i].y;

    auto convex_hull = get_convex_hull_nonstrict(pts);

    std::cout << std::ssize(convex_hull) << "\n";
    for (auto id : convex_hull) {
        auto p = pts[id];
        std::cout << p.x << " " << p.y << "\n";
    }

}
