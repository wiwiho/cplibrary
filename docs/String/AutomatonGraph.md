---
title: Automaton Graph
documentation_of: ../../String/AutomatonGraph.hpp
---

Converts an automaton into the graph structures, so that the graph and tree templates apply to it directly.

```cpp
RootedTree link_tree(const LinkedAutomaton auto &a);
template<TableAutomaton A> Graph<true, typename A::Char> transition_graph(const A &a);
```

* `link_tree` takes a `LinkedAutomaton` (see [Automaton](Automaton.hpp.html)), e.g. [KMP](KMP.hpp.html). It is `RootedTree::from_parents(a.link)`, $O(n)$, so vertex $v$ of the tree is state $v$.
* `transition_graph` takes a `TableAutomaton`, e.g. [Trie](Trie.hpp.html). It adds an edge `v -> u` with weight `c` for every transition, in increasing order of `v` and then `c`.
* Both copy the data, so later changes to the automaton are not reflected.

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
