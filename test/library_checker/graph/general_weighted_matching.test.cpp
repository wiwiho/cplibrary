#define PROBLEM "https://judge.yosupo.jp/problem/general_weighted_matching"

#include <cassert>
#include <bits/stdc++.h>
#include "Graph/WeightedGeneralMatching.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    Graph<false, long long> g(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        long long w;
        std::cin >> u >> v >> w;
        g.add_edge(u, v, w);
    }
    auto res = weighted_general_matching(g);
    std::vector<std::pair<int, int>> es;
    for (int v = 0; v < n; v++)
        if (v < res.mate[v]) es.emplace_back(v, res.mate[v]);
    std::cout << es.size() << " " << res.weight << "\n";
    for (auto [u, v] : es) std::cout << u << " " << v << "\n";
}
