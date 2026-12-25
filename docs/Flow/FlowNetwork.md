---
title: Flow Network Helpers
documentation_of: ../../Flow/FlowNetwork.hpp
---

The common interface of the flow structures, [Dinic](Dinic.hpp), [MCMF](MCMF.hpp) and [MinCostCirculation](MinCostCirculation.hpp), and functions that read the residual network, the flow, or a minimum cut from any of them. For [BoundedFlow](BoundedFlow.hpp), pass its member `f`.

:::concept{name="FlowNetwork"}
A structure that stores a flow network as adjacency lists, where every edge has a reverse edge.

::source

- `typename cap_type`: the type of capacities and flows.
- `g[u]`: the edges from `u`, both the added ones and the reverse ones, as structs with at least `to`, `cap` and `flow`. The structures of this library also have `rev`: the reverse of `e` is `g[e.to][e.rev]`.
- `pos[id]`: the pair `(u, i)` such that the edge with id `id` is `g[u][i]`. Ids are given in the order of `add_edge`, from $0$.

The flow of a reverse edge is the negative of the flow of the edge, and the residual capacity of either is `cap - flow`.
:::

:::function[$O(V + E)$]{name="residual_graph"}

```cpp
template<FlowNetwork F>
Graph<true, typename F::cap_type> residual_graph(const F &f);
```

The residual network as a [Graph](Graph/Graph.hpp): an arc for every edge, added or reverse, with positive residual capacity, weighted by it.

> [!NOTE]
> The edge ids of the result are not the ids of `f`.

:::

:::function[$O(V + E)$]{name="flow_graph"}

```cpp
template<FlowNetwork F>
Graph<true, typename F::cap_type> flow_graph(const F &f);
```

One arc for each added edge with nonzero flow, in the direction of the flow, weighted by its amount.

> [!NOTE]
> Edges without flow are skipped, so the edge ids of the result are not the ids of `f`.

:::

:::function[$O(V + E)$]{name="min_cut"}

```cpp
template<FlowNetwork F>
std::vector<bool> min_cut(const F &f, int s);
```

Whether each vertex is reachable from $s$ in the residual network. After a maximum flow from $s$ to $t$, these vertices are the $s$ side of a minimum cut, and the smallest such side.

> [!WARNING]
> It does not compute a flow. If the flow is not maximum, e.g. because it was stopped by `limit`, the result is not a minimum cut.

:::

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
    path.emplace_back(v);
    while (v != 2) {
        while (rest[fg[v][it[v]].second] == 0) it[v]++;
        auto [to, e] = fg[v][it[v]];
        rest[e]--, v = to, path.emplace_back(v);
    }
};
for (int k = 0; k < 2; k++) walk(0, paths.emplace_back());
```
