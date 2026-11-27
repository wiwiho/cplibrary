#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/7/GRL_7_A"

#include <cassert>
#include <bits/stdc++.h>
#include "Graph/BipartiteMatching.hpp"

int main() {
    int nl, nr, m;
    std::cin >> nl >> nr >> m;
    BipartiteGraph g(nl, nr);
    for (int i = 0; i < m; i++) {
        int x, y;
        std::cin >> x >> y;
        g.add_edge(x, y);
    }
    BipartiteMatching kuhn(g), hk(g), inc(g);
    kuhn.kuhn(), hk.hopcroft_karp();
    for (int l = 0; l < nl; l++) inc.augment(l);
    assert(kuhn.size == hk.size && kuhn.size == inc.size);
    // Konig: a vertex cover of the same size
    auto [cl, cr] = kuhn.min_vertex_cover();
    assert(std::ranges::count(cl, true) + std::ranges::count(cr, true) == kuhn.size);
    for (auto [l, r] : g.edges) assert(cl[l] || cr[r]);
    std::cout << kuhn.size << "\n";
}
