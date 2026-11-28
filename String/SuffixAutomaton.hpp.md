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
    path: test/library_checker/string/number_of_substrings.test.cpp
    title: test/library_checker/string/number_of_substrings.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/luogu/P3804_suffix_automaton.test.cpp
    title: test/luogu/P3804_suffix_automaton.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/luogu/P6139_generalized_suffix_automaton.test.cpp
    title: test/luogu/P6139_generalized_suffix_automaton.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"String/SuffixAutomaton.hpp\"\n\n#line 2 \"String/Trie.hpp\"\
    \n\n#line 2 \"String/Automaton.hpp\"\n\n// transitions of one automaton state,\
    \ -1 if absent\ntemplate<typename N>\nconcept NextTable = std::default_initializable<N>\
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
    #line 4 \"String/SuffixAutomaton.hpp\"\n\n// generalized suffix automaton, state\
    \ 0 is the empty string\ntemplate<NextTable Next>\nstruct SuffixAutomaton {\n\
    \    using Char = typename Next::Char;\n    std::vector<Next> next;\n    std::vector<int>\
    \ link, len;\n    SuffixAutomaton(): next(1), link{-1}, len{0} {}\n\n    int size()\
    \ const { return std::ssize(next); }\n    int go(int v, const Char &c) const {\
    \ return next[v].get(c); }\n\n    // the state of (the longest string of last)\
    \ + c\n    int extend(int last, const Char &c) {\n        auto split = [&](int\
    \ p, int q) { // a clone of q with len[p] + 1, redirecting p and its links\n \
    \           int cl = size();\n            Next t = next[q];\n            next.push_back(std::move(t)),\
    \ link.push_back(link[q]), len.push_back(len[p] + 1);\n            link[q] = cl;\n\
    \            for (; p != -1 && go(p, c) == q; p = link[p]) next[p].set(c, cl);\n\
    \            return cl;\n        };\n        if (int q = go(last, c); q != -1)\
    \ return len[q] == len[last] + 1 ? q : split(last, q);\n        int cur = size(),\
    \ p = last;\n        next.emplace_back(), link.push_back(0), len.push_back(len[last]\
    \ + 1);\n        for (; p != -1 && go(p, c) == -1; p = link[p]) next[p].set(c,\
    \ cur);\n        if (p != -1) {\n            int q = go(p, c);\n            link[cur]\
    \ = len[q] == len[p] + 1 ? q : split(p, q);\n        }\n        return cur;\n\
    \    }\n    // adds s, returns the state of each prefix\n    std::vector<int>\
    \ insert(const auto &s) {\n        std::vector<int> res;\n        for (int v =\
    \ 0; auto c : s) res.push_back(v = extend(v, c));\n        return res;\n    }\n\
    \    // adds the strings of t, returns the state of each trie node\n    std::vector<int>\
    \ insert(const Trie<Next> &t) {\n        std::vector<int> res(t.size()), q{0};\n\
    \        for (int i = 0; i < std::ssize(q); i++)\n            t.next[q[i]].for_each([&](const\
    \ Char &c, int u) { res[u] = extend(res[q[i]], c), q.push_back(u); });\n     \
    \   return res;\n    }\n\n    // states in increasing order of len, a topological\
    \ order of both link and next\n    std::vector<int> order() const {\n        std::vector<int>\
    \ cnt(std::ranges::max(len) + 2), res(size());\n        for (int l : len) cnt[l\
    \ + 1]++;\n        std::partial_sum(cnt.begin(), cnt.end(), cnt.begin());\n  \
    \      for (int v = 0; v < size(); v++) res[cnt[len[v]]++] = v;\n        return\
    \ res;\n    }\n};\nstatic_assert(LinkedAutomaton<SuffixAutomaton<Lower>> && TableAutomaton<SuffixAutomaton<Lower>>);\n"
  code: "#pragma once\n\n#include \"Trie.hpp\"\n\n// generalized suffix automaton,\
    \ state 0 is the empty string\ntemplate<NextTable Next>\nstruct SuffixAutomaton\
    \ {\n    using Char = typename Next::Char;\n    std::vector<Next> next;\n    std::vector<int>\
    \ link, len;\n    SuffixAutomaton(): next(1), link{-1}, len{0} {}\n\n    int size()\
    \ const { return std::ssize(next); }\n    int go(int v, const Char &c) const {\
    \ return next[v].get(c); }\n\n    // the state of (the longest string of last)\
    \ + c\n    int extend(int last, const Char &c) {\n        auto split = [&](int\
    \ p, int q) { // a clone of q with len[p] + 1, redirecting p and its links\n \
    \           int cl = size();\n            Next t = next[q];\n            next.push_back(std::move(t)),\
    \ link.push_back(link[q]), len.push_back(len[p] + 1);\n            link[q] = cl;\n\
    \            for (; p != -1 && go(p, c) == q; p = link[p]) next[p].set(c, cl);\n\
    \            return cl;\n        };\n        if (int q = go(last, c); q != -1)\
    \ return len[q] == len[last] + 1 ? q : split(last, q);\n        int cur = size(),\
    \ p = last;\n        next.emplace_back(), link.push_back(0), len.push_back(len[last]\
    \ + 1);\n        for (; p != -1 && go(p, c) == -1; p = link[p]) next[p].set(c,\
    \ cur);\n        if (p != -1) {\n            int q = go(p, c);\n            link[cur]\
    \ = len[q] == len[p] + 1 ? q : split(p, q);\n        }\n        return cur;\n\
    \    }\n    // adds s, returns the state of each prefix\n    std::vector<int>\
    \ insert(const auto &s) {\n        std::vector<int> res;\n        for (int v =\
    \ 0; auto c : s) res.push_back(v = extend(v, c));\n        return res;\n    }\n\
    \    // adds the strings of t, returns the state of each trie node\n    std::vector<int>\
    \ insert(const Trie<Next> &t) {\n        std::vector<int> res(t.size()), q{0};\n\
    \        for (int i = 0; i < std::ssize(q); i++)\n            t.next[q[i]].for_each([&](const\
    \ Char &c, int u) { res[u] = extend(res[q[i]], c), q.push_back(u); });\n     \
    \   return res;\n    }\n\n    // states in increasing order of len, a topological\
    \ order of both link and next\n    std::vector<int> order() const {\n        std::vector<int>\
    \ cnt(std::ranges::max(len) + 2), res(size());\n        for (int l : len) cnt[l\
    \ + 1]++;\n        std::partial_sum(cnt.begin(), cnt.end(), cnt.begin());\n  \
    \      for (int v = 0; v < size(); v++) res[cnt[len[v]]++] = v;\n        return\
    \ res;\n    }\n};\nstatic_assert(LinkedAutomaton<SuffixAutomaton<Lower>> && TableAutomaton<SuffixAutomaton<Lower>>);\n"
  dependsOn:
  - String/Trie.hpp
  - String/Automaton.hpp
  isVerificationFile: false
  path: String/SuffixAutomaton.hpp
  requiredBy: []
  timestamp: '2026-11-28 18:41:57+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/string/number_of_substrings.test.cpp
  - test/luogu/P6139_generalized_suffix_automaton.test.cpp
  - test/luogu/P3804_suffix_automaton.test.cpp
documentation_of: String/SuffixAutomaton.hpp
layout: document
title: Suffix Automaton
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
