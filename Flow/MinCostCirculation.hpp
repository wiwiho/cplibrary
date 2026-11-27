#pragma once

#include "FlowNetwork.hpp"

// min cost circulation by capacity scaling, negative cycles allowed, O(V E^2 log C)
template<std::integral Cap, typename Cost>
struct MinCostCirculation {
    using cap_type = Cap;
    using cost_type = Cost;
    struct Edge { int to, rev; Cap cap, flow; Cost cost; };
    int n;
    std::vector<std::vector<Edge>> g;
    std::vector<std::pair<int, int>> pos;
    std::vector<Cap> full; // capacities, cap of the edges is built up bit by bit in solve

    explicit MinCostCirculation(int _n): n(_n), g(n), dis(n), prev(n), vis(n) {}

    // returns the edge id
    int add_edge(int u, int v, Cap cap, Cost cost) {
        pos.emplace_back(u, std::ssize(g[u]));
        g[u].push_back({v, int(std::ssize(g[v])) + (u == v), 0, 0, cost});
        g[v].push_back({u, int(std::ssize(g[u])) - 1, 0, 0, -cost});
        full.push_back(cap);
        return std::ssize(pos) - 1;
    }
    Edge &edge(int id) { return g[pos[id].first][pos[id].second]; }
    const Edge &edge(int id) const { return g[pos[id].first][pos[id].second]; }
    Cap flow(int id) const { return edge(id).flow; }

    // call once, returns the min cost and the circulation is given by flow(id)
    Cost solve() {
        Cap mx = 0;
        for (Cap c : full) mx = std::max(mx, c);
        for (int b = std::bit_width(std::make_unsigned_t<Cap>(mx)) - 1; b >= 0; b--) {
            for (auto &v : g)
                for (auto &e : v) e.cap *= 2, e.flow *= 2;
            for (int id = 0; id < std::ssize(pos); id++)
                if (full[id] >> b & 1) add_one(id);
        }
        Cost res = 0;
        for (int id = 0; id < std::ssize(pos); id++) res += Cost(flow(id)) * edge(id).cost;
        return res;
    }
    // p with cost + p[u] - p[v] >= 0 on every residual arc u -> v, i.e. dual of the optimum, after solve
    std::vector<Cost> potential() {
        std::vector<int> all(n);
        std::iota(all.begin(), all.end(), 0);
        spfa(all);
        return dis;
    }

private:
    std::vector<Cost> dis;
    // prev[v]: index in g[v] of the reverse of the edge used to reach v
    std::vector<int> prev;
    std::vector<bool> vis;

    // increases the capacity of edge id by one, cancelling the negative cycle it may create
    void add_one(int id) {
        auto [u, i] = pos[id];
        Edge &e = g[u][i];
        if (e.flow < e.cap) return void(e.cap++);
        spfa({e.to});
        if (vis[u] && dis[u] + e.cost < 0) {
            e.flow++, g[e.to][e.rev].flow--;
            for (int v = u; v != e.to; v = g[v][prev[v]].to) {
                auto &r = g[v][prev[v]];
                g[r.to][r.rev].flow++, r.flow--;
            }
        }
        e.cap++;
    }
    // shortest distances on the residual network, which has no negative cycles
    void spfa(const std::vector<int> &src) {
        std::ranges::fill(vis, false);
        std::vector<bool> inq(n);
        std::deque<int> q;
        for (int v : src) dis[v] = 0, vis[v] = inq[v] = true, q.push_back(v);
        while (!q.empty()) {
            int u = q.front();
            q.pop_front(), inq[u] = false;
            for (auto &e : g[u]) {
                if (e.flow == e.cap) continue;
                Cost nd = dis[u] + e.cost;
                if (vis[e.to] && !(nd < dis[e.to])) continue;
                vis[e.to] = true, dis[e.to] = nd, prev[e.to] = e.rev;
                if (!inq[e.to]) inq[e.to] = true, q.push_back(e.to);
            }
        }
    }
};
