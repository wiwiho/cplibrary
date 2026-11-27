#define PROBLEM "https://judge.yosupo.jp/problem/bipartitematching"

#include <cassert>
#include <bits/stdc++.h>
#include "Flow/Dinic.hpp"
#include "Graph/BipartiteMatching.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int l, r, m;
    std::cin >> l >> r >> m;
    int s = l + r, t = s + 1;
    Dinic<int> d(l + r + 2);
    BipartiteGraph bg(l, r);
    std::vector<int> id(m);
    for (int i = 0; i < m; i++) {
        int a, b;
        std::cin >> a >> b;
        id[i] = d.add_edge(a, l + b, 1);
        bg.add_edge(a, b);
    }
    BipartiteMatching bm(bg);
    bm.hopcroft_karp();
    for (int i = 0; i < l; i++) d.add_edge(s, i, 1);
    for (int i = 0; i < r; i++) d.add_edge(l + i, t, 1);
    int k = d.max_flow(s, t);
    assert(k == bm.size);
    std::cout << k << "\n";
    for (int i = 0; i < m; i++) {
        if (d.flow(id[i]) == 0) continue;
        auto [u, j] = d.pos[id[i]];
        std::cout << u << " " << d.g[u][j].to - l << "\n";
    }
}
