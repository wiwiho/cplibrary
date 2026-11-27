#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/6/GRL_6_B"

#include <cassert>
#include <bits/stdc++.h>
#include "Flow/MCMF.hpp"

int main() {
    int n, m, k;
    std::cin >> n >> m >> k;
    MCMF<int, int> dij(n), spfa(n, true);
    for (int i = 0; i < m; i++) {
        int u, v, c, d;
        std::cin >> u >> v >> c >> d;
        dij.add_edge(u, v, c, d), spfa.add_edge(u, v, c, d);
    }
    auto res = dij.min_cost_flow(0, n - 1, k);
    assert(res == spfa.min_cost_flow(0, n - 1, k));
    std::cout << (res.first == k ? res.second : -1) << "\n";
}
