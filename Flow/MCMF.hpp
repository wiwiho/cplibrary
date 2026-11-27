#pragma once

#include "FlowNetwork.hpp"

// successive shortest paths with Dijkstra on potentials, or SPFA which is sometimes faster
// negative costs are allowed but the residual network must not have negative cycles
// edges can be added after min_cost_flow, and calling it again continues from the current flow
template<typename Cap, typename Cost>
struct MCMF {
    using cap_type = Cap;
    using cost_type = Cost;
    // for modeling, so that a few INF edges can be added together
    static constexpr Cap INF = std::numeric_limits<Cap>::max() / 4;
    struct Edge { int to, rev; Cap cap, flow; Cost cost; };
    int n;
    bool use_spfa;
    std::vector<std::vector<Edge>> g;
    std::vector<std::pair<int, int>> pos;

    explicit MCMF(int _n, bool _use_spfa = false): n(_n), use_spfa(_use_spfa), g(n), pot(n), dis(n),
            prev(n), vis(n) {}

    // returns the edge id
    int add_edge(int u, int v, Cap cap, Cost cost) {
        if (cap > 0 && cost + pot[u] - pot[v] < 0) stale = true;
        pos.emplace_back(u, std::ssize(g[u]));
        g[u].push_back({v, int(std::ssize(g[v])) + (u == v), cap, 0, cost});
        g[v].push_back({u, int(std::ssize(g[u])) - 1, 0, 0, -cost});
        return std::ssize(pos) - 1;
    }
    // removes the last added edge, its flow is not undone
    void pop_edge() {
        auto [u, i] = pos.back();
        g[g[u][i].to].pop_back(), g[u].pop_back(), pos.pop_back();
    }
    Edge &edge(int id) { return g[pos[id].first][pos[id].second]; }
    const Edge &edge(int id) const { return g[pos[id].first][pos[id].second]; }
    Cap flow(int id) const { return edge(id).flow; }

    // the additional {flow, cost} from s to t: the min cost flow of value at most limit
    // with only_negative, stops once the cheapest path costs >= 0, i.e. the min cost flow of any value
    std::pair<Cap, Cost> min_cost_flow(int s, int t, Cap limit = std::numeric_limits<Cap>::max(),
                                       bool only_negative = false) {
        assert(s != t);
        if (!use_spfa && stale) {
            std::vector<int> all(n);
            std::iota(all.begin(), all.end(), 0);
            spfa(all);
            for (int v = 0; v < n; v++) pot[v] += dis[v];
            stale = false;
        }
        Cap flow = 0;
        Cost cost = 0;
        while (flow < limit) {
            if (use_spfa) spfa({s});
            else dijkstra(s, t);
            if (!vis[t]) break;
            Cost path = dis[t] + pot[t] - pot[s];
            if (only_negative && !(path < 0)) break;
            if (!use_spfa) {
                // keeps reduced costs non-negative, see the atcoder library
                for (int v = 0; v < n; v++) pot[v] += vis[v] ? dis[v] : dis[t];
            }
            Cap df = limit - flow;
            for (int v = t; v != s; v = g[v][prev[v]].to) {
                auto &e = g[v][prev[v]];
                df = std::min(df, g[e.to][e.rev].cap - g[e.to][e.rev].flow);
            }
            for (int v = t; v != s; v = g[v][prev[v]].to) {
                auto &e = g[v][prev[v]];
                g[e.to][e.rev].flow += df, e.flow -= df;
            }
            flow += df, cost += Cost(df) * path;
        }
        return {flow, cost};
    }

private:
    std::vector<Cost> pot, dis;
    // prev[v]: index in g[v] of the reverse of the edge used to reach v
    std::vector<int> prev;
    std::vector<bool> vis;
    bool stale = false;

    Cost reduced(int u, const Edge &e) const { return e.cost + pot[u] - pot[e.to]; }
    // vis[v]: dis[v] is final (Dijkstra stops at t), the others are at least dis[t]
    void dijkstra(int s, int t) {
        std::ranges::fill(vis, false);
        std::vector<bool> seen(n);
        std::priority_queue<std::pair<Cost, int>, std::vector<std::pair<Cost, int>>, std::greater<>> pq;
        dis[s] = 0, seen[s] = true, pq.emplace(0, s);
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (vis[u]) continue;
            vis[u] = true;
            if (u == t) break;
            for (auto &e : g[u]) {
                if (e.flow == e.cap) continue;
                Cost nd = d + reduced(u, e);
                if (!seen[e.to] || nd < dis[e.to])
                    seen[e.to] = true, dis[e.to] = nd, prev[e.to] = e.rev, pq.emplace(nd, e.to);
            }
        }
    }
    // vis[v]: reachable from the sources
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
                Cost nd = dis[u] + reduced(u, e);
                if (vis[e.to] && !(nd < dis[e.to])) continue;
                vis[e.to] = true, dis[e.to] = nd, prev[e.to] = e.rev;
                if (!inq[e.to]) inq[e.to] = true, q.push_back(e.to);
            }
        }
    }
};
