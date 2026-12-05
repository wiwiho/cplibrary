---
title: Suffix Automaton
documentation_of: ../../String/SuffixAutomaton.hpp
status: stable
---

The (generalized) suffix automaton of one or more strings, built offline from their trie.

::::struct{name="SuffixAutomaton<Next>"}

```cpp
template<TransitionTable Next> struct SuffixAutomaton;
```

Strings are first inserted into a trie that is stored in place, and `build` then turns it into the automaton. Trie node $v$ becomes state $v$, so the nodes returned by `insert` are the states of the prefixes, and the clones are added after them.

* State $0$ is the empty string. Every state is an endpos class: its strings are the suffixes of its longest string with length in `(len[link[v]], len[v]]`.
* At most $2 \lvert T \rvert$ states, where $\lvert T \rvert \le \sum \lvert s \rvert + 1$ is the number of trie nodes. $O(\sigma \lvert T \rvert)$ time and memory with `ArrayNext`, since every state builds a table of size $\sigma$, and $O(\lvert T \rvert \log \sigma)$ time with `MapNext`.
* [`transition_graph(sam)`](AutomatonGraph.hpp) is the DAG whose paths from $0$ are the distinct substrings.

- `TransitionTable Next`: the transition table, which sets the alphabet, e.g. `Lower`.
- `std::vector<Next> next`: the trie before `build`, and the transitions after it. Every transition is stored, so `next[v].get(c)` is the same as `transition(v, c)`.
- `std::vector<int> link`: the suffix link, $-1$ for $0$, so [`link_tree(sam)`](AutomatonGraph.hpp) is the suffix-link tree (the suffix tree of the reversed strings). If only that tree of one string is needed, [SuffixTree](SuffixTree.hpp) on the reversed string builds the same tree from a suffix array, independent of the alphabet size.
- `std::vector<int> len`: the length of the longest string of $v$.
- `bool built`: whether `build` has been called.

> [!WARNING]
> `link` and `len` are empty before `build`, and `next` is only the trie. `transition` and `order` check `built` with `assert`, but members and functions that read them directly, such as `link_tree`, do not.

:::function{name="SuffixAutomaton"}

```cpp
SuffixAutomaton();
```

A suffix automaton with `built=false`, which is a trie with only node $0$.
:::

:::function[$O(1)$]{name="size, transition"}

```cpp
int size() const;
int transition(int v, const Char &c) const;
```

The number of states (or trie nodes before `build`), and the transition, $-1$ if absent. `transition` only after `build`.

> [!WARNING]
> A missing transition is $-1$, also in `next[v].get(c)`, not $0$ as in some ICPC templates. No transition goes to state $0$, so those use $0$ for none, e.g. `if (!next[p][c])`; port such code with `== -1`.

:::

:::function[$O(\lvert s \rvert)$ table accesses]{name="insert"}

```cpp
std::vector<int> insert(const auto &s);
```

Adds `s` to the trie and returns the node of each prefix, which is the state of the prefix after `build`. Only before `build`.

- `s`: any range of characters.
:::

:::function{name="build"}

```cpp
void build();
void build(const Trie<Next> &t);
std::vector<int> build(const auto &s);
```

Builds the automaton. Can be called only once.

- `build()`: of the strings inserted so far.
- `build(t)`: of the strings of the trie `t`, which replaces the trie of the automaton, so nothing may be inserted before. Node $v$ of `t` becomes state $v$.
- `build(s)`: `insert(s)`, then `build()`, and returns the state of each prefix of `s`.
:::

:::function[$O(\text{size})$]{name="order"}

```cpp
std::vector<int> order() const;
```

The states by increasing `len`, a topological order of both `link` and `next`. Loop over it in reverse to push values up the suffix links. Only after `build`.
:::

::::

## Examples

### Example: distinct substrings

```cpp
std::string s = "abab";
SuffixAutomaton<Lower> sam;
sam.build(s);
long long distinct = 0;
for (int v = 1; v < sam.size(); v++) distinct += sam.len[v] - sam.len[sam.link[v]];
assert(distinct == 7);
```

### Example: occurrences of every substring

The number of occurrences of the strings of $v$ is the number of prefixes whose state is in the subtree of $v$ in the link tree.

```cpp
std::string s = "abaab";
SuffixAutomaton<Lower> sam;
std::vector<int> pre = sam.build(s);
std::vector<int> cnt(sam.size());
for (int v : pre) cnt[v]++;
for (int v : sam.order() | std::views::reverse)
    if (v != 0) cnt[sam.link[v]] += cnt[v];
auto occurrences = [&](const std::string &t) {
    int v = 0;
    for (char c : t)
        if ((v = sam.transition(v, c)) == -1) return 0;
    return cnt[v];
};
assert(occurrences("ab") == 2 && occurrences("a") == 3 && occurrences("bb") == 0);
```

### Example: substrings common to all strings

Insert all strings, then build. The states that `insert` returns are still valid after `build`. Mark in each state which strings have a prefix in its subtree, with the link tree from `link_tree`.

```cpp
std::vector<std::string> ws{"abcab", "bcabc", "cabca"};
SuffixAutomaton<Lower> sam;
std::vector<std::vector<int>> pre;
for (auto &w : ws) pre.emplace_back(sam.insert(w));
sam.build();
std::vector<int> mask(sam.size());
for (int i = 0; i < std::ssize(ws); i++)
    for (int v : pre[i]) mask[v] |= 1 << i;
RootedTree t = link_tree(sam);
t.post_dfs([&](int v, int p) { if (p != -1) mask[p] |= mask[v]; });
int longest = 0;
for (int v = 1; v < sam.size(); v++)
    if (mask[v] == (1 << ws.size()) - 1) longest = std::max(longest, sam.len[v]);
assert(longest == 3); // "bca" and "cab"
```
