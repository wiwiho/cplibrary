---
title: General Matching
documentation_of: ../../Graph/GeneralMatching.hpp
---

Maximum matching on a general (not necessarily bipartite) graph by Edmonds' blossom algorithm, and alternating path reachability.

```cpp
template<typename W> GeneralMatching(const Graph<false, W> &g);
```

* It keeps a reference to `g`, which must outlive it. Weights are ignored; see [WeightedGeneralMatching](WeightedGeneralMatching.hpp.html) for those.
* Edges may be added to `g` at any time; `augment` and `solve` continue from the current matching.
* $O(V^3)$ for `solve`.

## Members

| Member | Description |
|---|---|
| `mate[v]` | the partner, $-1$ if unmatched |
| `mate_edge[v]` | the id of the matched edge of $v$, $-1$ if unmatched |
| `size` | the size of the current matching |
| `augment(r)` | one augmenting path search from an unmatched $r$; returns whether the matching grew |
| `solve()` | augments to a maximum matching, returns `size` |
| `is_matched(eid)` | whether edge `eid` is in the matching |
| `match(eid)` | adds edge `eid` to the matching; its endpoints must be distinct and unmatched |
| `unmatch(eid)` | removes edge `eid` from the matching; it must be matched |
| `alternating_reach(s)` | for an unmatched $s$: which vertices alternating paths from $s$ reach, see below |

## Alternating paths

An alternating path from an unmatched vertex $s$ starts with an unmatched edge, then alternates between matched and unmatched edges, and visits no vertex twice. `alternating_reach(s)` returns `even` and `odd`:

* `even[v]`: there is such a path of even length to $v$, i.e. ending with a matched edge (or $v = s$);
* `odd[v]`: there is one of odd length, i.e. ending with an unmatched edge.

In particular there is an augmenting path from $s$ to $t \ne s$ iff $t$ is unmatched and `odd[t]`. The matching need not be maximum, and it is not changed.

It runs the blossom search from $s$ to the end without augmenting. Outer vertices are exactly those with an even path; a vertex has an odd path iff it is inner, or it is outer and not the base of its blossom: going around the odd cycle of a blossom either way gives both parities, except at the base, which can only be entered through its stem. $O(V + E)$ up to blossom contraction.

## Examples

### Example: a maximum matching

```cpp
int n, m;
std::cin >> n >> m;
Graph<false> g(n);
for (int i = 0; i < m; i++) {
    int u, v;
    std::cin >> u >> v;
    g.add_edge(u, v);
}
GeneralMatching gm(g);
std::cout << gm.solve() << "\n";
for (int v = 0; v < n; v++)
    if (v < gm.mate[v]) std::cout << v << " " << gm.mate[v] << "\n";
```

### Example: alternating paths on a given matching

```cpp
Graph<false> g(4);
g.add_edge(0, 1);
int e = g.add_edge(1, 2);
g.add_edge(2, 3);
GeneralMatching gm(g);
gm.match(e);                         // 1 - 2 is matched
auto reach = gm.alternating_reach(0);
bool aug = reach.odd[3];             // 0 - 1 = 2 - 3 is augmenting
gm.solve();                          // continues from the given matching
```

### Example: parities inside a blossom

The triangle $0, 1, 2$ with $1 - 2$ matched is a blossom whose base is $s = 0$: vertices $1$ and $2$ get both parities, but the base only the even one.

```cpp
Graph<false> g(5);
g.add_edge(1, 2), g.add_edge(3, 4), g.add_edge(0, 1), g.add_edge(0, 2), g.add_edge(2, 3);
GeneralMatching gm(g);
gm.augment(1), gm.augment(3); // matches 1 - 2 and 3 - 4
auto [even, odd] = gm.alternating_reach(0);
// even: 0 1 2 4, odd: 1 2 3
for (int v = 0; v < 5; v++) std::cout << v << ": " << even[v] << odd[v] << "\n";
```

### Example: vertices that are unmatched in some maximum matching

After `solve`, $v$ is unmatched in some maximum matching iff it is unmatched or has an even alternating path from an unmatched vertex (the set $D$ of the Gallai-Edmonds decomposition).

```cpp
Graph<false> g(5);
g.add_edge(0, 1), g.add_edge(1, 2), g.add_edge(2, 3), g.add_edge(3, 4), g.add_edge(4, 2);
GeneralMatching gm(g);
gm.solve();
std::vector<bool> can_miss(g.n());
for (int s = 0; s < g.n(); s++) {
    if (gm.mate[s] != -1) continue;
    auto reach = gm.alternating_reach(s);
    for (int v = 0; v < g.n(); v++) can_miss[v] = can_miss[v] || reach.even[v];
}
// can_miss: 1 0 1 1 1, vertex 1 is in every maximum matching
```
