#define PROBLEM "https://judge.yosupo.jp/problem/assignment"

#include <cassert>
#include <bits/stdc++.h>
#include "Flow/MCMF.hpp"
#include "Graph/KuhnMunkres.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    int s = 2 * n, t = s + 1;
    MCMF<int, long long> f(2 * n + 2);
    std::vector<std::vector<int>> id(n, std::vector<int>(n));
    BipartiteGraph<long long> g(n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            long long a;
            std::cin >> a;
            id[i][j] = f.add_edge(i, n + j, 1, a);
            g.add_edge(i, j, -a);
        }
    for (int i = 0; i < n; i++) f.add_edge(s, i, 1, 0), f.add_edge(n + i, t, 1, 0);
    auto [flow, cost] = f.min_cost_flow(s, t);
    assert(flow == n);
    auto km = kuhn_munkres(g, true);
    assert(km && -km->weight == cost);
    std::cout << cost << "\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (f.flow(id[i][j])) std::cout << j << " \n"[i + 1 == n];
}
