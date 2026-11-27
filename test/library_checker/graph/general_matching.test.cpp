#define PROBLEM "https://judge.yosupo.jp/problem/general_matching"

#include <cassert>
#include <bits/stdc++.h>
#include "Graph/GeneralMatching.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    Graph<false> g(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        std::cin >> u >> v;
        g.add_edge(u, v);
    }
    GeneralMatching gm(g);
    gm.solve();
    // maximum: no augmenting path from any unmatched vertex
    for (int s = 0; s < n; s++) {
        if (gm.mate[s] != -1) continue;
        auto reach = gm.alternating_reach(s);
        for (int t = 0; t < n; t++) assert(t == s || gm.mate[t] != -1 || !reach.odd[t]);
    }
    std::cout << gm.size << "\n";
    for (int v = 0; v < n; v++)
        if (v < gm.mate[v]) std::cout << v << " " << gm.mate[v] << "\n";
}
