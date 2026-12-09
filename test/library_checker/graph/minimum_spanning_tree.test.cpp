#define PROBLEM "https://judge.yosupo.jp/problem/minimum_spanning_tree"

#include <cassert>
#include <bits/stdc++.h>

#include "DataStructure/DSU.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;

    DSU dsu(n);
    std::vector<std::tuple<int, int, int, int>> edges(m);
    for (int i = 0; i < m; i++) {
        int a, b, c;
        std::cin >> a >> b >> c;
        edges[i] = std::make_tuple(c, a, b, i);
    }
    std::ranges::sort(edges);
    long long ans = 0;
    std::vector<int> sol;
    for (auto [w, u, v, id] : edges) {
        if (dsu.unionDSU(u, v)) {
            ans += w;
            sol.emplace_back(id);
        }
    }
    std::cout << ans << "\n";
    for (int i = 0; i < n - 1; i++)
        std::cout << sol[i] << " \n"[i == n - 2];

}
