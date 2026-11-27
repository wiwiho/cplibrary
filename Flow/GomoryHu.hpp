#pragma once

#include "Dinic.hpp"

// n - 1 max flows on an undirected graph
// edge i - 1 of the result is (i, p, c) for i = 1 .. n - 1: the min cut between u and v
// is the minimum c on the tree path between them
template<typename Cap>
Graph<false, Cap> gomory_hu(const Graph<false, Cap> &g) {
    int n = g.n();
    Dinic<Cap> d(n);
    for (auto &e : g.edges) d.add_edge(e.from, e.to, e.weight, e.weight);
    std::vector<int> par(n);
    Graph<false, Cap> res(n);
    for (int i = 1; i < n; i++) {
        d.reset();
        res.add_edge(i, par[i], d.max_flow(i, par[i]));
        auto cut = min_cut(d, i);
        for (int j = i + 1; j < n; j++)
            if (par[j] == par[i] && cut[j]) par[j] = i;
    }
    return res;
}
