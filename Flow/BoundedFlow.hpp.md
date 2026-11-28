---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Basic/Type.hpp
    title: Basic/Type.hpp
  - icon: ':heavy_check_mark:'
    path: Flow/FlowNetwork.hpp
    title: Flow Network Helpers
  - icon: ':heavy_check_mark:'
    path: Graph/Graph.hpp
    title: Graph
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Flow/BoundedFlow.hpp\"\n\n#line 2 \"Flow/FlowNetwork.hpp\"\
    \n\n#line 2 \"Graph/Graph.hpp\"\n\n#line 2 \"Basic/Type.hpp\"\n\nstruct Empty\
    \ {};\n#line 4 \"Graph/Graph.hpp\"\n\ntemplate<typename EdgeWeight = void>\nstruct\
    \ GraphEdge {\n    static constexpr bool has_edge_weight = !std::is_void_v<EdgeWeight>;\n\
    \    int from, to;\n    [[no_unique_address]] std::conditional_t<has_edge_weight,\
    \ EdgeWeight, Empty> weight;\n    GraphEdge() {}\n    GraphEdge(int u, int v):\
    \ from(u), to(v) {}\n    GraphEdge(int u, int v, const auto &w) requires has_edge_weight\
    \ : from(u), to(v), weight(w) {}\n    GraphEdge reversed() const {\n        GraphEdge\
    \ res = *this;\n        std::swap(res.from, res.to);\n        return res;\n  \
    \  }\n    template<std::size_t I>\n    decltype(auto) get() const {\n        if\
    \ constexpr (I == 0) return from;\n        else if constexpr (I == 1) return to;\n\
    \        else return weight;\n    }\n    friend std::ostream &operator<<(std::ostream\
    \ &o, const GraphEdge &e) {\n        if constexpr (has_edge_weight) return o <<\
    \ '(' << e.from << ',' << e.to << ',' << e.weight << ')';\n        else return\
    \ o << '(' << e.from << ',' << e.to << ')';\n    }\n};\n\nnamespace std { // for\
    \ structured binding only\n    template<typename EW>\n    struct tuple_size<GraphEdge<EW>>\
    \ \n        : integral_constant<size_t, GraphEdge<EW>::has_edge_weight ? 3 : 2>\
    \ {};\n\n    template<size_t I, typename EW>\n    struct tuple_element<I, GraphEdge<EW>>\
    \ {\n        using type = conditional_t<I == 2, EW, int>;\n    };\n}\n\ntemplate<bool\
    \ directed = true, typename EdgeWeight = void>\nstruct Graph {\n    static constexpr\
    \ bool has_edge_weight = !std::is_void_v<EdgeWeight>;\n    using Edge = GraphEdge<EdgeWeight>;\n\
    \n    std::vector<std::vector<std::pair<int, int>>> g;\n    std::vector<Edge>\
    \ edges;\n    Graph(int _n = 0): g(_n) {}\n    int n() const { return g.size();\
    \ }\n    int m() const { return edges.size(); }\n    int opposite(int u, int eid)\
    \ const { return edges[eid].from ^ edges[eid].to ^ u; }\n\n    const Edge &get_edge(int\
    \ eid) const { return edges[eid]; }\n\n    // returns the edge id\n    int add_edge(int\
    \ from, int to) {\n        g[from].emplace_back(to, edges.size());\n        if\
    \ constexpr (!directed) g[to].emplace_back(from, edges.size());\n        edges.emplace_back(from,\
    \ to);\n        return m() - 1;\n    }\n    int add_edge(int from, int to, const\
    \ auto &w) requires (has_edge_weight) {\n        g[from].emplace_back(to, edges.size());\n\
    \        if constexpr (!directed) g[to].emplace_back(from, edges.size());\n  \
    \      edges.emplace_back(from, to, w);\n        return m() - 1;\n    }\n    int\
    \ add_edge(const Edge &e) {\n        if constexpr (has_edge_weight) return add_edge(e.from,\
    \ e.to, e.weight);\n        else return add_edge(e.from, e.to);\n    }\n    void\
    \ pop_edge() {\n        g[edges.back().from].pop_back();\n        if constexpr\
    \ (!directed) g[edges.back().to].pop_back();\n        edges.pop_back();\n    }\n\
    \n    const std::vector<std::pair<int, int>> &operator[](int v) const {\n    \
    \    return g[v];\n    }\n\n    std::vector<int> in_degree() const {\n       \
    \ std::vector<int> res(n());\n        for (auto &e : edges) {\n            if\
    \ constexpr (!directed) res[e.from]++;\n            res[e.to]++;\n        }\n\
    \        return res;\n    }\n    std::vector<int> out_degree() const {\n     \
    \   std::vector<int> res(n());\n        for (auto &e : edges) {\n            if\
    \ constexpr (!directed) res[e.to]++;\n            res[e.from]++;\n        }\n\
    \        return res;\n    }\n    \n    Graph reversed() const {\n        Graph\
    \ res(n());\n        for (auto &e : edges)\n            res.add_edge(e.reversed());\n\
    \        return res;\n    }\n\n    Graph<true, EdgeWeight> oriented(const std::vector<int>\
    \ &rk) const requires (!directed) {\n        Graph<true, EdgeWeight> res(n());\n\
    \        for (auto &e : edges)\n            if (rk[e.from] < rk[e.to]) res.add_edge(e);\n\
    \            else res.add_edge(e.reversed());\n        return res;\n    }\n\n\
    \    Graph induced(const std::vector<int> &subset) const {\n        std::vector<int>\
    \ idx(n(), -1);\n        for (int cnt = 0; int i : subset) idx[i] = cnt++;\n \
    \       Graph res(std::ssize(subset));\n        for (auto e : edges) {\n     \
    \       e.from = idx[e.from], e.to = idx[e.to];\n            if (e.to == -1 ||\
    \ e.from == -1) continue;\n            res.add_edge(e);\n        }\n        return\
    \ res;\n    }\n};\n#line 4 \"Flow/FlowNetwork.hpp\"\n\n// Dinic, MCMF and the\
    \ like: g[u] holds edges {to, rev, cap, flow, ...}, pos[id] = (u, index in g[u])\n\
    template<typename F>\nconcept FlowNetwork = requires(const F &f) {\n    typename\
    \ F::cap_type;\n    { f.g[0][0].to } -> std::convertible_to<int>;\n    { f.g[0][0].cap\
    \ } -> std::convertible_to<typename F::cap_type>;\n    { f.g[0][0].flow } -> std::convertible_to<typename\
    \ F::cap_type>;\n    { f.pos[0] } -> std::convertible_to<std::pair<int, int>>;\n\
    };\n\n// arcs with positive residual capacity, weighted by it\ntemplate<FlowNetwork\
    \ F>\nGraph<true, typename F::cap_type> residual_graph(const F &f) {\n    Graph<true,\
    \ typename F::cap_type> res(std::ssize(f.g));\n    for (int u = 0; u < std::ssize(f.g);\
    \ u++)\n        for (auto &e : f.g[u])\n            if (e.flow < e.cap) res.add_edge(u,\
    \ e.to, e.cap - e.flow);\n    return res;\n}\n// an arc for each edge with nonzero\
    \ flow, in the direction of the flow, weighted by it\ntemplate<FlowNetwork F>\n\
    Graph<true, typename F::cap_type> flow_graph(const F &f) {\n    Graph<true, typename\
    \ F::cap_type> res(std::ssize(f.g));\n    for (auto [u, i] : f.pos) {\n      \
    \  auto &e = f.g[u][i];\n        if (e.flow > 0) res.add_edge(u, e.to, e.flow);\n\
    \        else if (e.flow < 0) res.add_edge(e.to, u, -e.flow);\n    }\n    return\
    \ res;\n}\n// vertices reachable from s in the residual network, the s side of\
    \ a min cut after a max flow\ntemplate<FlowNetwork F>\nstd::vector<bool> min_cut(const\
    \ F &f, int s) {\n    std::vector<bool> vis(std::ssize(f.g));\n    std::vector<int>\
    \ q{s};\n    vis[s] = true;\n    for (int i = 0; i < std::ssize(q); i++)\n   \
    \     for (auto &e : f.g[q[i]])\n            if (e.flow < e.cap && !vis[e.to])\
    \ vis[e.to] = true, q.push_back(e.to);\n    return vis;\n}\n#line 4 \"Flow/BoundedFlow.hpp\"\
    \n\n// cost_type of F, or Empty if F has no costs\ntemplate<typename F>\nstruct\
    \ FlowCost { using type = Empty; };\ntemplate<typename F> requires requires {\
    \ typename F::cost_type; }\nstruct FlowCost<F> { using type = typename F::cost_type;\
    \ };\n\n// flow with lower bounds on top of F = Dinic<Cap> or MCMF<Cap, Cost>,\
    \ with the same vertices\n// the lower bound is stored in the flow of the edge,\
    \ so f.flow(id), flow_graph(f) and\n// residual_graph(f) show the actual flow;\
    \ f has two extra vertices n, n + 1 for internal use\n// with MCMF every result\
    \ is of minimum cost, and cost is the total cost of the current flow\ntemplate<FlowNetwork\
    \ F>\nstruct BoundedFlow {\n    using Cap = typename F::cap_type;\n    static\
    \ constexpr bool has_cost = requires { typename F::cost_type; };\n    using Cost\
    \ = typename FlowCost<F>::type;\n    int n;\n    F f;\n    std::vector<Cap> excess;\n\
    \    [[no_unique_address]] Cost cost{};\n\n    template<typename... Args>\n  \
    \  explicit BoundedFlow(int _n, Args... args): n(_n), f(n + 2, args...), excess(n)\
    \ {}\n\n    // cost is passed only with MCMF; returns the edge id\n    int add_edge(int\
    \ u, int v, Cap lo, Cap hi, auto... c) {\n        assert(lo <= hi);\n        int\
    \ id = f.add_edge(u, v, hi, c...);\n        f.edge(id).flow = lo;\n        excess[u]\
    \ -= lo, excess[v] += lo;\n        if constexpr (has_cost) cost += Cost(lo) *\
    \ Cost(c...);\n        return id;\n    }\n\n    // whether a circulation exists,\
    \ then f holds one; f is unspecified otherwise\n    bool feasible() {\n      \
    \  int vs = n, vt = n + 1, added = 0;\n        Cap need = 0;\n        for (int\
    \ v = 0; v < n; v++) {\n            if (excess[v] > 0) add_free_edge(vs, v, excess[v]),\
    \ need += excess[v], added++;\n            else if (excess[v] < 0) add_free_edge(v,\
    \ vt, -excess[v]), added++;\n        }\n        bool ok = push(vs, vt) == need;\n\
    \        while (added--) f.pop_edge();\n        if (ok) std::ranges::fill(excess,\
    \ 0);\n        return ok;\n    }\n    // the max (or min) value >= 0 of a feasible\
    \ flow from s to t, nullopt if none, then f holds it\n    std::optional<Cap> max_flow(int\
    \ s, int t) { return solve(s, t, true); }\n    std::optional<Cap> min_flow(int\
    \ s, int t) { return solve(s, t, false); }\n\nprivate:\n    int add_free_edge(int\
    \ u, int v, Cap cap, Cost c = {}) {\n        if constexpr (has_cost) return f.add_edge(u,\
    \ v, cap, c);\n        else return f.add_edge(u, v, cap);\n    }\n    Cap push(int\
    \ s, int t, Cap limit = std::numeric_limits<Cap>::max()) {\n        if constexpr\
    \ (has_cost) {\n            auto [fl, c] = f.min_cost_flow(s, t, limit);\n   \
    \         cost += c;\n            return fl;\n        } else return f.max_flow(s,\
    \ t, limit);\n    }\n    std::optional<Cap> solve(int s, int t, bool maximize)\
    \ {\n        // with costs, t -> s costs more than any path so that it closes\
    \ no negative cycle\n        Cost big{};\n        if constexpr (has_cost) {\n\
    \            big = 1;\n            for (auto [u, i] : f.pos) big += f.g[u][i].cost\
    \ < 0 ? -f.g[u][i].cost : f.g[u][i].cost;\n        }\n        int id = add_free_edge(t,\
    \ s, F::INF, big);\n        if (!feasible()) return f.pop_edge(), std::nullopt;\n\
    \        Cap x = f.flow(id);\n        f.pop_edge();\n        if constexpr (has_cost)\
    \ cost -= Cost(x) * big;\n        return maximize ? x + push(s, t) : x - push(t,\
    \ s, x);\n    }\n};\n"
  code: "#pragma once\n\n#include \"FlowNetwork.hpp\"\n\n// cost_type of F, or Empty\
    \ if F has no costs\ntemplate<typename F>\nstruct FlowCost { using type = Empty;\
    \ };\ntemplate<typename F> requires requires { typename F::cost_type; }\nstruct\
    \ FlowCost<F> { using type = typename F::cost_type; };\n\n// flow with lower bounds\
    \ on top of F = Dinic<Cap> or MCMF<Cap, Cost>, with the same vertices\n// the\
    \ lower bound is stored in the flow of the edge, so f.flow(id), flow_graph(f)\
    \ and\n// residual_graph(f) show the actual flow; f has two extra vertices n,\
    \ n + 1 for internal use\n// with MCMF every result is of minimum cost, and cost\
    \ is the total cost of the current flow\ntemplate<FlowNetwork F>\nstruct BoundedFlow\
    \ {\n    using Cap = typename F::cap_type;\n    static constexpr bool has_cost\
    \ = requires { typename F::cost_type; };\n    using Cost = typename FlowCost<F>::type;\n\
    \    int n;\n    F f;\n    std::vector<Cap> excess;\n    [[no_unique_address]]\
    \ Cost cost{};\n\n    template<typename... Args>\n    explicit BoundedFlow(int\
    \ _n, Args... args): n(_n), f(n + 2, args...), excess(n) {}\n\n    // cost is\
    \ passed only with MCMF; returns the edge id\n    int add_edge(int u, int v, Cap\
    \ lo, Cap hi, auto... c) {\n        assert(lo <= hi);\n        int id = f.add_edge(u,\
    \ v, hi, c...);\n        f.edge(id).flow = lo;\n        excess[u] -= lo, excess[v]\
    \ += lo;\n        if constexpr (has_cost) cost += Cost(lo) * Cost(c...);\n   \
    \     return id;\n    }\n\n    // whether a circulation exists, then f holds one;\
    \ f is unspecified otherwise\n    bool feasible() {\n        int vs = n, vt =\
    \ n + 1, added = 0;\n        Cap need = 0;\n        for (int v = 0; v < n; v++)\
    \ {\n            if (excess[v] > 0) add_free_edge(vs, v, excess[v]), need += excess[v],\
    \ added++;\n            else if (excess[v] < 0) add_free_edge(v, vt, -excess[v]),\
    \ added++;\n        }\n        bool ok = push(vs, vt) == need;\n        while\
    \ (added--) f.pop_edge();\n        if (ok) std::ranges::fill(excess, 0);\n   \
    \     return ok;\n    }\n    // the max (or min) value >= 0 of a feasible flow\
    \ from s to t, nullopt if none, then f holds it\n    std::optional<Cap> max_flow(int\
    \ s, int t) { return solve(s, t, true); }\n    std::optional<Cap> min_flow(int\
    \ s, int t) { return solve(s, t, false); }\n\nprivate:\n    int add_free_edge(int\
    \ u, int v, Cap cap, Cost c = {}) {\n        if constexpr (has_cost) return f.add_edge(u,\
    \ v, cap, c);\n        else return f.add_edge(u, v, cap);\n    }\n    Cap push(int\
    \ s, int t, Cap limit = std::numeric_limits<Cap>::max()) {\n        if constexpr\
    \ (has_cost) {\n            auto [fl, c] = f.min_cost_flow(s, t, limit);\n   \
    \         cost += c;\n            return fl;\n        } else return f.max_flow(s,\
    \ t, limit);\n    }\n    std::optional<Cap> solve(int s, int t, bool maximize)\
    \ {\n        // with costs, t -> s costs more than any path so that it closes\
    \ no negative cycle\n        Cost big{};\n        if constexpr (has_cost) {\n\
    \            big = 1;\n            for (auto [u, i] : f.pos) big += f.g[u][i].cost\
    \ < 0 ? -f.g[u][i].cost : f.g[u][i].cost;\n        }\n        int id = add_free_edge(t,\
    \ s, F::INF, big);\n        if (!feasible()) return f.pop_edge(), std::nullopt;\n\
    \        Cap x = f.flow(id);\n        f.pop_edge();\n        if constexpr (has_cost)\
    \ cost -= Cost(x) * big;\n        return maximize ? x + push(s, t) : x - push(t,\
    \ s, x);\n    }\n};\n"
  dependsOn:
  - Flow/FlowNetwork.hpp
  - Graph/Graph.hpp
  - Basic/Type.hpp
  isVerificationFile: false
  path: Flow/BoundedFlow.hpp
  requiredBy: []
  timestamp: '2026-11-28 01:00:25+08:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: Flow/BoundedFlow.hpp
layout: document
title: Flow with Lower Bounds
---

Flow with lower bounds on the edges, on top of `Dinic` or `MCMF`.

```cpp
template<FlowNetwork F>
struct BoundedFlow;  // F = Dinic<Cap> or MCMF<Cap, Cost>
```

* The lower bound is stored in the flow of the edge, so `f.flow(id)`, `flow_graph(f)` and `residual_graph(f)` show the actual flow.
* `f` has two extra vertices $n$ and $n + 1$ for internal use.
* With `MCMF`, every result has the minimum cost and `cost` is the total cost of the current flow, including the lower bounds.

## Members

| Member | Description |
|---|---|
| `BoundedFlow(int n, args...)` | `args` go to the constructor of `F`, e.g. `use_spfa` |
| `add_edge(u, v, lo, hi)`, `add_edge(u, v, lo, hi, cost)` | returns the edge id |
| `feasible()` | whether a circulation exists; `f` then holds one (and is unspecified otherwise) |
| `max_flow(s, t)`, `min_flow(s, t)` | the maximum or minimum value $\ge 0$ of a feasible flow from $s$ to $t$, `nullopt` if none |
| `f` | the underlying `F` |
| `cost` | with `MCMF` only |

## Examples

### Example: maximum flow with lower bounds

```cpp
BoundedFlow<Dinic<int>> bf(3);
std::vector<int> id{bf.add_edge(0, 1, 1, 3), bf.add_edge(1, 2, 2, 2), bf.add_edge(0, 2, 0, 1)};
auto res = bf.max_flow(0, 2);
if (!res) std::cout << "-1\n";
else for (int i : id) std::cout << bf.f.flow(i) << " ";
```

### Example: minimum cost of any feasible s-t flow

Close the flow with an edge $t \to s$ and ask for a circulation.

```cpp
int n = 3, s = 0, t = 2;
BoundedFlow<MCMF<int, long long>> bf(n);
bf.add_edge(0, 1, 1, 2, 3), bf.add_edge(1, 2, 0, 2, 1), bf.add_edge(0, 2, 0, 2, 5);
bf.add_edge(t, s, 0, MCMF<int, long long>::INF, 0);
if (bf.feasible()) std::cout << bf.cost << "\n";
```
