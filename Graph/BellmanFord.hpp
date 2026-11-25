#pragma once

#include "Graph.hpp"
#include "ShortestPaths.hpp"

// negative weights allowed, an undirected negative edge is a negative cycle, O(nm)
template<typename T, bool D, typename EW, typename VW>
requires std::convertible_to<EW, T>
ShortestPaths<T> bellman_ford(const Graph<D, EW, VW> &g, int s) {
    int n = g.n();
    ShortestPaths<T> sp(n);
    sp.relax(s, T(0), -1, -1);
    auto weight = [&](int eid) { return T(g.edges[eid].weight); };
    bool changed = true;
    for (int round = 0; round < n - 1 && changed; round++) {
        changed = false;
        for (int v = 0; v < n; v++)
            if (sp.reachable[v])
                for (auto [u, eid] : g[v])
                    changed |= sp.relax(u, sp.dis[v] + weight(eid), v, eid);
    }
    if (!changed) return sp;
    // an edge that can still be relaxed ends at a vertex affected by a negative cycle
    std::vector<int> q;
    for (int v = 0; v < n; v++)
        if (sp.reachable[v])
            for (auto [u, eid] : g[v])
                if (!sp.neg_inf[u] && sp.dis[v] + weight(eid) < sp.dis[u])
                    sp.neg_inf[u] = true, q.push_back(u);
    for (int i = 0; i < std::ssize(q); i++)
        for (auto [u, eid] : g[q[i]])
            if (!sp.neg_inf[u]) sp.neg_inf[u] = true, q.push_back(u);
    for (int v = 0; v < n; v++)
        if (sp.neg_inf[v]) sp.parent[v] = sp.parent_edge[v] = -1;
    return sp;
}
