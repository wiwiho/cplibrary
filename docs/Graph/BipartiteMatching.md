---
title: Bipartite Matching
documentation_of: ../../Graph/BipartiteMatching.hpp
---

Maximum matching on a [BipartiteGraph](BipartiteGraph.hpp.html), by Kuhn's algorithm or Hopcroft-Karp, and what follows from it.

```cpp
template<typename W> BipartiteMatching(const BipartiteGraph<W> &g);
```

* Weights are ignored; see [KuhnMunkres](KuhnMunkres.hpp.html) for weighted matching.
* It keeps a reference to `g`, which must outlive it. Edges may be added to `g` at any time; the algorithms continue from the current matching.
* Both sides are fixed when it is constructed.

## Members

| Member | Description |
|---|---|
| `ml[l]`, `mr[r]` | the partner, $-1$ if unmatched |
| `mle[l]` | the id of the matched edge of $l$, $-1$ if unmatched |
| `size` | the size of the current matching |
| `kuhn()` | augments to a maximum matching in $O(VE)$, returns `size`; simple and usually fast |
| `hopcroft_karp()` | the same in $O(E \sqrt{V})$ |
| `augment(l)` | one augmenting path search from an unmatched left vertex $l$, $O(V + E)$; returns whether the matching grew |
| `reset()` | empties the matching |
| `is_matched(eid)` | whether edge `eid` is in the matching |
| `match(eid)` | adds edge `eid` to the matching; its endpoints must be unmatched |
| `unmatch(eid)` | removes edge `eid` from the matching; it must be matched |
| `alternating_reach()`, `alternating_reach(s)` | `{left, right}` flags of the vertices reachable by alternating paths from all unmatched left vertices, or from one unmatched left vertex $s$: left ones by paths of even length, right ones by paths of odd length. A right vertex reached is unmatched iff there is an augmenting path to it |
| `alternating_graph()` | a directed `Graph` on $nl + nr$ vertices (right $r$ is $nl + r$) where edge `eid` goes left to right if unmatched and right to left if matched; alternating paths from unmatched left vertices are exactly its paths |
| `min_vertex_cover()` | for a maximum matching: `{left, right}` flags of a minimum vertex cover (König's theorem) |
| `max_independent_set()` | for a maximum matching: the complement of the cover |

## Examples

### Example: a maximum matching and its edges

```cpp
BipartiteGraph g(3, 3);
g.add_edge(0, 0), g.add_edge(0, 1), g.add_edge(1, 0), g.add_edge(2, 2);
BipartiteMatching bm(g);
std::cout << bm.hopcroft_karp() << "\n";
for (int l = 0; l < g.nl; l++)
    if (bm.ml[l] != -1) std::cout << l << " " << bm.ml[l] << " (edge " << bm.mle[l] << ")\n";
```

### Example: incremental matching

Left vertices arrive one by one with their edges; after each one, a single `augment` keeps the matching maximum.

```cpp
int nl = 3, nr = 2;
std::vector<std::vector<int>> adj{ {0}, {0, 1}, {1} };
BipartiteGraph g(nl, nr);
BipartiteMatching bm(g);
for (int l = 0; l < nl; l++) {
    for (int r : adj[l]) g.add_edge(l, r);
    bm.augment(l);
    std::cout << bm.size << "\n"; // the maximum matching of the first l + 1 left vertices
}
```

### Example: starting from a given matching

```cpp
BipartiteGraph g(3, 3);
int e0 = g.add_edge(0, 0);
g.add_edge(0, 1), g.add_edge(1, 0), g.add_edge(2, 2);
BipartiteMatching bm(g);
bm.match(e0);                      // 0 - 0 is matched
auto [zl, zr] = bm.alternating_reach(1);
bool aug = zr[1];                  // 1 -> 0 -> 0 -> 1 is augmenting, right 1 is unmatched
bm.kuhn();                         // continues from the given matching
```

### Example: minimum vertex cover and maximum independent set

```cpp
BipartiteGraph g(2, 2);
g.add_edge(0, 0), g.add_edge(0, 1), g.add_edge(1, 0);
BipartiteMatching bm(g);
bm.kuhn();
auto [cl, cr] = bm.min_vertex_cover();    // bm.size vertices covering every edge
auto [il, ir] = bm.max_independent_set(); // nl + nr - bm.size vertices
```

### Example: left vertices that are unmatched in some maximum matching

They are those reachable from an unmatched left vertex by an alternating path.

```cpp
BipartiteGraph g(3, 2);
g.add_edge(0, 0), g.add_edge(1, 0), g.add_edge(2, 1);
BipartiteMatching bm(g);
bm.kuhn();
auto [zl, zr] = bm.alternating_reach();
for (int l = 0; l < g.nl; l++) if (zl[l]) std::cout << l << " can be unmatched\n";
```

### Example: the same with the alternating graph

`alternating_graph` gives a `Graph` for anything more than reachability, e.g. shortest alternating paths or SCCs.

```cpp
BipartiteGraph g(3, 2);
g.add_edge(0, 0), g.add_edge(1, 0), g.add_edge(2, 1);
BipartiteMatching bm(g);
bm.kuhn();
auto ag = bm.alternating_graph();
int src = ag.n();
Graph<true> h(ag.n() + 1);
for (auto [u, v] : ag.edges) h.add_edge(u, v);
for (int l = 0; l < g.nl; l++) if (bm.ml[l] == -1) h.add_edge(src, l);
auto sp = bfs(h, src);
for (int l = 0; l < g.nl; l++) if (sp.reachable[l]) std::cout << l << " can be unmatched\n";
```
