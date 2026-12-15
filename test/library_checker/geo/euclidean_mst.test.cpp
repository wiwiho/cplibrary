#define PROBLEM "https://judge.yosupo.jp/problem/euclidean_mst"

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/DelaunayTriangulation.hpp"
#include "DataStructure/DSU.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<Point<int>> pts(n);
    for (auto &p : pts) std::cin >> p.x >> p.y;

    std::vector<std::tuple<long long, int, int>> es;
    for (auto [u, v] : delaunay_triangulation(pts)) es.emplace_back(dist2(pts[u], pts[v]), u, v);
    // equal points are left out of the triangulation
    std::vector<int> id(n);
    std::ranges::iota(id, 0);
    std::ranges::sort(id, [&](int x, int y) { return pts[x] < pts[y]; });
    for (int i = 1; i < n; i++)
        if (pts[id[i - 1]] == pts[id[i]]) es.emplace_back(0, id[i - 1], id[i]);
    std::ranges::sort(es);

    DSU dsu(n);
    for (auto [w, u, v] : es)
        if (dsu.unionDSU(u, v)) std::cout << u << " " << v << "\n";
}
