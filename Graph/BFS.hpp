#pragma once

#include "Graph.hpp"
#include "ShortestPaths.hpp"

// unweighted, O(n + m)
template<bool D, typename EW, typename VW>
ShortestPaths<int> bfs(const Graph<D, EW, VW> &g, int s) {
    ShortestPaths<int> sp(g.n());
    std::vector<int> q{s};
    sp.relax(s, 0, -1, -1);
    for (int i = 0; i < std::ssize(q); i++) {
        int v = q[i];
        for (auto [u, eid] : g[v])
            if (!sp.reachable[u]) sp.relax(u, sp.dis[v] + 1, v, eid), q.push_back(u);
    }
    return sp;
}
// parent_edge is -1
inline ShortestPaths<int> bfs(const std::vector<std::vector<int>> &g, int s) {
    ShortestPaths<int> sp(std::ssize(g));
    std::vector<int> q{s};
    sp.relax(s, 0, -1, -1);
    for (int i = 0; i < std::ssize(q); i++) {
        int v = q[i];
        for (int u : g[v])
            if (!sp.reachable[u]) sp.relax(u, sp.dis[v] + 1, v, -1), q.push_back(u);
    }
    return sp;
}

// weights must be 0 or 1, O(n + m)
template<typename T = int, bool D, typename EW, typename VW>
requires std::convertible_to<EW, T>
ShortestPaths<T> zero_one_bfs(const Graph<D, EW, VW> &g, int s) {
    ShortestPaths<T> sp(g.n());
    std::deque<std::pair<T, int>> dq;
    sp.relax(s, T(0), -1, -1);
    dq.emplace_back(T(0), s);
    while (!dq.empty()) {
        auto [d, v] = dq.front();
        dq.pop_front();
        if (d != sp.dis[v]) continue;
        for (auto [u, eid] : g[v]) {
            T w(g.edges[eid].weight);
            assert(w == T(0) || w == T(1));
            if (!sp.relax(u, d + w, v, eid)) continue;
            if (w == T(0)) dq.emplace_front(sp.dis[u], u);
            else dq.emplace_back(sp.dis[u], u);
        }
    }
    return sp;
}
