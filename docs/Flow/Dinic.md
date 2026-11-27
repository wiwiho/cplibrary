---
title: Dinic
documentation_of: ../../Flow/Dinic.hpp
---

Maximum flow.

```cpp
template<typename Cap>
struct Dinic;
```

* $O(V^2 E)$; with unit capacities $O(\min(V^{2/3}, E^{1/2}) E)$; bipartite matching $O(\sqrt{V} E)$.
* Edges can be added after `max_flow`, and calling it again continues from the current flow, so incremental problems have the right complexity.

## Members

| Member | Description |
|---|---|
| `Dinic(int n)` | |
| `INF` | `std::numeric_limits<Cap>::max() / 4`, for infinite capacities in models |
| `add_edge(u, v, cap, rcap = 0)` | adds $u \to v$ with capacity `cap` and $v \to u$ with `rcap` (`cap` for an undirected edge), returns the edge id |
| `max_flow(s, t, limit = max)` | the additional flow from $s$ to $t$, at most `limit` |
| `flow(id)` | the flow on an edge, negative if it goes from $v$ to $u$ |
| `edge(id)` | the edge `{to, rev, cap, flow}` |
| `pop_edge()` | removes the last added edge, its flow is not undone |
| `reset()` | sets all flows to $0$ |
| `g`, `pos` | see [FlowNetwork](FlowNetwork.hpp.html), which also has `min_cut`, `residual_graph` and `flow_graph` |

## Examples

### Example: bipartite matching

```cpp
int l = 3, r = 3;
std::vector<std::pair<int, int>> es{ {0, 0}, {0, 1}, {1, 0}, {2, 2} };
int s = l + r, t = s + 1;
Dinic<int> d(l + r + 2);
std::vector<int> id;
for (auto [a, b] : es) id.push_back(d.add_edge(a, l + b, 1));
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
