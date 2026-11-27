---
title: Flow with Lower Bounds
documentation_of: ../../Flow/BoundedFlow.hpp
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
