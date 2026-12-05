---
title: Aho-Corasick
documentation_of: ../../String/AhoCorasick.hpp
status: stable
---

The Aho-Corasick automaton of a set of words: a [Trie](Trie.hpp) with fail links, optionally with the complete transition table.

::::struct{name="AhoCorasick<Next, full>"}

```cpp
template<TransitionTable Next, bool full = false> struct AhoCorasick;
```

`transition(v, c)` is the transition of the automaton, i.e. the state of the longest suffix of (string of $v$) + `c` that is in the trie. `next` stores only some of the transitions, depending on `full`:

* `full = false`: `next` is the trie (the goto function), with no transitions to $0$ from the root. `transition` uses it and walks up the links for the rest, which is amortized $O(1)$ when reading a text in order.
* `full = true`: `next` is overwritten with every transition except those to $0$, so `transition` is $O(1)$ for any state: `next[v].get(c)` returning $-1$ means state $0$. The trie edges are still in `next`, but mixed with the other transitions: a transition `v -> u` is a trie edge iff `par[u] == v`.

So `next[v].get(c)`, if not $-1$, is always `transition(v, c)`, but a $-1$ does not mean that there is no transition: `transition` never returns $-1$.
* With one word $s$, state $i$ is the prefix of length $i$, `link` equals that of [KMP](KMP.hpp), and `transition` gives the same states as `KMP::transition`. So `full = true` is the KMP automaton.

- `TransitionTable Next`: the transition table, as in `Trie`.
- `bool full`: whether to build the complete transition table.
- `std::vector<Next> next`: the trie edges, or all transitions except those to $0$ with `full = true`; see above. [`transition_graph(ac)`](AutomatonGraph.hpp) gives the trie, or with `full = true` the automaton without the edges to $0$.
- `std::vector<int> par, len`: the trie parent and depth, as in `Trie`.
- `std::vector<int> link`: `link[v]` is the node of the longest proper suffix of the string of $v$ that is in the trie, $-1$ for the root. Its tree is the fail tree: [`link_tree(ac)`](AutomatonGraph.hpp).
- `std::vector<int> order`: the BFS order. `len` is non-decreasing, and `link[v]` and `par[v]` come before $v$.
- `std::vector<int> word`: `word[i]` is the node of the $i$-th word, only with the `words` constructor.

:::function{name="AhoCorasick"}

```cpp
AhoCorasick(Trie<Next> t);
explicit AhoCorasick(const auto &words);
```

$O(\sigma \sum \lvert s \rvert)$ to build with `ArrayNext`, since every node has a table of size $\sigma$, and $O(\sum \lvert s \rvert \log \sigma)$ with `MapNext` and `full = false`.

> [!WARNING]
> With `full = true` it takes $O(\sigma \sum \lvert s \rvert)$ time and memory, since every state copies the table of its link; avoid it with a large alphabet.

:::

:::function[$O(1)$]{name="size"}

```cpp
int size() const;
```

The number of states.
:::

:::function{name="transition"}

```cpp
int transition(int v, const Char &c) const;
```

The next state, never $-1$. Amortized $O(1)$ when reading a text in order with `full = false`, and $O(1)$ with `full = true`.
:::

::::

## Examples

### Example: occurrences of every word

Count the visits of each state while reading the text, then sum over the subtrees of the fail tree.

```cpp
std::vector<std::string> words{"a", "ab", "bab"};
std::string t = "abababa";
AhoCorasick<Lower> ac(words);
std::vector<int> cnt(ac.size());
for (int v = 0; char c : t) cnt[v = ac.transition(v, c)]++;
for (int v : ac.order | std::views::reverse)
    if (v != 0) cnt[ac.link[v]] += cnt[v];
// cnt[ac.word[i]] is the number of occurrences of words[i]: 4, 3, 2
```

### Example: building the trie yourself

Insert into a `Trie` first when the words come with data, then build.

```cpp
Trie<Lower> trie;
std::vector<int> score(1);
for (auto [w, x] : std::vector<std::pair<std::string, int>>{ {"he", 1}, {"she", 2}, {"his", 3} }) {
    int v = trie.insert(w);
    score.resize(trie.size());
    score[v] += x;
}
AhoCorasick<Lower> ac(std::move(trie));
for (int v : ac.order) // the total score of the words that are suffixes of v
    if (v != 0) score[v] += score[ac.link[v]];
```

### Example: DP over the KMP automaton

The number of strings of length $m$ over `a`-`z` that do not contain $s$, in $O(26 m \lvert s \rvert)$.

```cpp
std::string s = "aba";
int m = 5, n = s.size();
AhoCorasick<Lower, true> ac(std::vector{s});
std::vector<long long> dp(n + 1);
dp[0] = 1;
for (int step = 0; step < m; step++) {
    std::vector<long long> ndp(n + 1);
    for (int v = 0; v < n; v++)
        for (char c = 'a'; c <= 'z'; c++) ndp[ac.transition(v, c)] += dp[v];
    dp = ndp;
}
long long res = std::reduce(dp.begin(), dp.begin() + n);
```
