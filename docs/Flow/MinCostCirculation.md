---
title: Min Cost Circulation
documentation_of: ../../Flow/MinCostCirculation.hpp
---

Minimum cost circulation by capacity scaling. Unlike [MCMF](MCMF.hpp), it allows negative cycles.

::::struct{name="MinCostCirculation<Cap, Cost>"}

```cpp
template<std::integral Cap, typename Cost>
struct MinCostCirculation;
```

Vertices are $0, \dots, n - 1$. A circulation is a flow without source and sink: at every vertex, as much flows in as out. Add the edges, call `solve` once, and then read the result.

- `typename Cap`: the type of capacities and flows, an integer type.
- `typename Cost`: the type of costs. The total cost must fit in it.
- `int n`: the number of vertices.
- `std::vector<Cap> full`: the capacity of each edge, by id.
- `std::vector<std::vector<Edge>> g`: the edges from each vertex, including the reverse ones. An `Edge` is `{to, rev, cap, flow, cost}`, see [FlowNetwork](FlowNetwork.hpp).
- `std::vector<std::pair<int, int>> pos`: the edge with id `id` is `g[u][i]`, where `(u, i) = pos[id]`.

> [!NOTE]
> `cap` of an edge is $0$ until `solve`, which builds it up bit by bit. Before that, read the capacity from `full`.

:::function[$O(n)$]{name="MinCostCirculation" pattern="explicit MinCostCirculation\("}

```cpp
explicit MinCostCirculation(int n);
```

A network with $n$ vertices and no edges.
:::

:::function[$O(1)$]{name="add_edge"}

```cpp
int add_edge(int u, int v, Cap cap, Cost cost);
```

Adds an edge $u \to v$ and returns its id. Ids are $0, 1, 2, \dots$ in the order of the calls. Only before `solve`.

- `cap`: the capacity.
- `cost`: the cost of each unit of flow, possibly negative.
:::

:::function[$O(V E^2 \log C)$]{name="solve"}

```cpp
Cost solve();
```

Finds a circulation of minimum cost and returns its cost, which is at most $0$ since the empty circulation costs $0$. $C$ is the maximum capacity. It is much faster than the bound in practice.

> [!WARNING]
> Call it only once.

:::

:::function[$O(1)$]{name="flow, edge"}

```cpp
Cap flow(int id) const;
Edge &edge(int id);
const Edge &edge(int id) const;
```

The flow on an edge in the circulation found by `solve`, and the edge itself.
:::

:::function[$O(VE)$]{name="potential"}

```cpp
std::vector<Cost> potential();
```

After `solve`: potentials $p$ with $\text{cost} + p_u - p_v \ge 0$ on every residual arc $u \to v$, i.e. an optimal solution of the dual problem.
:::

::::

## Examples

### Example: min cost flow with negative cycles

Force as much flow as possible from $s$ to $t$ with an edge $t \to s$ of a very negative cost; `big` must exceed the cost of any path.

```cpp
int n = 4, s = 0, t = 3;
std::vector<std::tuple<int, int, int, long long>> es{ {0, 1, 2, 1}, {1, 2, 2, -3}, {2, 1, 1, 1}, {2, 3, 1, 2} };
MinCostCirculation<int, long long> mc(n);
long long big = 1;
for (auto [u, v, cap, cost] : es) mc.add_edge(u, v, cap, cost), big += std::abs(cost);
int back = mc.add_edge(t, s, 1 << 20, -big);
long long cost = mc.solve();
int flow = mc.flow(back);
cost += big * flow; // the min cost among max flows
```
