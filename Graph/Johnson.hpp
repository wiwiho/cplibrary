#pragma once

#include "Graph.hpp"
#include "Dijkstra.hpp"

// all-pairs shortest paths with negative weights, O(nm log m)
// f(s, sp) is called for each source s in increasing order, parent_edge refers to the edges of g
// returns false (before any call) if there is a negative cycle
template<typename T, bool D, typename EW, typename VW, std::invocable<int, const ShortestPaths<T> &> F>
requires std::convertible_to<EW, T>
bool johnson(const Graph<D, EW, VW> &g, F f) {
    int n = g.n();
    // potential: bellman-ford from a virtual source with 0-weight edges to every vertex
    std::vector<T> h(n, T(0));
    for (int round = 0; ; round++) {
        bool changed = false;
        for (int v = 0; v < n; v++)
            for (auto [u, eid] : g[v])
                if (T w(g.edges[eid].weight); h[v] + w < h[u]) h[u] = h[v] + w, changed = true;
        if (!changed) break;
        if (round == n) return false;
    }
    // for undirected graphs h is all 0 here, since a negative edge is a negative cycle
    Graph<D, T> rg(n);
    for (auto &e : g.edges) rg.add_edge(e.from, e.to, T(e.weight) + h[e.from] - h[e.to]);
    for (int s = 0; s < n; s++) {
        auto sp = dijkstra<T>(rg, s);
        for (int v = 0; v < n; v++)
            if (sp.reachable[v]) sp.dis[v] = sp.dis[v] - h[s] + h[v];
        f(s, sp);
    }
    return true;
}

// dis[s][v], inf if unreachable, nullopt if there is a negative cycle
template<typename T, bool D, typename EW, typename VW>
requires std::convertible_to<EW, T>
std::optional<std::vector<std::vector<T>>> johnson_dist(const Graph<D, EW, VW> &g, T inf) {
    std::vector<std::vector<T>> res(g.n(), std::vector<T>(g.n(), inf));
    bool ok = johnson<T>(g, [&](int s, const ShortestPaths<T> &sp) {
        for (int v = 0; v < g.n(); v++)
            if (sp.reachable[v]) res[s][v] = sp.dis[v];
    });
    if (!ok) return std::nullopt;
    return res;
}
