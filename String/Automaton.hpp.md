---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: String/AhoCorasick.hpp
    title: Aho-Corasick
  - icon: ':heavy_check_mark:'
    path: String/AutomatonGraph.hpp
    title: Automaton Graph
  - icon: ':heavy_check_mark:'
    path: String/KMP.hpp
    title: KMP
  - icon: ':heavy_check_mark:'
    path: String/PalindromicTree.hpp
    title: Palindromic Tree
  - icon: ':heavy_check_mark:'
    path: String/SuffixAutomaton.hpp
    title: Suffix Automaton
  - icon: ':heavy_check_mark:'
    path: String/Trie.hpp
    title: Trie
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/aoj/ALDS1_14_B_string_search.test.cpp
    title: test/aoj/ALDS1_14_B_string_search.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/aoj/ALDS1_14_B_string_search_aho_corasick.test.cpp
    title: test/aoj/ALDS1_14_B_string_search_aho_corasick.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/codeforces/932G_palindrome_partition.test.cpp
    title: test/codeforces/932G_palindrome_partition.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/data_structure/set_xor_min.test.cpp
    title: test/library_checker/data_structure/set_xor_min.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/string/aho_corasick.test.cpp
    title: test/library_checker/string/aho_corasick.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/string/eertree.test.cpp
    title: test/library_checker/string/eertree.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/string/number_of_substrings.test.cpp
    title: test/library_checker/string/number_of_substrings.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/luogu/P3804_suffix_automaton.test.cpp
    title: test/luogu/P3804_suffix_automaton.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/luogu/P5829_failure_tree.test.cpp
    title: test/luogu/P5829_failure_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/luogu/P6139_generalized_suffix_automaton.test.cpp
    title: test/luogu/P6139_generalized_suffix_automaton.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"String/Automaton.hpp\"\n\n// transitions of one automaton\
    \ state, -1 if absent\ntemplate<typename N>\nconcept NextTable = std::default_initializable<N>\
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
    \ '0'>;\n"
  code: "#pragma once\n\n// transitions of one automaton state, -1 if absent\ntemplate<typename\
    \ N>\nconcept NextTable = std::default_initializable<N> && requires(N &n, const\
    \ N &cn, typename N::Char c, int v) {\n    { cn.get(c) } -> std::same_as<int>;\n\
    \    n.set(c, v);\n    cn.for_each([](typename N::Char, int) {});\n};\n\n// characters\
    \ in [base, base + K)\ntemplate<int K, int base = 'a'>\nstruct ArrayNext {\n \
    \   using Char = int;\n    std::array<int, K> a;\n    ArrayNext() { a.fill(-1);\
    \ }\n    int get(Char c) const { return a[c - base]; }\n    void set(Char c, int\
    \ v) { a[c - base] = v; }\n    // f(c, v) in increasing order of c\n    void for_each(auto\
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
    \ Digit = ArrayNext<10, '0'>;\n"
  dependsOn: []
  isVerificationFile: false
  path: String/Automaton.hpp
  requiredBy:
  - String/AutomatonGraph.hpp
  - String/Trie.hpp
  - String/KMP.hpp
  - String/AhoCorasick.hpp
  - String/SuffixAutomaton.hpp
  - String/PalindromicTree.hpp
  timestamp: '2026-11-28 01:50:57+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/data_structure/set_xor_min.test.cpp
  - test/library_checker/string/aho_corasick.test.cpp
  - test/library_checker/string/eertree.test.cpp
  - test/library_checker/string/number_of_substrings.test.cpp
  - test/codeforces/932G_palindrome_partition.test.cpp
  - test/aoj/ALDS1_14_B_string_search.test.cpp
  - test/aoj/ALDS1_14_B_string_search_aho_corasick.test.cpp
  - test/luogu/P5829_failure_tree.test.cpp
  - test/luogu/P6139_generalized_suffix_automaton.test.cpp
  - test/luogu/P3804_suffix_automaton.test.cpp
documentation_of: String/Automaton.hpp
layout: document
title: Automaton
---

The common interface of the string automata, and the transition tables that set their alphabet.

## Concepts

```cpp
template<typename A> concept Automaton;         // Char, size(), go(v, c)
template<typename A> concept LinkedAutomaton;   // Automaton with link
template<typename A> concept TableAutomaton;    // Automaton with next
```

* States are $0, \dots$, `size() - 1`. `go(v, c)` is the next state, or $-1$ if there is none.
* `link[v]` is the fail / suffix link, $-1$ for the root. It always points to a state of a shorter string, so `link` is a tree rooted at $0$: [`link_tree`](AutomatonGraph.hpp.html) works on any `LinkedAutomaton`.
* `next[v]` is the `NextTable` of $v$: [`transition_graph`](AutomatonGraph.hpp.html) works on any `TableAutomaton`.

| | `Automaton` | `LinkedAutomaton` | `TableAutomaton` |
| --- | --- | --- | --- |
| [KMP](KMP.hpp.html) | yes | yes | no, `go` compares with the pattern |
| [Trie](Trie.hpp.html) | yes | no | yes |
| [AhoCorasick](AhoCorasick.hpp.html) | yes | yes | yes |
| [SuffixAutomaton](SuffixAutomaton.hpp.html) | yes | yes | yes |
| [PalindromicTree](PalindromicTree.hpp.html) | yes | yes | yes |

## Transition tables

The transitions of one state. Automata such as [Trie](Trie.hpp.html) take one as a template parameter, which sets both the alphabet and how transitions are stored.

```cpp
template<typename N> concept NextTable; // Char, get(c), set(c, v), for_each(f)
template<int K, int base = 'a'> struct ArrayNext; // characters in [base, base + K)
template<typename Key = int> struct MapNext;      // any characters, in a std::map
using Lower = ArrayNext<26, 'a'>;
using Upper = ArrayNext<26, 'A'>;
using Digit = ArrayNext<10, '0'>;
```

* Characters are passed as they are (e.g. `'c'`, not `2`), so you never subtract `'a'` yourself, and edges of [`transition_graph`](AutomatonGraph.hpp.html) carry the real characters.
* `get(c)` returns $-1$ if there is no transition. `ArrayNext` does not check that `c` is in range.
* `ArrayNext` is $O(1)$ per operation and uses $4K$ bytes per state. `MapNext` is $O(\log \sigma)$ and only stores the existing transitions; use it for large alphabets or integer strings.
* `for_each(f)` calls `f(c, v)` for every transition, in increasing order of `c`.

## Examples

### Example: a custom alphabet

Any struct with the same four members works, e.g. DNA strings with 4 entries per state instead of 26. The struct goes outside `main`, since a local class cannot have the template `for_each`.

```cpp
struct DNA {
    using Char = char;
    static int id(char c) { return std::string_view("ACGT").find(c); }
    std::array<int, 4> a{-1, -1, -1, -1};
    int get(char c) const { return a[id(c)]; }
    void set(char c, int v) { a[id(c)] = v; }
    void for_each(auto f) const {
        for (int i = 0; i < 4; i++)
            if (a[i] != -1) f("ACGT"[i], a[i]);
    }
};
static_assert(NextTable<DNA>);
```

```cpp
Trie<DNA> trie;
trie.insert(std::string("GATTACA"));
```

### Example: integer strings

```cpp
Trie<MapNext<int>> trie;
int v = trie.insert(std::vector<int>{1000000000, -5, 7});
```
