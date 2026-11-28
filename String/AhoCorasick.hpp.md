---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: String/Automaton.hpp
    title: Automaton
  - icon: ':heavy_check_mark:'
    path: String/Trie.hpp
    title: Trie
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/aoj/ALDS1_14_B_string_search_aho_corasick.test.cpp
    title: test/aoj/ALDS1_14_B_string_search_aho_corasick.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/string/aho_corasick.test.cpp
    title: test/library_checker/string/aho_corasick.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"String/AhoCorasick.hpp\"\n\n#line 2 \"String/Trie.hpp\"\n\
    \n#line 2 \"String/Automaton.hpp\"\n\n// transitions of one automaton state, -1\
    \ if absent\ntemplate<typename N>\nconcept NextTable = std::default_initializable<N>\
    \ && requires(N &n, const N &cn, typename N::Char c, int v) {\n    { cn.get(c)\
    \ } -> std::same_as<int>;\n    n.set(c, v);\n    cn.for_each([](typename N::Char,\
    \ int) {});\n};\n\n// characters in [base, base + K)\ntemplate<int K, int base\
    \ = 'a'>\nstruct ArrayNext {\n    using Char = int;\n    std::array<int, K> a;\n\
    \    ArrayNext() { a.fill(-1); }\n    int get(Char c) const { return a[c - base];\
    \ }\n    void set(Char c, int v) { a[c - base] = v; }\n    // f(c, v) in increasing\
    \ order of c\n    void for_each(auto f) const {\n        for (int i = 0; i < K;\
    \ i++)\n            if (a[i] != -1) f(base + i, a[i]);\n    }\n};\n\ntemplate<typename\
    \ Key = int>\nstruct MapNext {\n    using Char = Key;\n    std::map<Key, int>\
    \ m;\n    int get(const Key &c) const {\n        auto it = m.find(c);\n      \
    \  return it == m.end() ? -1 : it->second;\n    }\n    void set(const Key &c,\
    \ int v) { m[c] = v; }\n    // f(c, v) in increasing order of c\n    void for_each(auto\
    \ f) const {\n        for (auto &[c, v] : m) f(c, v);\n    }\n};\n\n// states\
    \ are 0..size()-1 with root 0, go(v, c) is the next state or -1\ntemplate<typename\
    \ A>\nconcept Automaton = requires(const A &a, int v, const typename A::Char &c)\
    \ {\n    { a.size() } -> std::same_as<int>;\n    { a.go(v, c) } -> std::same_as<int>;\n\
    };\n// link[v] is the fail / suffix link, -1 for the root\ntemplate<typename A>\n\
    concept LinkedAutomaton = Automaton<A> && requires(const A &a) {\n    { a.link\
    \ } -> std::convertible_to<const std::vector<int> &>;\n};\n// next[v] stores the\
    \ transitions of v\ntemplate<typename A>\nconcept TableAutomaton = Automaton<A>\
    \ && NextTable<std::ranges::range_value_t<decltype(A::next)>>;\n\nusing Lower\
    \ = ArrayNext<26, 'a'>;\nusing Upper = ArrayNext<26, 'A'>;\nusing Digit = ArrayNext<10,\
    \ '0'>;\n#line 4 \"String/Trie.hpp\"\n\n// node 0 is the root, and par[v] < v\
    \ for every other node\ntemplate<NextTable Next>\nstruct Trie {\n    using Char\
    \ = typename Next::Char;\n    std::vector<Next> next;\n    std::vector<int> par,\
    \ len;\n    Trie(): next(1), par{-1}, len{0} {}\n\n    int size() const { return\
    \ std::ssize(next); }\n    int go(int v, Char c) const { return next[v].get(c);\
    \ }\n    // the child of v by c, created if absent\n    int add(int v, Char c)\
    \ {\n        if (int u = go(v, c); u != -1) return u;\n        int u = size();\n\
    \        next[v].set(c, u);\n        next.emplace_back(), par.push_back(v), len.push_back(len[v]\
    \ + 1);\n        return u;\n    }\n    // returns the node of s\n    int insert(const\
    \ auto &s) {\n        int v = 0;\n        for (auto c : s) v = add(v, c);\n  \
    \      return v;\n    }\n    // the node of s, -1 if absent\n    int find(const\
    \ auto &s) const {\n        int v = 0;\n        for (auto c : s)\n           \
    \ if ((v = go(v, c)) == -1) break;\n        return v;\n    }\n};\nstatic_assert(TableAutomaton<Trie<Lower>>);\n\
    #line 4 \"String/AhoCorasick.hpp\"\n\n// full = false: next is the trie, go walks\
    \ up the links\n// full = true: next is the complete automaton, a missing transition\
    \ goes to 0,\n//     and u is a trie child of v iff par[u] == v\ntemplate<NextTable\
    \ Next, bool full = false>\nstruct AhoCorasick {\n    using Char = typename Next::Char;\n\
    \    std::vector<Next> next;\n    std::vector<int> par, len, link, order; // order\
    \ is BFS order\n    std::vector<int> word; // word[i] is the node of words[i]\n\
    \n    AhoCorasick(Trie<Next> t): next(std::move(t.next)), par(std::move(t.par)),\
    \ len(std::move(t.len)) {\n        build();\n    }\n    explicit AhoCorasick(const\
    \ auto &words) {\n        Trie<Next> t;\n        for (auto &w : words) word.push_back(t.insert(w));\n\
    \        next = std::move(t.next), par = std::move(t.par), len = std::move(t.len);\n\
    \        build();\n    }\n\n    int size() const { return std::ssize(next); }\n\
    \    int go(int v, const Char &c) const {\n        if constexpr (full) {\n   \
    \         int u = next[v].get(c);\n            return u == -1 ? 0 : u;\n     \
    \   } else {\n            for (; v != -1; v = link[v])\n                if (int\
    \ u = next[v].get(c); u != -1) return u;\n            return 0;\n        }\n \
    \   }\n\nprivate:\n    void build() {\n        link.assign(size(), -1), order\
    \ = {0};\n        for (int i = 0; i < size(); i++) {\n            int v = order[i];\n\
    \            next[v].for_each([&](const Char &c, int u) {\n                link[u]\
    \ = v == 0 ? 0 : go(link[v], c);\n                order.push_back(u);\n      \
    \      });\n            if constexpr (full) {\n                if (v == 0) continue;\n\
    \                Next t = next[link[v]];\n                next[v].for_each([&](const\
    \ Char &c, int u) { t.set(c, u); });\n                next[v] = std::move(t);\n\
    \            }\n        }\n    }\n};\nstatic_assert(LinkedAutomaton<AhoCorasick<Lower>>\
    \ && TableAutomaton<AhoCorasick<Lower, true>>);\n"
  code: "#pragma once\n\n#include \"Trie.hpp\"\n\n// full = false: next is the trie,\
    \ go walks up the links\n// full = true: next is the complete automaton, a missing\
    \ transition goes to 0,\n//     and u is a trie child of v iff par[u] == v\ntemplate<NextTable\
    \ Next, bool full = false>\nstruct AhoCorasick {\n    using Char = typename Next::Char;\n\
    \    std::vector<Next> next;\n    std::vector<int> par, len, link, order; // order\
    \ is BFS order\n    std::vector<int> word; // word[i] is the node of words[i]\n\
    \n    AhoCorasick(Trie<Next> t): next(std::move(t.next)), par(std::move(t.par)),\
    \ len(std::move(t.len)) {\n        build();\n    }\n    explicit AhoCorasick(const\
    \ auto &words) {\n        Trie<Next> t;\n        for (auto &w : words) word.push_back(t.insert(w));\n\
    \        next = std::move(t.next), par = std::move(t.par), len = std::move(t.len);\n\
    \        build();\n    }\n\n    int size() const { return std::ssize(next); }\n\
    \    int go(int v, const Char &c) const {\n        if constexpr (full) {\n   \
    \         int u = next[v].get(c);\n            return u == -1 ? 0 : u;\n     \
    \   } else {\n            for (; v != -1; v = link[v])\n                if (int\
    \ u = next[v].get(c); u != -1) return u;\n            return 0;\n        }\n \
    \   }\n\nprivate:\n    void build() {\n        link.assign(size(), -1), order\
    \ = {0};\n        for (int i = 0; i < size(); i++) {\n            int v = order[i];\n\
    \            next[v].for_each([&](const Char &c, int u) {\n                link[u]\
    \ = v == 0 ? 0 : go(link[v], c);\n                order.push_back(u);\n      \
    \      });\n            if constexpr (full) {\n                if (v == 0) continue;\n\
    \                Next t = next[link[v]];\n                next[v].for_each([&](const\
    \ Char &c, int u) { t.set(c, u); });\n                next[v] = std::move(t);\n\
    \            }\n        }\n    }\n};\nstatic_assert(LinkedAutomaton<AhoCorasick<Lower>>\
    \ && TableAutomaton<AhoCorasick<Lower, true>>);\n"
  dependsOn:
  - String/Trie.hpp
  - String/Automaton.hpp
  isVerificationFile: false
  path: String/AhoCorasick.hpp
  requiredBy: []
  timestamp: '2026-11-28 01:54:25+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/string/aho_corasick.test.cpp
  - test/aoj/ALDS1_14_B_string_search_aho_corasick.test.cpp
documentation_of: String/AhoCorasick.hpp
layout: document
title: Aho-Corasick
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
