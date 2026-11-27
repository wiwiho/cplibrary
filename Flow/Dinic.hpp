#pragma once

#include "FlowNetwork.hpp"

// O(V^2 E), unit capacities: O(min(V^{2/3}, E^{1/2}) E), bipartite matching: O(sqrt(V) E)
// edges can be added after max_flow, and calling it again continues from the current flow
template<typename Cap>
struct Dinic {
    using cap_type = Cap;
    // for modeling, so that a few INF edges can be added together
    static constexpr Cap INF = std::numeric_limits<Cap>::max() / 4;
    struct Edge { int to, rev; Cap cap, flow; };
    int n;
    std::vector<std::vector<Edge>> g;
    std::vector<std::pair<int, int>> pos;
    std::vector<int> dis, it;

    explicit Dinic(int _n): n(_n), g(n) {}

    // rcap is the capacity of v -> u, e.g. cap for undirected edges; returns the edge id
    int add_edge(int u, int v, Cap cap, Cap rcap = 0) {
        pos.emplace_back(u, std::ssize(g[u]));
        g[u].push_back({v, int(std::ssize(g[v])) + (u == v), cap, 0});
        g[v].push_back({u, int(std::ssize(g[u])) - 1, rcap, 0});
        return std::ssize(pos) - 1;
    }
    // removes the last added edge, its flow is not undone
    void pop_edge() {
        auto [u, i] = pos.back();
        g[g[u][i].to].pop_back(), g[u].pop_back(), pos.pop_back();
    }
    Edge &edge(int id) { return g[pos[id].first][pos[id].second]; }
    const Edge &edge(int id) const { return g[pos[id].first][pos[id].second]; }
    // negative if it flows from v to u
    Cap flow(int id) const { return edge(id).flow; }
    void reset() {
        for (auto &v : g)
            for (auto &e : v) e.flow = 0;
    }

    // the additional flow from s to t, at most limit
    Cap max_flow(int s, int t, Cap limit = std::numeric_limits<Cap>::max()) {
        assert(s != t);
        Cap res = 0;
        while (res < limit && bfs(s, t)) {
            it.assign(n, 0);
            while (res < limit) {
                Cap df = dfs(t, s, limit - res);
                if (df == 0) break;
                res += df;
            }
        }
        return res;
    }

private:
    bool bfs(int s, int t) {
        dis.assign(n, -1);
        std::vector<int> q{s};
        dis[s] = 0;
        for (int i = 0; i < std::ssize(q) && dis[t] == -1; i++)
            for (auto &e : g[q[i]])
                if (dis[e.to] == -1 && e.flow < e.cap) dis[e.to] = dis[q[i]] + 1, q.push_back(e.to);
        return dis[t] != -1;
    }
    // from t back to s along edges whose reverse has residual capacity
    Cap dfs(int v, int s, Cap up) {
        if (v == s) return up;
        Cap res = 0;
        for (int &i = it[v]; i < std::ssize(g[v]); i++) {
            Edge &e = g[v][i];
            Edge &r = g[e.to][e.rev];
            if (dis[e.to] == -1 || dis[v] <= dis[e.to] || r.flow == r.cap) continue;
            Cap df = dfs(e.to, s, std::min(up - res, r.cap - r.flow));
            if (df == 0) continue;
            r.flow += df, e.flow -= df, res += df;
            if (res == up) return res;
        }
        dis[v] = -1;
        return res;
    }
};
