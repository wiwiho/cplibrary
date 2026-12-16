#define PROBLEM "https://oj.ntucpc.org/problems/1171"
#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/Point.hpp"
#include "Geometry/HalfPlaneIntersection.hpp"
#include "Geometry/VoronoiDiagram.hpp"
#include "Geometry/Polygon.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n;
    std::cin >> n;
    const int C = 100000000;
    std::vector<Point<int, C>> pts(n);
    for (auto &p : pts) std::cin >> p.x >> p.y;

    // the area of each Voronoi cell, or -1 if it is unbounded
    for (auto &lines : voronoi_bisectors(pts)) {
        if (half_plane_unbounded(lines)) {
            std::cout << "-1\n";
            continue;
        }
        auto inter = half_plane_intersection(lines);
        std::vector<decltype(line_intersection(inter[0], inter[1]))> p;
        for (int i = 0; i < std::ssize(inter); i++)
            p.emplace_back(line_intersection(inter[i], inter[(i + 1) % std::ssize(inter)]));
        // the bisectors are in doubled coordinates
        std::cout << std::fixed << std::setprecision(20) << twice_area(p) / 8.0 << "\n";
    }
}
