---
title: Weighted General Matching
documentation_of: ../../Graph/WeightedGeneralMatching.hpp
---

Maximum weight matching on a general graph by the weighted blossom algorithm.

```cpp
template<std::integral W>
WeightedGeneralMatching<W> weighted_general_matching(const Graph<false, W> &g);
```

* The matching may have any size, so edges of weight $\le 0$ are never used. Among multiple edges between the same pair, the heaviest one is used.
* For the maximum weight among maximum matchings, add a constant larger than the total weight to every edge and subtract it back.
* $O(n^3)$ time and $O(n^2)$ memory, independent of the number of edges.

The result `WeightedGeneralMatching<W>` has `weight`, and `mate[v]` and `mate_edge[v]` as in [GeneralMatching](GeneralMatching.hpp.html).

## Examples

### Example: maximum weight matching

```cpp
Graph<false, long long> g(4);
g.add_edge(0, 1, 5), g.add_edge(1, 2, 7), g.add_edge(2, 3, 5), g.add_edge(3, 0, 1);
auto res = weighted_general_matching(g);
std::cout << res.weight << "\n"; // 10: 0-1 and 2-3
for (int v = 0; v < g.n(); v++)
    if (v < res.mate[v]) std::cout << v << " " << res.mate[v] << "\n";
```

### Example: maximum weight among maximum matchings

```cpp
Graph<false, long long> g(4);
std::vector<std::tuple<int, int, long long>> es{ {0, 1, 1}, {1, 2, 10}, {2, 3, 1} };
long long big = 1;
for (auto [u, v, w] : es) big += w;
for (auto [u, v, w] : es) g.add_edge(u, v, w + big);
auto res = weighted_general_matching(g);
int size = 0;
for (int v = 0; v < g.n(); v++) size += res.mate[v] != -1;
size /= 2;
long long weight = res.weight - big * size; // 2: the maximum matching 0-1, 2-3
```
