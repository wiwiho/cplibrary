---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: String/Automaton.hpp
    title: Automaton
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: String/AhoCorasick.hpp
    title: Aho-Corasick
  - icon: ':heavy_check_mark:'
    path: String/SuffixAutomaton.hpp
    title: Suffix Automaton
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/aoj/ALDS1_14_B_string_search_aho_corasick.test.cpp
    title: test/aoj/ALDS1_14_B_string_search_aho_corasick.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/data_structure/set_xor_min.test.cpp
    title: test/library_checker/data_structure/set_xor_min.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/string/aho_corasick.test.cpp
    title: test/library_checker/string/aho_corasick.test.cpp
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
  bundledCode: "#line 2 \"String/Trie.hpp\"\n\n#line 2 \"String/Automaton.hpp\"\n\n\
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
    \ Digit = ArrayNext<10, '0'>;\n#line 4 \"String/Trie.hpp\"\n\n// node 0 is the\
    \ root, and par[v] < v for every other node\ntemplate<NextTable Next>\nstruct\
    \ Trie {\n    using Char = typename Next::Char;\n    std::vector<Next> next;\n\
    \    std::vector<int> par, len;\n    Trie(): next(1), par{-1}, len{0} {}\n\n \
    \   int size() const { return std::ssize(next); }\n    int go(int v, Char c) const\
    \ { return next[v].get(c); }\n    // the child of v by c, created if absent\n\
    \    int add(int v, Char c) {\n        if (int u = go(v, c); u != -1) return u;\n\
    \        int u = size();\n        next[v].set(c, u);\n        next.emplace_back(),\
    \ par.push_back(v), len.push_back(len[v] + 1);\n        return u;\n    }\n   \
    \ // returns the node of s\n    int insert(const auto &s) {\n        int v = 0;\n\
    \        for (auto c : s) v = add(v, c);\n        return v;\n    }\n    // the\
    \ node of s, -1 if absent\n    int find(const auto &s) const {\n        int v\
    \ = 0;\n        for (auto c : s)\n            if ((v = go(v, c)) == -1) break;\n\
    \        return v;\n    }\n};\nstatic_assert(TableAutomaton<Trie<Lower>>);\n"
  code: "#pragma once\n\n#include \"Automaton.hpp\"\n\n// node 0 is the root, and\
    \ par[v] < v for every other node\ntemplate<NextTable Next>\nstruct Trie {\n \
    \   using Char = typename Next::Char;\n    std::vector<Next> next;\n    std::vector<int>\
    \ par, len;\n    Trie(): next(1), par{-1}, len{0} {}\n\n    int size() const {\
    \ return std::ssize(next); }\n    int go(int v, Char c) const { return next[v].get(c);\
    \ }\n    // the child of v by c, created if absent\n    int add(int v, Char c)\
    \ {\n        if (int u = go(v, c); u != -1) return u;\n        int u = size();\n\
    \        next[v].set(c, u);\n        next.emplace_back(), par.push_back(v), len.push_back(len[v]\
    \ + 1);\n        return u;\n    }\n    // returns the node of s\n    int insert(const\
    \ auto &s) {\n        int v = 0;\n        for (auto c : s) v = add(v, c);\n  \
    \      return v;\n    }\n    // the node of s, -1 if absent\n    int find(const\
    \ auto &s) const {\n        int v = 0;\n        for (auto c : s)\n           \
    \ if ((v = go(v, c)) == -1) break;\n        return v;\n    }\n};\nstatic_assert(TableAutomaton<Trie<Lower>>);\n"
  dependsOn:
  - String/Automaton.hpp
  isVerificationFile: false
  path: String/Trie.hpp
  requiredBy:
  - String/AhoCorasick.hpp
  - String/SuffixAutomaton.hpp
  timestamp: '2026-11-28 01:50:57+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/data_structure/set_xor_min.test.cpp
  - test/library_checker/string/aho_corasick.test.cpp
  - test/library_checker/string/number_of_substrings.test.cpp
  - test/aoj/ALDS1_14_B_string_search_aho_corasick.test.cpp
  - test/luogu/P6139_generalized_suffix_automaton.test.cpp
  - test/luogu/P3804_suffix_automaton.test.cpp
documentation_of: String/Trie.hpp
layout: document
title: Trie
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
