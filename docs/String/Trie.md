---
title: Trie
documentation_of: ../../String/Trie.hpp
status: stable
---

A trie over any alphabet given by a `TransitionTable` (see [Automaton](Automaton.hpp)).

::::struct{name="Trie<Next>"}

```cpp
template<TransitionTable Next> struct Trie;
```

Node $0$ is the root (the empty string). Creating a node also creates an empty table: $O(\sigma)$ time and memory with `ArrayNext`, $O(1)$ with `MapNext`.

- `TransitionTable Next`: the transition table, which sets the alphabet, e.g. `Lower`.
- `std::vector<Next> next`: `next[v]` is the transitions of $v$. Every transition is stored, so `next[v].get(c)` is the same as `transition(v, c)`.
- `std::vector<int> par`: the parent, $-1$ for the root. `par[v] < v`, so increasing node order is a BFS-like order: loop in reverse to accumulate over subtrees.
- `std::vector<int> len`: the depth, i.e. the length of the string of $v$.

For graph algorithms, `RootedTree::from_parents(trie.par)` gives the trie as a tree, and [`transition_graph(trie)`](AutomatonGraph.hpp) gives it as a `Graph` with the characters on the edges.

:::function{name="Trie"}

```cpp
Trie();
```

A trie with only the root.
:::

:::function[$O(1)$]{name="size"}

```cpp
int size() const;
```

The number of nodes.
:::

:::function[$O(1)$ transition table access]{name="transition, add"}

```cpp
int transition(int v, Char c) const;  // -1 if absent
int add(int v, Char c);               // created if absent
```

The child of $v$ by `c`. `add` also creates a table if the child is new.
:::

:::function[$O(\lvert s \rvert)$ transition table access]{name="insert, find"}

```cpp
int insert(const auto &s);
int find(const auto &s) const;  // -1 if absent
```

The node of `s`; `insert` creates the missing nodes, each with a new table, so it is $O(\sigma \lvert s \rvert)$ with `ArrayNext` in the worst case.

- `s`: any range of characters, e.g. `std::string`, `std::vector<int>` or a view.
:::

::::

## Examples

### Example: counting words with a given prefix

```cpp
Trie<Lower> trie;
std::vector<std::string> words{"apple", "app", "apply", "bat"};
std::vector<int> cnt;
for (auto &w : words) {
    int v = trie.insert(w);
    cnt.resize(trie.size());
    cnt[v]++;
}
for (int v = trie.size() - 1; v > 0; v--) cnt[trie.par[v]] += cnt[v]; // now words in the subtree
auto with_prefix = [&](const std::string &p) { int v = trie.find(p); return v == -1 ? 0 : cnt[v]; };
assert(with_prefix("app") == 3);
```

### Example: binary trie for xor

Insert the bits of a number from the highest one.

```cpp
static constexpr int B = 30;
auto bits = [](int x) {
    return std::views::iota(0, B) | std::views::transform([x](int i) { return x >> (B - 1 - i) & 1; });
};
Trie<ArrayNext<2, 0>> trie;
for (int x : {5, 9, 12}) trie.insert(bits(x));
auto max_xor = [&](int x) {
    int v = 0, res = 0;
    for (int b : bits(x)) {
        int u = trie.transition(v, b ^ 1);
        if (u != -1) res = res << 1 | 1, v = u;
        else res <<= 1, v = trie.transition(v, b);
    }
    return res;
};
assert(max_xor(3) == (3 ^ 12));
```
