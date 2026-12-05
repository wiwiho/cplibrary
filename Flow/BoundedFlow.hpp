#pragma once

#include "FlowNetwork.hpp"

// cost_type of F, or std::monostate if F has no costs
template<typename F>
struct FlowCost { using type = std::monostate; };
template<typename F> requires requires { typename F::cost_type; }
struct FlowCost<F> { using type = typename F::cost_type; };

// flow with lower bounds on top of F = Dinic<Cap> or MCMF<Cap, Cost>, with the same vertices
// the lower bound is stored in the flow of the edge, so f.flow(id), flow_graph(f) and
// residual_graph(f) show the actual flow; f has two extra vertices n, n + 1 for internal use
// with MCMF every result is of minimum cost, and cost is the total cost of the current flow
template<FlowNetwork F>
struct BoundedFlow {
    using Cap = typename F::cap_type;
    static constexpr bool has_cost = requires { typename F::cost_type; };
    using Cost = typename FlowCost<F>::type;
    int n;
    F f;
    std::vector<Cap> excess;
    [[no_unique_address]] Cost cost{};

    template<typename... Args>
    explicit BoundedFlow(int _n, Args... args): n(_n), f(n + 2, args...), excess(n) {}

    // cost is passed only with MCMF; returns the edge id
    int add_edge(int u, int v, Cap lo, Cap hi, auto... c) {
        assert(lo <= hi);
        int id = f.add_edge(u, v, hi, c...);
        f.edge(id).flow = lo;
        excess[u] -= lo, excess[v] += lo;
        if constexpr (has_cost) cost += Cost(lo) * Cost(c...);
        return id;
    }

    // whether a circulation exists, then f holds one; f is unspecified otherwise
    bool feasible() {
        int vs = n, vt = n + 1, added = 0;
        Cap need = 0;
        for (int v = 0; v < n; v++) {
            if (excess[v] > 0) add_free_edge(vs, v, excess[v]), need += excess[v], added++;
            else if (excess[v] < 0) add_free_edge(v, vt, -excess[v]), added++;
        }
        bool ok = push(vs, vt) == need;
        while (added--) f.pop_edge();
        if (ok) std::ranges::fill(excess, 0);
        return ok;
    }
    // the max (or min) value >= 0 of a feasible flow from s to t, nullopt if none, then f holds it
    std::optional<Cap> max_flow(int s, int t) { return solve(s, t, true); }
    std::optional<Cap> min_flow(int s, int t) { return solve(s, t, false); }

private:
    int add_free_edge(int u, int v, Cap cap, Cost c = {}) {
        if constexpr (has_cost) return f.add_edge(u, v, cap, c);
        else return f.add_edge(u, v, cap);
    }
    Cap push(int s, int t, Cap limit = std::numeric_limits<Cap>::max()) {
        if constexpr (has_cost) {
            auto [fl, c] = f.min_cost_flow(s, t, limit);
            cost += c;
            return fl;
        } else return f.max_flow(s, t, limit);
    }
    std::optional<Cap> solve(int s, int t, bool maximize) {
        // with costs, t -> s costs more than any path so that it closes no negative cycle
        Cost big{};
        if constexpr (has_cost) {
            big = 1;
            for (auto [u, i] : f.pos) big += f.g[u][i].cost < 0 ? -f.g[u][i].cost : f.g[u][i].cost;
        }
        int id = add_free_edge(t, s, F::INF, big);
        if (!feasible()) return f.pop_edge(), std::nullopt;
        Cap x = f.flow(id);
        f.pop_edge();
        if constexpr (has_cost) cost -= Cost(x) * big;
        return maximize ? x + push(s, t) : x - push(t, s, x);
    }
};
