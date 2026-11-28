---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: String/Automaton.hpp
    title: Automaton
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/aoj/ALDS1_14_B_string_search.test.cpp
    title: test/aoj/ALDS1_14_B_string_search.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/aoj/ALDS1_14_B_string_search_aho_corasick.test.cpp
    title: test/aoj/ALDS1_14_B_string_search_aho_corasick.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/luogu/P5829_failure_tree.test.cpp
    title: test/luogu/P5829_failure_tree.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"String/KMP.hpp\"\n\n#line 2 \"String/Automaton.hpp\"\n\n\
    // transitions of one automaton state, -1 if absent\ntemplate<typename N>\nconcept\
    \ NextTable = std::default_initializable<N> && requires(N &n, const N &cn, typename\
    \ N::Char c, int v) {\n    { cn.get(c) } -> std::same_as<int>;\n    n.set(c, v);\n\
    \    cn.for_each([](typename N::Char, int) {});\n};\n\n// characters in [base,\
    \ base + K)\ntemplate<int K, int base = 'a'>\nstruct ArrayNext {\n    using Char\
    \ = int;\n    std::array<int, K> a;\n    ArrayNext() { a.fill(-1); }\n    int\
    \ get(Char c) const { return a[c - base]; }\n    void set(Char c, int v) { a[c\
    \ - base] = v; }\n    // f(c, v) in increasing order of c\n    void for_each(auto\
    \ f) const {\n        for (int i = 0; i < K; i++)\n            if (a[i] != -1)\
    \ f(base + i, a[i]);\n    }\n};\n\ntemplate<typename Key = int>\nstruct MapNext\
    \ {\n    using Char = Key;\n    std::map<Key, int> m;\n    int get(const Key &c)\
    \ const {\n        auto it = m.find(c);\n        return it == m.end() ? -1 : it->second;\n\
    \    }\n    void set(const Key &c, int v) { m[c] = v; }\n    // f(c, v) in increasing\
    \ order of c\n    void for_each(auto f) const {\n        for (auto &[c, v] : m)\
    \ f(c, v);\n    }\n};\n\n// states are 0..size()-1 with root 0, go(v, c) is the\
    \ next state or -1\ntemplate<typename A>\nconcept Automaton = requires(const A\
    \ &a, int v, const typename A::Char &c) {\n    { a.size() } -> std::same_as<int>;\n\
    \    { a.go(v, c) } -> std::same_as<int>;\n};\n// link[v] is the fail / suffix\
    \ link, -1 for the root\ntemplate<typename A>\nconcept LinkedAutomaton = Automaton<A>\
    \ && requires(const A &a) {\n    { a.link } -> std::convertible_to<const std::vector<int>\
    \ &>;\n};\n// next[v] stores the transitions of v\ntemplate<typename A>\nconcept\
    \ TableAutomaton = Automaton<A> && NextTable<std::ranges::range_value_t<decltype(A::next)>>;\n\
    \nusing Lower = ArrayNext<26, 'a'>;\nusing Upper = ArrayNext<26, 'A'>;\nusing\
    \ Digit = ArrayNext<10, '0'>;\n#line 4 \"String/KMP.hpp\"\n\n// states are matched\
    \ lengths 0..n\n// link[i] is the longest proper border of s[0, i), link[0] =\
    \ -1\ntemplate<typename S = std::string>\nstruct KMP {\n    using Char = std::ranges::range_value_t<S>;\n\
    \    S s;\n    int n;\n    std::vector<int> link;\n    KMP(const S &_s): s(_s),\
    \ n(std::ssize(s)), link(n + 1, -1) {\n        for (int i = 0; i < n; i++) {\n\
    \            int k = link[i];\n            while (k != -1 && s[k] != s[i]) k =\
    \ link[k];\n            link[i + 1] = k + 1;\n        }\n    }\n\n    int size()\
    \ const { return n + 1; }\n    // the state after reading c in state st, n means\
    \ a full match\n    int go(int st, const Char &c) const {\n        if (st == n)\
    \ st = link[n];\n        while (st != -1 && s[st] != c) st = link[st];\n     \
    \   return st + 1;\n    }\n    // starting positions of the occurrences of s in\
    \ t\n    std::vector<int> match(const auto &t) const {\n        assert(n > 0);\n\
    \        std::vector<int> res;\n        for (int i = 0, st = 0; i < std::ssize(t);\
    \ i++)\n            if ((st = go(st, t[i])) == n) res.push_back(i - n + 1);\n\
    \        return res;\n    }\n};\nstatic_assert(LinkedAutomaton<KMP<>>);\n"
  code: "#pragma once\n\n#include \"Automaton.hpp\"\n\n// states are matched lengths\
    \ 0..n\n// link[i] is the longest proper border of s[0, i), link[0] = -1\ntemplate<typename\
    \ S = std::string>\nstruct KMP {\n    using Char = std::ranges::range_value_t<S>;\n\
    \    S s;\n    int n;\n    std::vector<int> link;\n    KMP(const S &_s): s(_s),\
    \ n(std::ssize(s)), link(n + 1, -1) {\n        for (int i = 0; i < n; i++) {\n\
    \            int k = link[i];\n            while (k != -1 && s[k] != s[i]) k =\
    \ link[k];\n            link[i + 1] = k + 1;\n        }\n    }\n\n    int size()\
    \ const { return n + 1; }\n    // the state after reading c in state st, n means\
    \ a full match\n    int go(int st, const Char &c) const {\n        if (st == n)\
    \ st = link[n];\n        while (st != -1 && s[st] != c) st = link[st];\n     \
    \   return st + 1;\n    }\n    // starting positions of the occurrences of s in\
    \ t\n    std::vector<int> match(const auto &t) const {\n        assert(n > 0);\n\
    \        std::vector<int> res;\n        for (int i = 0, st = 0; i < std::ssize(t);\
    \ i++)\n            if ((st = go(st, t[i])) == n) res.push_back(i - n + 1);\n\
    \        return res;\n    }\n};\nstatic_assert(LinkedAutomaton<KMP<>>);\n"
  dependsOn:
  - String/Automaton.hpp
  isVerificationFile: false
  path: String/KMP.hpp
  requiredBy: []
  timestamp: '2026-11-28 01:50:57+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/aoj/ALDS1_14_B_string_search.test.cpp
  - test/aoj/ALDS1_14_B_string_search_aho_corasick.test.cpp
  - test/luogu/P5829_failure_tree.test.cpp
documentation_of: String/KMP.hpp
layout: document
title: KMP
---

The failure function of a pattern, viewed as an automaton whose state is the number of matched characters.

```cpp
template<typename S = std::string> struct KMP;
KMP(const S &s);
int go(int st, const Char &c) const; // the state after reading c
std::vector<int> match(const auto &t) const; // starting positions of s in t
```

* `S` can be any random access range compared with `==`, e.g. `std::vector<int>`; no alphabet is needed.
* States are $0, \dots, n$, where $n = \lvert s \rvert$. State $n$ is a full match, and `go` from it continues as if from `link[n]`.
* `link[i]` is the length of the longest proper border of `s[0, i)`, with `link[0]` $= -1$. Its tree is the border tree: [`link_tree(kmp)`](AutomatonGraph.hpp.html), rooted at $0$.
* $O(n)$ to build. `go` is amortized $O(1)$ when reading a text in order, and `match` is $O(\lvert t \rvert)$.
* `match` requires $n \ge 1$.
* For $O(1)$ `go` from any state (e.g. DP over the automaton), use [`AhoCorasick<Next, true>`](AhoCorasick.hpp.html) with the single word $s$; its states and `link` are the same.

## Members

| Member | Description |
| --- | --- |
| `s`, `n` | the pattern and its length |
| `link[i]` | the longest proper border of `s[0, i)`, $-1$ for $i = 0$ |
| `size()` | number of states, $n + 1$ |
| `go(st, c)` | the next state |
| `match(t)` | starting positions of the occurrences of `s` in `t` |

## Examples

### Example: occurrences and the shortest period

```cpp
std::string s = "abab", t = "abababab";
KMP kmp(s);
std::vector<int> pos = kmp.match(t); // {0, 2, 4}
int period = kmp.n - kmp.link[kmp.n]; // 2
```

### Example: occurrences of every prefix

The prefix of length $i$ occurs in $s$ once for every prefix of length $j$ having it as a border, i.e. for every $j$ in the subtree of $i$ in the border tree.

```cpp
std::string s = "aabaa";
KMP kmp(s);
std::vector<int> occ(kmp.size(), 1);
occ[0] = 0;
for (int i = kmp.n; i > 0; i--) occ[kmp.link[i]] += occ[i]; // link[i] < i
// occ[1] = 4 ("a"), occ[2] = 2 ("aa")
```

### Example: longest common border of two prefixes

Borders of a prefix are its proper ancestors in the border tree.

```cpp
std::string s = "aabaabaa";
KMP kmp(s);
RootedTree t = link_tree(kmp);
SparseTableLCA lca(t);
auto common_border = [&](int p, int q) { return lca.lca(kmp.link[p], kmp.link[q]); };
assert(common_border(5, 8) == 2);
```
