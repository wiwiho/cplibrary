---
title: Min Cost Max Flow
documentation_of: ../../Flow/MCMF.hpp
---

Minimum cost flow by successive shortest paths, with Dijkstra on potentials or with SPFA. The residual network and the graph of the flow are given by the functions in [FlowNetwork](FlowNetwork.hpp).

::::struct{name="MCMF<Cap, Cost>"}

```cpp
template<typename Cap, typename Cost>
struct MCMF;
```

Vertices are $0, \dots, n - 1$. Edges can be added after `min_cost_flow`, and calling it again continues from the current flow.

> [!WARNING]
> Negative costs are allowed, but the residual network must not have negative cycles whenever `min_cost_flow` is called, also after adding edges to a network with flow. Otherwise it may not terminate. Use [MinCostCirculation](MinCostCirculation.hpp) for networks with negative cycles.

- `typename Cap`: the type of capacities and flows.
- `typename Cost`: the type of costs. The total cost must fit in it, not only the cost of an edge.
- `Cap INF`: `std::numeric_limits<Cap>::max() / 4`, for infinite capacities in models. A few of them can be added together without overflow.
- `int n`: the number of vertices.
- `bool use_spfa`: whether SPFA is used instead of Dijkstra.
- `std::vector<std::vector<Edge>> g`: the edges from each vertex, including the reverse ones. An `Edge` is `{to, rev, cap, flow, cost}`, see [FlowNetwork](FlowNetwork.hpp).
- `std::vector<std::pair<int, int>> pos`: the edge with id `id` is `g[u][i]`, where `(u, i) = pos[id]`.

:::function[$O(n)$]{name="MCMF" pattern="explicit MCMF\("}

```cpp
explicit MCMF(int n, bool use_spfa = false);
```

A network with $n$ vertices and no edges.

- `use_spfa`: finds the shortest paths with SPFA, which needs no potentials and is sometimes faster in practice, instead of Dijkstra.
:::

:::function[$O(1)$]{name="add_edge"}

```cpp
int add_edge(int u, int v, Cap cap, Cost cost);
```

Adds an edge $u \to v$ and returns its id. Ids are $0, 1, 2, \dots$ in the order of the calls.

- `cap`: the capacity.
- `cost`: the cost of each unit of flow, possibly negative.
:::

:::function[$O(K E \log V)$]{name="min_cost_flow"}

```cpp
std::pair<Cap, Cost> min_cost_flow(int s, int t, Cap limit = std::numeric_limits<Cap>::max(),
                                   bool only_negative = false);
```

Augments the current flow from $s$ to $t$ along the cheapest paths, and returns the additional `{flow, cost}`. By default this is the minimum cost among maximum flows. Requires $s \ne t$.

- `limit`: the maximum amount of flow to add. The result has the minimum cost among flows of its value, which is less than `limit` only if the network cannot carry more.
- `only_negative`: stops once the cheapest path costs $\ge 0$, i.e. finds the minimum cost among flows of any value up to `limit`.

$K$ is the number of augmenting paths, at most the amount of flow added. With SPFA, a path takes $O(VE)$ in the worst case instead of $O(E \log V)$. With Dijkstra, a call after adding an edge of negative reduced cost, e.g. the first call when there are negative costs, runs SPFA once to recompute the potentials.
:::

:::function[$O(1)$]{name="flow, edge"}

```cpp
Cap flow(int id) const;
Edge &edge(int id);
const Edge &edge(int id) const;
```

The flow on an edge, and the edge itself.

> [!WARNING]
> The reference returned by `edge` is invalidated by `add_edge`.

:::

:::function[$O(1)$]{name="pop_edge"}

```cpp
void pop_edge();
```

Removes the last added edge. Its flow is not undone, so if it has any, the rest is no longer a flow between the same vertices.
:::

::::

## Examples

### Example: min cost flow of a fixed value

```cpp
int n = 4, k = 2;
MCMF<int, long long> f(n);
f.add_edge(0, 1, 2, 1), f.add_edge(1, 3, 1, 1), f.add_edge(1, 2, 1, 3), f.add_edge(2, 3, 2, 1);
auto [flow, cost] = f.min_cost_flow(0, n - 1, k);
if (flow < k) std::cout << "-1\n";
else std::cout << cost << "\n";
```

### Example: maximum profit, any amount of flow

Selling is a negative cost; with `only_negative` it stops when the next unit no longer makes a profit.

```cpp
MCMF<int, long long> f(4);
int s = 2, t = 3;
f.add_edge(s, 0, 5, 3);   // buy at 3
f.add_edge(0, 1, 5, 0);
f.add_edge(1, t, 2, -5);  // sell 2 units at 5
f.add_edge(1, t, 2, -2);  // and 2 more at 2
auto [flow, cost] = f.min_cost_flow(s, t, MCMF<int, long long>::INF, true);
long long profit = -cost; // 4, by selling 2 units
```

### Example: assignment with SPFA

```cpp
int n = 2;
std::vector<std::vector<long long>> a{ {4, 1}, {2, 3} };
MCMF<int, long long> f(2 * n + 2, true);
int s = 2 * n, t = s + 1;
for (int i = 0; i < n; i++) {
    f.add_edge(s, i, 1, 0), f.add_edge(n + i, t, 1, 0);
    for (int j = 0; j < n; j++) f.add_edge(i, n + j, 1, a[i][j]);
}
long long cost = f.min_cost_flow(s, t).second; // 3
```
