---
title: Trie
documentation_of: ../../String/Trie.hpp
---

A trie over any alphabet given by a `NextTable` (see [Automaton](Automaton.hpp.html)).

```cpp
template<NextTable Next> struct Trie;
Trie();
int insert(const auto &s); // returns the node of s
int find(const auto &s) const; // the node of s, -1 if absent
int add(int v, Char c); // the child of v by c, created if absent
int go(int v, Char c) const; // the child of v by c, -1 if absent
```

* Node $0$ is the root (the empty string). `s` can be any range of characters, e.g. `std::string`, `std::vector<int>` or a view.
* $O(\lvert s \rvert)$ per operation with `ArrayNext`, times $O(\log \sigma)$ with `MapNext`.
* `par[v] < v`, so increasing node order is a BFS-like order: loop in reverse to accumulate over subtrees.
* The trie stores no counts; keep your own arrays indexed by node and resize them to `size()` after inserting.

## Members

| Member | Description |
| --- | --- |
| `next[v]` | transitions of $v$ |
| `par[v]` | parent, $-1$ for the root |
| `len[v]` | depth, i.e. the length of the string of $v$ |
| `size()` | number of nodes |

For graph algorithms, `RootedTree::from_parents(trie.par)` gives the trie as a tree, and [`transition_graph(trie)`](AutomatonGraph.hpp.html) gives it as a `Graph` with the characters on the edges.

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
        int u = trie.go(v, b ^ 1);
        if (u != -1) res = res << 1 | 1, v = u;
        else res <<= 1, v = trie.go(v, b);
    }
    return res;
};
assert(max_xor(3) == (3 ^ 12));
```
