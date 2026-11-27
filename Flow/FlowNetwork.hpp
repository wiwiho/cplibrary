#pragma once

#include "Graph/Graph.hpp"

// Dinic, MCMF and the like: g[u] holds edges {to, rev, cap, flow, ...}, pos[id] = (u, index in g[u])
template<typename F>
concept FlowNetwork = requires(const F &f) {
    typename F::cap_type;
    { f.g[0][0].to } -> std::convertible_to<int>;
    { f.g[0][0].cap } -> std::convertible_to<typename F::cap_type>;
    { f.g[0][0].flow } -> std::convertible_to<typename F::cap_type>;
    { f.pos[0] } -> std::convertible_to<std::pair<int, int>>;
};

// arcs with positive residual capacity, weighted by it
template<FlowNetwork F>
Graph<true, typename F::cap_type> residual_graph(const F &f) {
    Graph<true, typename F::cap_type> res(std::ssize(f.g));
    for (int u = 0; u < std::ssize(f.g); u++)
        for (auto &e : f.g[u])
            if (e.flow < e.cap) res.add_edge(u, e.to, e.cap - e.flow);
    return res;
}
// an arc for each edge with nonzero flow, in the direction of the flow, weighted by it
template<FlowNetwork F>
Graph<true, typename F::cap_type> flow_graph(const F &f) {
    Graph<true, typename F::cap_type> res(std::ssize(f.g));
    for (auto [u, i] : f.pos) {
        auto &e = f.g[u][i];
        if (e.flow > 0) res.add_edge(u, e.to, e.flow);
        else if (e.flow < 0) res.add_edge(e.to, u, -e.flow);
    }
    return res;
}
// vertices reachable from s in the residual network, the s side of a min cut after a max flow
template<FlowNetwork F>
std::vector<bool> min_cut(const F &f, int s) {
    std::vector<bool> vis(std::ssize(f.g));
    std::vector<int> q{s};
    vis[s] = true;
    for (int i = 0; i < std::ssize(q); i++)
        for (auto &e : f.g[q[i]])
            if (e.flow < e.cap && !vis[e.to]) vis[e.to] = true, q.push_back(e.to);
    return vis;
}
