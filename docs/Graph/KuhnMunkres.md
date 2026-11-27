---
title: Kuhn-Munkres (weighted bipartite matching)
documentation_of: ../../Graph/KuhnMunkres.hpp
---

Maximum weight matching on a weighted [BipartiteGraph](BipartiteGraph.hpp.html).

```cpp
template<typename W>
std::optional<WeightedMatching<W>> kuhn_munkres(const BipartiteGraph<W> &g, bool perfect = false);
```

* With `perfect`, every vertex of the smaller side is matched, and the result is `nullopt` if that is impossible. Otherwise the matching may have any size, so edges of negative weight are never used.
* For a minimum weight matching, negate the weights.
* Among multiple edges between the same pair, the heaviest one is used.
* $O(n^3)$ time and $O(n^2)$ memory with $n = \max(nl, nr)$, independent of the number of edges.

The result `WeightedMatching<W>` has

| Member | Description |
|---|---|
| `weight` | the total weight |
| `ml[l]`, `mr[r]` | the partner, $-1$ if unmatched |
| `mle[l]` | the id of the matched edge of $l$, $-1$ if unmatched |

## Examples

### Example: the assignment problem (minimum cost)

```cpp
int n;
std::cin >> n;
BipartiteGraph<long long> g(n, n);
for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++) {
        long long a;
        std::cin >> a;
        g.add_edge(i, j, -a);
    }
auto res = kuhn_munkres(g, true);
std::cout << -res->weight << "\n";
for (int i = 0; i < n; i++) std::cout << res->ml[i] << " \n"[i + 1 == n];
```

### Example: maximum weight matching of any size

```cpp
BipartiteGraph<int> g(2, 2);
g.add_edge(0, 0, 5), g.add_edge(0, 1, 3), g.add_edge(1, 0, 4), g.add_edge(1, 1, -1);
auto res = kuhn_munkres(g);
// weight 7: 0-1 and 1-0; with perfect = true it would also be 7, and 1-1 would never help
std::cout << res->weight << "\n";
```
