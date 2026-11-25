#pragma once

#include "Graph.hpp"
#include "ShortestPaths.hpp"

// weights must be non-negative, O(m log m)
template<typename T, bool D, typename EW, typename VW>
requires std::convertible_to<EW, T>
ShortestPaths<T> dijkstra(const Graph<D, EW, VW> &g, int s) {
    ShortestPaths<T> sp(g.n());
    std::priority_queue<std::pair<T, int>, std::vector<std::pair<T, int>>, std::greater<>> pq;
    sp.relax(s, T(0), -1, -1);
    pq.emplace(T(0), s);
    while (!pq.empty()) {
        auto [d, v] = pq.top();
        pq.pop();
        if (d != sp.dis[v]) continue;
        for (auto [u, eid] : g[v])
            if (sp.relax(u, d + T(g.edges[eid].weight), v, eid)) pq.emplace(sp.dis[u], u);
    }
    return sp;
}
