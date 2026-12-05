---
title: Automaton Graph
documentation_of: ../../String/AutomatonGraph.hpp
status: stable
---

Converts an automaton into the graph structures, so that the graph and tree templates apply to it directly.

Both functions copy the data, so later changes to the automaton are not reflected.

:::function[$O(n)$]{name="link_tree"}

```cpp
RootedTree link_tree(const LinkedAutomaton auto &a);
```

The tree of `a.link`: `RootedTree::from_parents(a.link)`, so vertex $v$ of the tree is state $v$.

- `a`: a `LinkedAutomaton` (see [Automaton](Automaton.hpp)).
:::

:::function{name="transition_graph"}

```cpp
template<TableAutomaton A> Graph<true, typename A::Char> transition_graph(const A &a);
```

A directed graph with an edge `v -> u` with weight `c` for every transition, in increasing order of `v` and then `c`.

- `a`: a `TableAutomaton`.
:::

## Examples

### Example: a trie as a graph

```cpp
Trie<Lower> trie;
for (std::string w : {"ab", "ac", "b"}) trie.insert(w);
auto g = transition_graph(trie); // Graph<true, int>
for (auto [u, eid] : g[0]) std::cout << char(g.edges[eid].weight) << " -> " << u << "\n";
```

### Example: subtree sums on the border tree

```cpp
std::string s = "abaab";
KMP kmp(s);
RootedTree t = link_tree(kmp);
std::vector<int> occ(kmp.size(), 1);
t.post_dfs([&](int v, int p) { if (p != -1) occ[p] += occ[v]; });
```
