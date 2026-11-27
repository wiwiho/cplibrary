---
title: Flow Network Helpers
documentation_of: ../../Flow/FlowNetwork.hpp
---

Functions shared by `Dinic`, `MCMF`, `MinCostCirculation`, and `BoundedFlow::f`. They all store edges as `g[u]` holding `{to, rev, cap, flow, ...}` with a reverse edge for each, and `pos[id]` = `(u, index in g[u])` for the edge with id `id`.

```cpp
template<FlowNetwork F> Graph<true, typename F::cap_type> residual_graph(const F &f);
template<FlowNetwork F> Graph<true, typename F::cap_type> flow_graph(const F &f);
template<FlowNetwork F> std::vector<bool> min_cut(const F &f, int s);
```

* `residual_graph`: an arc for every (forward or reverse) edge with positive residual capacity, weighted by it.
* `flow_graph`: one arc for each edge with nonzero flow, in the direction of the flow, weighted by it.
* `min_cut`: the vertices reachable from $s$ in the residual network. After a max flow from $s$ to $t$, this is the $s$ side of a minimum cut.

## Examples

### Example: edges that are in every minimum cut

After a max flow, a saturated edge $u \to v$ is in every minimum cut iff $u$ is reachable from $s$ and $t$ is reachable from $v$ in the residual network; it is in some minimum cut iff $u$ and $v$ are in different SCCs of the residual network.

```cpp
Dinic<int> d(4);
std::vector<int> id{d.add_edge(0, 1, 1), d.add_edge(1, 3, 2), d.add_edge(0, 2, 2), d.add_edge(2, 3, 1)};
d.max_flow(0, 3);
auto rg = residual_graph(d);
SCC scc = tarjan_SCC(rg);
auto from_s = min_cut(d, 0);
auto to_t = bfs(rg.reversed(), 3);
for (int i : id) {
    auto [u, j] = d.pos[i];
    int v = d.g[u][j].to;
    bool saturated = d.flow(i) == d.g[u][j].cap;
    bool in_some = saturated && scc[u] != scc[v];
    bool in_every = saturated && from_s[u] && to_t.reachable[v];
}
```

### Example: decomposing a flow into paths

```cpp
Dinic<int> d(3);
d.add_edge(0, 1, 2), d.add_edge(1, 2, 2);
d.max_flow(0, 2);
auto fg = flow_graph(d);
std::vector<int> rest(fg.m());
for (int e = 0; e < fg.m(); e++) rest[e] = fg.edges[e].weight;
std::vector<int> it(fg.n());
std::vector<std::vector<int>> paths; // each carries one unit
auto walk = [&](int v, auto &path) {
    path.push_back(v);
    while (v != 2) {
        while (rest[fg[v][it[v]].second] == 0) it[v]++;
        auto [to, e] = fg[v][it[v]];
        rest[e]--, v = to, path.push_back(v);
    }
};
for (int k = 0; k < 2; k++) walk(0, paths.emplace_back());
```
