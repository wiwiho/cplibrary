---
title: Aho-Corasick
documentation_of: ../../String/AhoCorasick.hpp
---

The Aho-Corasick automaton of a set of words: a [Trie](Trie.hpp.html) with fail links, optionally with the complete transition table.

```cpp
template<NextTable Next, bool full = false> struct AhoCorasick;
AhoCorasick(Trie<Next> t);
explicit AhoCorasick(const auto &words); // word[i] is the node of words[i]
int go(int v, const Char &c) const; // the next state, never -1
```

* `link[v]` is the node of the longest proper suffix of the string of $v$ that is in the trie, $-1$ for the root. Its tree is the fail tree: [`link_tree(ac)`](AutomatonGraph.hpp.html).
* `full = false`: `next` is the trie. `go` walks up the links, which is amortized $O(1)$ when reading a text in order. $O(\sum \lvert s \rvert)$ to build, times $O(\log \sigma)$ with `MapNext`.
* `full = true`: `next` is overwritten with the complete automaton, so `go` is $O(1)$ for any state. A missing transition (`get` returning $-1$) means state $0$, and `u` is a trie child of `v` iff `par[u] == v`. $O(\sigma \sum \lvert s \rvert)$ time and memory to build, since every state copies the table of its link; avoid it with a large alphabet.
* With one word $s$, state $i$ is the prefix of length $i$, `link` equals that of [KMP](KMP.hpp.html), and `go` gives the same states as `KMP::go`. So `full = true` is the KMP automaton.
* [`transition_graph(ac)`](AutomatonGraph.hpp.html) gives the trie, or with `full = true` the automaton without the edges to $0$.

## Members

| Member | Description |
| --- | --- |
| `next[v]` | trie edges, or all transitions with `full = true` |
| `par[v]`, `len[v]` | trie parent and depth, as in `Trie` |
| `link[v]` | fail link, $-1$ for the root |
| `order` | BFS order: `len` is non-decreasing, and `link[v]` and `par[v]` come before $v$ |
| `word[i]` | node of the $i$-th word, only with the `words` constructor |
| `size()` | number of states |
| `go(v, c)` | the next state |

## Examples

### Example: occurrences of every word

Count the visits of each state while reading the text, then sum over the subtrees of the fail tree.

```cpp
std::vector<std::string> words{"a", "ab", "bab"};
std::string t = "abababa";
AhoCorasick<Lower> ac(words);
std::vector<int> cnt(ac.size());
for (int v = 0; char c : t) cnt[v = ac.go(v, c)]++;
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
        for (char c = 'a'; c <= 'z'; c++) ndp[ac.go(v, c)] += dp[v];
    dp = ndp;
}
long long res = std::reduce(dp.begin(), dp.begin() + n);
```
