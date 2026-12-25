#pragma once

#include "Dinic.hpp"

// n - 1 max flows on an undirected graph (Gusfield's cut tree algorithm)
// edge i - 1 of the result is (i, p, c) for i = 1 .. n - 1, where p is the parent of i when
// rooted at 0 (p < i may not hold): removing it leaves the two sides of a minimum cut
// between i and p, with capacity c
template<typename Cap>
Graph<false, Cap> gomory_hu(const Graph<false, Cap> &g) {
    int n = g.n();
    Dinic<Cap> d(n);
    for (auto &e : g.edges) d.add_edge(e.from, e.to, e.weight, e.weight);
    std::vector<int> par(n);
    std::vector<Cap> w(n);
    for (int i = 1; i < n; i++) {
        int p = par[i];
        d.reset();
        w[i] = d.max_flow(i, p);
        auto cut = min_cut(d, i);
        for (int j = 0; j < n; j++)
            if (j != i && par[j] == p && cut[j]) par[j] = i;
        // the parent of p is on the side of i: p -> pp becomes p -> i -> pp
        if (cut[par[p]]) {
            par[i] = par[p];
            par[p] = i;
            std::swap(w[i], w[p]);
        }
    }
    Graph<false, Cap> res(n);
    for (int i = 1; i < n; i++) res.add_edge(i, par[i], w[i]);
    return res;
}
