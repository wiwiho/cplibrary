#pragma once

#include "Graph.hpp"

// nl left and nr right vertices, both 0-indexed; edges go between the two sides
struct BipartiteGraph {
    int nl, nr;
    // g[l]: (r, eid)
    std::vector<std::vector<std::pair<int, int>>> g;
    // edges[eid] = (l, r)
    std::vector<std::pair<int, int>> edges;

    BipartiteGraph(int _nl, int _nr): nl(_nl), nr(_nr), g(nl) {}
    int m() const { return std::ssize(edges); }
    // returns the edge id
    int add_edge(int l, int r) {
        g[l].emplace_back(r, m());
        edges.emplace_back(l, r);
        return m() - 1;
    }

    // right vertex r becomes nl + r, edge ids are kept
    Graph<false> to_graph() const {
        Graph<false> res(nl + nr);
        for (auto [l, r] : edges) res.add_edge(l, nl + r);
        return res;
    }
    // vertex v of the original graph becomes index[v] on the right if right[v], on the left otherwise
    struct Bipartition;
    // by 2-coloring, nullopt if g is not bipartite; edge ids are kept
    template<typename EW>
    static std::optional<Bipartition> from_graph(const Graph<false, EW> &g);
};

struct BipartiteGraph::Bipartition {
    BipartiteGraph g;
    std::vector<bool> right;
    std::vector<int> index;
};

template<typename EW>
std::optional<BipartiteGraph::Bipartition> BipartiteGraph::from_graph(const Graph<false, EW> &g) {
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
    BipartiteGraph res(cnt[0], cnt[1]);
    for (auto &e : g.edges) {
        int u = e.from, v = e.to;
        if (right[u]) std::swap(u, v);
        res.add_edge(index[u], index[v]);
    }
    return Bipartition{std::move(res), std::move(right), std::move(index)};
}
