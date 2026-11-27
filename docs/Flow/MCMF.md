---
title: Min Cost Max Flow
documentation_of: ../../Flow/MCMF.hpp
---

Successive shortest paths, with Dijkstra on potentials or with SPFA.

```cpp
template<typename Cap, typename Cost>
struct MCMF;
```

* Negative costs are allowed, but the residual network must not have negative cycles (use `MinCostCirculation` otherwise).
* Edges can be added after `min_cost_flow`, and calling it again continues from the current flow, as long as the residual network still has no negative cycles.
* With Dijkstra, potentials are recomputed automatically when an edge with a negative reduced cost is added. SPFA needs no potentials and is sometimes faster in practice.

## Members

| Member | Description |
|---|---|
| `MCMF(int n, bool use_spfa = false)` | |
| `INF` | `std::numeric_limits<Cap>::max() / 4`, for infinite capacities in models |
| `add_edge(u, v, cap, cost)` | returns the edge id |
| `min_cost_flow(s, t, limit = max, only_negative = false)` | the additional `{flow, cost}`: the min cost flow of value at most `limit`. With `only_negative`, it stops once the cheapest path costs $\ge 0$, i.e. it finds the min cost flow of any value |
| `flow(id)`, `edge(id)`, `pop_edge()` | as in [Dinic](Dinic.hpp.html) |
| `g`, `pos` | see [FlowNetwork](FlowNetwork.hpp.html) |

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
