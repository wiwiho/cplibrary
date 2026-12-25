---
title: Dinic
documentation_of: ../../Flow/Dinic.hpp
---

Maximum flow by Dinic's algorithm. A minimum cut, the residual network and the graph of the flow are given by the functions in [FlowNetwork](FlowNetwork.hpp).

::::struct{name="Dinic<Cap>"}

```cpp
template<typename Cap>
struct Dinic;
```

Vertices are $0, \dots, n - 1$. Edges can be added after `max_flow`, and calling it again continues from the current flow.

- `typename Cap`: the type of capacities and flows. The value of the flow must fit in it too.
- `Cap INF`: `std::numeric_limits<Cap>::max() / 4`, for infinite capacities in models. A few of them can be added together without overflow.
- `int n`: the number of vertices.
- `std::vector<std::vector<Edge>> g`: the edges from each vertex, including the reverse ones. An `Edge` is `{to, rev, cap, flow}`, see [FlowNetwork](FlowNetwork.hpp).
- `std::vector<std::pair<int, int>> pos`: the edge with id `id` is `g[u][i]`, where `(u, i) = pos[id]`.

:::function[$O(n)$]{name="Dinic" pattern="explicit Dinic\("}

```cpp
explicit Dinic(int n);
```

A network with $n$ vertices and no edges.
:::

:::function[$O(1)$]{name="add_edge"}

```cpp
int add_edge(int u, int v, Cap cap, Cap rcap = 0);
```

Adds an edge $u \to v$ and returns its id. Ids are $0, 1, 2, \dots$ in the order of the calls.

- `cap`: the capacity of $u \to v$.
- `rcap`: the capacity of $v \to u$. Use `rcap = cap` for an undirected edge.
:::

:::function[$O(V^2 E)$]{name="max_flow"}

```cpp
Cap max_flow(int s, int t, Cap limit = std::numeric_limits<Cap>::max());
```

Augments the current flow from $s$ to $t$ as much as possible, but by at most `limit`, and returns the amount added. Requires $s \ne t$.

It takes $O(\min(V^{2/3}, E^{1/2}) E)$ with unit capacities, and $O(\sqrt{V} E)$ for bipartite matching.

> [!NOTE]
> The result does not include the flow of earlier calls. After adding edges, add the results up; for an independent flow, e.g. with other $s$ and $t$, call `reset` first.

:::

:::function[$O(1)$]{name="flow, edge"}

```cpp
Cap flow(int id) const;
Edge &edge(int id);
const Edge &edge(int id) const;
```

The flow on an edge, and the edge itself. The flow is negative if it goes from $v$ to $u$, which needs `rcap > 0`.

> [!WARNING]
> The reference returned by `edge` is invalidated by `add_edge`.

:::

:::function[$O(1)$]{name="pop_edge"}

```cpp
void pop_edge();
```

Removes the last added edge. Its flow is not undone, so if it has any, the rest is no longer a flow between the same vertices.
:::

:::function[$O(V + E)$]{name="reset"}

```cpp
void reset();
```

Sets all flows to $0$ and keeps the edges.
:::

::::

## Examples

### Example: bipartite matching

```cpp
int l = 3, r = 3;
std::vector<std::pair<int, int>> es{ {0, 0}, {0, 1}, {1, 0}, {2, 2} };
int s = l + r, t = s + 1;
Dinic<int> d(l + r + 2);
std::vector<int> id;
for (auto [a, b] : es) id.emplace_back(d.add_edge(a, l + b, 1));
for (int i = 0; i < l; i++) d.add_edge(s, i, 1);
for (int i = 0; i < r; i++) d.add_edge(l + i, t, 1);
int k = d.max_flow(s, t);
for (int i = 0; i < std::ssize(es); i++)
    if (d.flow(id[i])) std::cout << es[i].first << " " << es[i].second << "\n";
```

### Example: project selection (minimum cut)

Choosing project $i$ gains $p_i$ (possibly negative); choosing $u$ requires choosing $v$. The chosen set is the $s$ side of the minimum cut.

```cpp
int n = 3;
std::vector<long long> p{5, -3, -1};
std::vector<std::pair<int, int>> req{ {0, 1} };
int s = n, t = n + 1;
Dinic<long long> d(n + 2);
long long total = 0;
for (int i = 0; i < n; i++) {
    if (p[i] > 0) d.add_edge(s, i, p[i]), total += p[i];
    else d.add_edge(i, t, -p[i]);
}
for (auto [u, v] : req) d.add_edge(u, v, Dinic<long long>::INF);
long long best = total - d.max_flow(s, t);
auto chosen = min_cut(d, s); // chosen[i] for i < n
```

### Example: incremental flow

E.g. binary search replaced by adding edges round by round: the total work is that of one max flow.

```cpp
int n = 4, s = 0, t = 3;
Dinic<int> d(n);
int flow = 0;
for (int round = 1; round <= 3; round++) {
    d.add_edge(s, round, 1), d.add_edge(round, t, round);
    flow += d.max_flow(s, t);
}
```
