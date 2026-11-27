#pragma once

#include "Basic/Type.hpp"

template<typename EdgeWeight = void>
struct GraphEdge {
    static constexpr bool has_edge_weight = !std::is_void_v<EdgeWeight>;
    int from, to;
    [[no_unique_address]] std::conditional_t<has_edge_weight, EdgeWeight, Empty> weight;
    GraphEdge() {}
    GraphEdge(int u, int v): from(u), to(v) {}
    GraphEdge(int u, int v, const auto &w) requires has_edge_weight : from(u), to(v), weight(w) {}
    GraphEdge reversed() const {
        GraphEdge res = *this;
        std::swap(res.from, res.to);
        return res;
    }
    template<std::size_t I>
    decltype(auto) get() const {
        if constexpr (I == 0) return from;
        else if constexpr (I == 1) return to;
        else return weight;
    }
    friend std::ostream &operator<<(std::ostream &o, const GraphEdge &e) {
        if constexpr (has_edge_weight) return o << '(' << e.from << ',' << e.to << ',' << e.weight << ')';
        else return o << '(' << e.from << ',' << e.to << ')';
    }
};

namespace std { // for structured binding only
    template<typename EW>
    struct tuple_size<GraphEdge<EW>> 
        : integral_constant<size_t, GraphEdge<EW>::has_edge_weight ? 3 : 2> {};

    template<size_t I, typename EW>
    struct tuple_element<I, GraphEdge<EW>> {
        using type = conditional_t<I == 2, EW, int>;
    };
}

template<bool directed = true, typename EdgeWeight = void>
struct Graph {
    static constexpr bool has_edge_weight = !std::is_void_v<EdgeWeight>;
    using Edge = GraphEdge<EdgeWeight>;

    std::vector<std::vector<std::pair<int, int>>> g;
    std::vector<Edge> edges;
    Graph(int _n = 0): g(_n) {}
    int n() const { return g.size(); }
    int m() const { return edges.size(); }
    int opposite(int u, int eid) const { return edges[eid].from ^ edges[eid].to ^ u; }

    const Edge &get_edge(int eid) const { return edges[eid]; }

    // returns the edge id
    int add_edge(int from, int to) {
        g[from].emplace_back(to, edges.size());
        if constexpr (!directed) g[to].emplace_back(from, edges.size());
        edges.emplace_back(from, to);
        return m() - 1;
    }
    int add_edge(int from, int to, const auto &w) requires (has_edge_weight) {
        g[from].emplace_back(to, edges.size());
        if constexpr (!directed) g[to].emplace_back(from, edges.size());
        edges.emplace_back(from, to, w);
        return m() - 1;
    }
    int add_edge(const Edge &e) {
        if constexpr (has_edge_weight) return add_edge(e.from, e.to, e.weight);
        else return add_edge(e.from, e.to);
    }
    void pop_edge() {
        g[edges.back().from].pop_back();
        if constexpr (!directed) g[edges.back().to].pop_back();
        edges.pop_back();
    }

    const std::vector<std::pair<int, int>> &operator[](int v) const {
        return g[v];
    }

    std::vector<int> in_degree() const {
        std::vector<int> res(n());
        for (auto &e : edges) {
            if constexpr (!directed) res[e.from]++;
            res[e.to]++;
        }
        return res;
    }
    std::vector<int> out_degree() const {
        std::vector<int> res(n());
        for (auto &e : edges) {
            if constexpr (!directed) res[e.to]++;
            res[e.from]++;
        }
        return res;
    }
    
    Graph reversed() const {
        Graph res(n());
        for (auto &e : edges)
            res.add_edge(e.reversed());
        return res;
    }

    Graph<true, EdgeWeight> oriented(const std::vector<int> &rk) const requires (!directed) {
        Graph<true, EdgeWeight> res(n());
        for (auto &e : edges)
            if (rk[e.from] < rk[e.to]) res.add_edge(e);
            else res.add_edge(e.reversed());
        return res;
    }

    Graph induced(const std::vector<int> &subset) const {
        std::vector<int> idx(n(), -1);
        for (int cnt = 0; int i : subset) idx[i] = cnt++;
        Graph res(std::ssize(subset));
        for (auto e : edges) {
            e.from = idx[e.from], e.to = idx[e.to];
            if (e.to == -1 || e.from == -1) continue;
            res.add_edge(e);
        }
        return res;
    }
};
