#define PROBLEM "https://judge.yosupo.jp/problem/sort_points_by_argument"

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/Point.hpp"

using Pt = Point<long long>;

int group(const Pt &p) {
    if (p.y < 0) return 0;
    if (p.y == 0 && p.x >= 0) return 1;
    if (p.y > 0) return 2;
    return 3;
}

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n;
    std::cin >> n;

    std::vector<Pt> pts(n);
    for (int i = 0; i < n; i++) std::cin >> pts[i].x >> pts[i].y;

    std::ranges::sort(pts, [&](const Pt &a, const Pt &b){
        if (int A = group(a), B = group(b); A != B)
            return A < B;
        return cross(a, b) > 0;
    });

    for (auto p : pts) std::cout << p.x << " " << p.y << "\n";

}
