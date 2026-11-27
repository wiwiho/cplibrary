#pragma once

#include "Graph.hpp"

// returns the weight and one side of a minimum cut
template<typename W>
std::pair<W, std::vector<bool>> stoer_wagner(const Graph<false, W> &g) {
    int n = g.n();
    assert(n >= 2);
    std::vector<std::vector<W>> w(n, std::vector<W>(n));
    for (auto [u, v, x] : g.edges)
        if (u != v) w[u][v] += x, w[v][u] += x;
    // group[v]: the original vertices merged into v
    std::vector<std::vector<int>> group(n);
    for (int v = 0; v < n; v++) group[v] = {v};
    std::vector<bool> del(n), side;
    W best{};
    for (int phase = 0; phase < n - 1; phase++) {
        // maximum adjacency order, s and t are the last two
        std::vector<W> key(n);
        std::vector<bool> vis(n);
        int s = -1, t = -1;
        for (int i = 0; i < n - phase; i++) {
            int cur = -1;
            for (int v = 0; v < n; v++)
                if (!del[v] && !vis[v] && (cur == -1 || key[cur] < key[v])) cur = v;
            vis[cur] = true, s = t, t = cur;
            for (int v = 0; v < n; v++)
                if (!del[v] && !vis[v]) key[v] += w[cur][v];
        }
        if (phase == 0 || key[t] < best) {
            best = key[t], side.assign(n, false);
            for (int v : group[t]) side[v] = true;
        }
        // merge t into s
        group[s].insert(group[s].end(), group[t].begin(), group[t].end());
        for (int v = 0; v < n; v++) w[s][v] = w[v][s] += w[t][v];
        del[t] = true;
    }
    return {best, side};
}
