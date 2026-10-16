#pragma once

#include "Graph.hpp"
#include "SSSP.hpp"

template<typename T, bool D, typename EW, typename VW>
requires std::convertible_to<EW, T>
ShortestPathTree<T> dijkstra(const Graph<D, EW, VW> &g, int s) {
    ShortestPathTree<T> sssp(g.n());
    std::priority_queue<std::pair<T, int>, std::vector<std::pair<T, int>>, std::greater<>> pq;
    auto relax = [&](int u, T w, int f, int fedge) {
        if (sssp.relax(u, w, f, fedge))
            pq.emplace(w, u);
    };
    relax(s, 0, s, -1);
    while (!pq.empty()) {
        auto [d, now] = pq.top();
        pq.pop();
        if (d != sssp.dis[now]) continue;
        sssp.reachable[now] = true;
        for (auto [to, eid] : g[now])
            relax(to, d + g.edges[eid].weight, now, eid);
    }
    return sssp;
}
