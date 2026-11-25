#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/1/GRL_1_B"

#include <cassert>
#include <bits/stdc++.h>
#include "Graph/BellmanFord.hpp"

int main() {
    int n, m, r;
    std::cin >> n >> m >> r;
    Graph<true, int> g(n);
    for (int i = 0; i < m; i++) {
        int s, t, d;
        std::cin >> s >> t >> d;
        g.add_edge(s, t, d);
    }
    auto sp = bellman_ford<long long>(g, r);
    if (std::ranges::any_of(sp.neg_inf, std::identity())) {
        std::cout << "NEGATIVE CYCLE\n";
        return 0;
    }
    for (int v = 0; v < n; v++) {
        if (sp.reachable[v]) std::cout << sp.dis[v] << "\n";
        else std::cout << "INF\n";
    }
}
