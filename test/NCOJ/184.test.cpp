#define PROBLEM "https://oj.ntucpc.org/problems/184"
#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/Point.hpp"
#include "Geometry/Line.hpp"
#include "Geometry/PolarAngle.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n;
    std::cin >> n;
    std::vector<Line<int>> pts(n);
    for (int i = 0; i < n; i++) {
        std::cin >> pts[i].a.x >> pts[i].a.y >> pts[i].b.x >> pts[i].b.y;
    }

    int ans = 0;
    auto gao = [&](Point<int> o) {
        std::vector<std::pair<Point<int, 2e9>, int>> ev;
        int cur = 0;
        for (auto ln : pts) {
            auto [a, b] = ln;
            if (point_on_seg(o, ln)) {
                cur++;
                continue;
            }
            if (ori(a, b, o) < 0) std::swap(a, b);
            a -= o; b -= o;
            if (half_plane(a) != half_plane(b)) cur++;
            if (half_plane(a) == 1) a = -a;
            if (half_plane(b) == 1) b = -b;
            ev.emplace_back(a, 1);
            ev.emplace_back(b, -1);
        }
        std::ranges::sort(ev, [&](const auto &x, const auto &y) {
            if (same_direction(x.first, y.first))
                return x.second > y.second;
            return cross(x.first, y.first) > 0;
        });
        ans = std::max(ans, cur);
        for (auto [dir, add] : ev) {
            cur += add;
            ans = std::max(ans, cur);
        }
    };
    
    for (auto [a, b] : pts)
        gao(a), gao(b);

    std::cout << ans << "\n";

}
