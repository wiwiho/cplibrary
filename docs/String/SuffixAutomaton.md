---
title: Suffix Automaton
documentation_of: ../../String/SuffixAutomaton.hpp
---

The (generalized) suffix automaton of one or more strings, built online.

```cpp
template<NextTable Next> struct SuffixAutomaton;
SuffixAutomaton();
int extend(int last, const Char &c); // the state of (longest string of last) + c
std::vector<int> insert(const auto &s); // the state of each prefix of s
std::vector<int> insert(const Trie<Next> &t); // the state of each trie node
std::vector<int> order() const; // states by increasing len
```

* State $0$ is the empty string. Every state is an endpos class: its strings are the suffixes of its longest string with length in `(len[link[v]], len[v]]`.
* `link[v]` is the suffix link, $-1$ for $0$, so [`link_tree(sam)`](AutomatonGraph.hpp.html) is the suffix-link tree (the suffix tree of the reversed strings). If only that tree of one string is needed, [SuffixTree](SuffixTree.hpp.html) on the reversed string builds the same tree from a suffix array, independent of the alphabet size. [`transition_graph(sam)`](AutomatonGraph.hpp.html) is the DAG whose paths from $0$ are the distinct substrings.
* Generalized: `insert` several strings into the same automaton in any order, or `insert` a trie. `extend` handles a transition that already exists, so no state is redundant.
* At most $2 \sum \lvert s \rvert$ states. $O(\sum \lvert s \rvert)$ time with `ArrayNext` (times $O(\log \sigma)$ with `MapNext`), and $O(\sigma)$ memory per state with `ArrayNext`.
* `insert(t)` visits the trie $T$ in BFS order: at most $2 \lvert T \rvert$ states and $O(\lvert T \rvert \sigma)$ time, which can be much less than the total length of the strings. To build from a trie by hand, also call `extend` in BFS order (increasing depth). Any order with parents before children gives the correct automaton, but other orders such as DFS can take $\Theta(\lvert T \rvert^2)$ time. For example, take a path `a...a` with a branch `bb` at every node, numbered from the deepest branch to the shallowest.
* `order()` is a topological order of both `link` and `next`, $O(\text{size})$. Loop over it in reverse to push values up the suffix links.

## Members

| Member | Description |
| --- | --- |
| `next[v]` | transitions |
| `link[v]` | suffix link, $-1$ for $0$ |
| `len[v]` | length of the longest string of $v$ |
| `size()` | number of states |
| `go(v, c)` | the transition, $-1$ if absent |
| `extend(last, c)` | adds the character `c` after the string of `last` |
| `insert(s)`, `insert(t)` | adds a string or a trie |
| `order()` | states by increasing `len` |

## Examples

### Example: distinct substrings

```cpp
std::string s = "abab";
SuffixAutomaton<Lower> sam;
sam.insert(s);
long long distinct = 0;
for (int v = 1; v < sam.size(); v++) distinct += sam.len[v] - sam.len[sam.link[v]];
assert(distinct == 7);
```

### Example: occurrences of every substring

The number of occurrences of the strings of $v$ is the number of prefixes whose state is in the subtree of $v$ in the link tree.

```cpp
std::string s = "abaab";
SuffixAutomaton<Lower> sam;
std::vector<int> pre = sam.insert(s);
std::vector<int> cnt(sam.size());
for (int v : pre) cnt[v]++;
for (int v : sam.order() | std::views::reverse)
    if (v != 0) cnt[sam.link[v]] += cnt[v];
auto occurrences = [&](const std::string &t) {
    int v = 0;
    for (char c : t)
        if ((v = sam.go(v, c)) == -1) return 0;
    return cnt[v];
};
assert(occurrences("ab") == 2 && occurrences("a") == 3 && occurrences("bb") == 0);
```

### Example: substrings common to all strings

Mark in each state which strings have a prefix in its subtree, with the link tree from `link_tree`.

```cpp
std::vector<std::string> ws{"abcab", "bcabc", "cabca"};
SuffixAutomaton<Lower> sam;
std::vector<int> mask;
for (int i = 0; i < std::ssize(ws); i++) {
    std::vector<int> pre = sam.insert(ws[i]);
    mask.resize(sam.size());
    for (int v : pre) mask[v] |= 1 << i;
}
RootedTree t = link_tree(sam);
t.post_dfs([&](int v, int p) { if (p != -1) mask[p] |= mask[v]; });
int longest = 0;
for (int v = 1; v < sam.size(); v++)
    if (mask[v] == (1 << ws.size()) - 1) longest = std::max(longest, sam.len[v]);
assert(longest == 3); // "bca" and "cab"
```
