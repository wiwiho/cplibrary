---
title: Min Cost Circulation
documentation_of: ../../Flow/MinCostCirculation.hpp
---

Minimum cost circulation by capacity scaling; unlike `MCMF`, negative cycles are allowed.

```cpp
template<std::integral Cap, typename Cost>
struct MinCostCirculation;
```

* $O(V E^2 \log C)$ in theory, much faster in practice.

## Members

| Member | Description |
|---|---|
| `MinCostCirculation(int n)` | |
| `add_edge(u, v, cap, cost)` | returns the edge id |
| `solve()` | call once; returns the minimum cost, and the circulation is given by `flow(id)` |
| `potential()` | after `solve`: $p$ with $\text{cost} + p_u - p_v \ge 0$ on every residual arc $u \to v$, i.e. an optimal dual |
| `flow(id)`, `edge(id)`, `full[id]` | the flow, the edge, and the capacity of an edge |
| `g`, `pos` | see [FlowNetwork](FlowNetwork.hpp.html) (`cap` there is only valid after `solve`) |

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
