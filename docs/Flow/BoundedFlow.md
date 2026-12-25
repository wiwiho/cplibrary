---
title: Flow with Lower Bounds
documentation_of: ../../Flow/BoundedFlow.hpp
---

Feasible, maximum and minimum flows where each edge has a lower bound as well as a capacity, on top of [Dinic](Dinic.hpp) or [MCMF](MCMF.hpp).

::::struct{name="BoundedFlow<F>"}

```cpp
template<FlowNetwork F>
struct BoundedFlow;
```

Vertices are $0, \dots, n - 1$. Add the edges, then call one of `feasible`, `max_flow` and `min_flow`, and read the flow of each edge with `f.flow(id)`, which includes the lower bound. With `MCMF`, the flow has the minimum cost among those of the same kind.

- `typename F`: `Dinic<Cap>` or `MCMF<Cap, Cost>`.
- `bool has_cost`: whether `F` has costs.
- `int n`: the number of vertices, without the two extra ones of `f`.
- `F f`: the underlying network, which can be passed to `flow_graph` and `residual_graph` of [FlowNetwork](FlowNetwork.hpp).
- `std::vector<Cap> excess`: for internal use, the flow into each vertex minus the flow out of it that the lower bounds force.
- `Cost cost`: with `MCMF`, the total cost of the current flow, including the lower bounds.

> [!NOTE]
> `f` has two extra vertices $n$ and $n + 1$ for internal use, so graphs and vectors made from it have size $n + 2$.

> [!WARNING]
> With `MCMF`, the edges must not form a negative cycle on which every edge has `lo < hi`.

:::function[$O(n)$]{name="BoundedFlow" pattern="explicit BoundedFlow\("}

```cpp
explicit BoundedFlow(int n, Args... args);
```

A network with $n$ vertices and no edges.

- `args`: passed to the constructor of `F` after the number of vertices, e.g. `use_spfa` of `MCMF`.
:::

:::function[$O(1)$]{name="add_edge"}

```cpp
int add_edge(int u, int v, Cap lo, Cap hi);              // Dinic
int add_edge(int u, int v, Cap lo, Cap hi, Cost cost);   // MCMF
```

Adds an edge $u \to v$ whose flow must be in $[lo, hi]$, and returns its id. Ids are $0, 1, 2, \dots$ in the order of the calls. Requires $lo \le hi$.
:::

:::function[one flow of `F`]{name="feasible"}

```cpp
bool feasible();
```

Whether there is a circulation, i.e. a flow that satisfies the bounds with as much flowing in as out at every vertex. If so, `f` holds one, of minimum cost with `MCMF`.

> [!WARNING]
> If it returns `false`, `f` and `cost` are unspecified, and the structure cannot be used any more.

:::

:::function[two flows of `F`]{name="max_flow, min_flow"}

```cpp
std::optional<Cap> max_flow(int s, int t);
std::optional<Cap> min_flow(int s, int t);
```

The maximum or minimum value of a flow from $s$ to $t$ that satisfies the bounds, among those with value $\ge 0$, or `std::nullopt` if there is none. `f` then holds such a flow, of minimum cost among those of the same value with `MCMF`. Requires $s \ne t$.

> [!WARNING]
> Call only one of them, and only once: the flow left in `f` is not a circulation, so a second call does not return the right value. As with `feasible`, the structure cannot be used any more after `std::nullopt`.

:::

::::

:::struct{name="FlowCost<F>"}

```cpp
template<typename F>
struct FlowCost;
```

`FlowCost<F>::type` is the type of `BoundedFlow<F>::cost`: `F::cost_type`, or `std::monostate` if `F` has no costs.
:::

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
