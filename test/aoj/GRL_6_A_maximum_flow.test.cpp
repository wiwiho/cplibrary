#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/6/GRL_6_A"

#include <cassert>
#include <bits/stdc++.h>
#include "Flow/Dinic.hpp"

int main() {
    int n, m;
    std::cin >> n >> m;
    Dinic<int> d(n);
    for (int i = 0; i < m; i++) {
        int u, v, c;
        std::cin >> u >> v >> c;
        d.add_edge(u, v, c);
    }
    int flow = d.max_flow(0, n - 1);
    // the cut found from the residual network has the same capacity
    auto cut = min_cut(d, 0);
    int cap = 0;
    for (int id = 0; id < m; id++) {
        auto [u, j] = d.pos[id];
        if (cut[u] && !cut[d.g[u][j].to]) cap += d.g[u][j].cap;
    }
    assert(cap == flow);
    std::cout << flow << "\n";
}
