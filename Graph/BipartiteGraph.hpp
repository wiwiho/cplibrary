#pragma once

#include "Graph.hpp"

// nl left and nr right vertices, both 0-indexed; edges go between the two sides
template<typename EdgeWeight = void>
struct BipartiteGraph {
    static constexpr bool has_edge_weight = !std::is_void_v<EdgeWeight>;
    using Edge = GraphEdge<EdgeWeight>;
    int nl, nr;
    // g[l]: (r, eid)
    std::vector<std::vector<std::pair<int, int>>> g;
    // edges[eid]: from is the left vertex and to the right one
    std::vector<Edge> edges;

    BipartiteGraph(int _nl, int _nr): nl(_nl), nr(_nr), g(nl) {}
    int m() const { return std::ssize(edges); }
    // returns the edge id
    int add_edge(int l, int r) {
        g[l].emplace_back(r, m());
        edges.emplace_back(l, r);
        return m() - 1;
    }
    int add_edge(int l, int r, const auto &w) requires (has_edge_weight) {
        g[l].emplace_back(r, m());
        edges.emplace_back(l, r, w);
        return m() - 1;
    }

    // right vertex r becomes nl + r, edge ids are kept
    Graph<false, EdgeWeight> to_graph() const {
        Graph<false, EdgeWeight> res(nl + nr);
        for (auto e : edges) e.to += nl, res.add_edge(e);
        return res;
    }
};

// vertex v of the original graph becomes index[v] on the right if right[v], on the left otherwise
template<typename EW>
struct Bipartition {
    BipartiteGraph<EW> g;
    std::vector<bool> right;
    std::vector<int> index;
};

// by 2-coloring, nullopt if g is not bipartite; edge ids and weights are kept
template<typename EW>
std::optional<Bipartition<EW>> bipartition(const Graph<false, EW> &g) {
    int n = g.n();
    std::vector<int> color(n, -1);
    for (int s = 0; s < n; s++) {
        if (color[s] != -1) continue;
        std::vector<int> q{s};
        color[s] = 0;
        for (int i = 0; i < std::ssize(q); i++)
            for (auto [u, eid] : g[q[i]]) {
                if (color[u] == color[q[i]]) return std::nullopt;
                if (color[u] == -1) color[u] = !color[q[i]], q.push_back(u);
            }
    }
    std::vector<bool> right(n);
    std::vector<int> index(n), cnt(2);
    for (int v = 0; v < n; v++) right[v] = color[v], index[v] = cnt[color[v]]++;
    BipartiteGraph<EW> res(cnt[0], cnt[1]);
    for (auto e : g.edges) {
        if (right[e.from]) std::swap(e.from, e.to);
        e.from = index[e.from], e.to = index[e.to];
        res.g[e.from].emplace_back(e.to, res.m());
        res.edges.push_back(e);
    }
    return Bipartition<EW>{std::move(res), std::move(right), std::move(index)};
}
