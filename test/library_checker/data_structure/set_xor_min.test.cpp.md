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
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/set_xor_min
    links:
    - https://judge.yosupo.jp/problem/set_xor_min
  bundledCode: "#line 1 \"test/library_checker/data_structure/set_xor_min.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/set_xor_min\"\n\n#include\
    \ <cassert>\n#include <bits/stdc++.h>\n#line 2 \"String/Trie.hpp\"\n\n#line 2\
    \ \"String/Automaton.hpp\"\n\n// transitions of one automaton state, -1 if absent\n\
    template<typename N>\nconcept NextTable = std::default_initializable<N> && requires(N\
    \ &n, const N &cn, typename N::Char c, int v) {\n    { cn.get(c) } -> std::same_as<int>;\n\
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
    \        return v;\n    }\n};\nstatic_assert(TableAutomaton<Trie<Lower>>);\n#line\
    \ 6 \"test/library_checker/data_structure/set_xor_min.test.cpp\"\n\nint main()\
    \ {\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\n    static\
    \ constexpr int B = 30;\n    auto bits = [](int x) {\n        return std::views::iota(0,\
    \ B) | std::views::transform([x](int i) { return x >> (B - 1 - i) & 1; });\n \
    \   };\n    Trie<ArrayNext<2, 0>> trie;\n    std::vector<int> cnt(1);\n    int\
    \ q;\n    std::cin >> q;\n    while (q--) {\n        int t, x;\n        std::cin\
    \ >> t >> x;\n        if (t == 2) {\n            int v = 0, res = 0;\n       \
    \     for (int b : bits(x)) {\n                int u = trie.go(v, b);\n      \
    \          if (u == -1 || cnt[u] == 0) u = trie.go(v, b ^ 1), res = res << 1 |\
    \ 1;\n                else res <<= 1;\n                v = u;\n            }\n\
    \            std::cout << res << \"\\n\";\n            continue;\n        }\n\
    \        int v = trie.find(bits(x));\n        if ((t == 0) == (v != -1 && cnt[v]\
    \ > 0)) continue;\n        v = trie.insert(bits(x));\n        cnt.resize(trie.size());\n\
    \        for (int d = t == 0 ? 1 : -1; v != -1; v = trie.par[v]) cnt[v] += d;\n\
    \    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/set_xor_min\"\n\n#include\
    \ <cassert>\n#include <bits/stdc++.h>\n#include \"String/Trie.hpp\"\n\nint main()\
    \ {\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\n    static\
    \ constexpr int B = 30;\n    auto bits = [](int x) {\n        return std::views::iota(0,\
    \ B) | std::views::transform([x](int i) { return x >> (B - 1 - i) & 1; });\n \
    \   };\n    Trie<ArrayNext<2, 0>> trie;\n    std::vector<int> cnt(1);\n    int\
    \ q;\n    std::cin >> q;\n    while (q--) {\n        int t, x;\n        std::cin\
    \ >> t >> x;\n        if (t == 2) {\n            int v = 0, res = 0;\n       \
    \     for (int b : bits(x)) {\n                int u = trie.go(v, b);\n      \
    \          if (u == -1 || cnt[u] == 0) u = trie.go(v, b ^ 1), res = res << 1 |\
    \ 1;\n                else res <<= 1;\n                v = u;\n            }\n\
    \            std::cout << res << \"\\n\";\n            continue;\n        }\n\
    \        int v = trie.find(bits(x));\n        if ((t == 0) == (v != -1 && cnt[v]\
    \ > 0)) continue;\n        v = trie.insert(bits(x));\n        cnt.resize(trie.size());\n\
    \        for (int d = t == 0 ? 1 : -1; v != -1; v = trie.par[v]) cnt[v] += d;\n\
    \    }\n}\n"
  dependsOn:
  - String/Trie.hpp
  - String/Automaton.hpp
  isVerificationFile: true
  path: test/library_checker/data_structure/set_xor_min.test.cpp
  requiredBy: []
  timestamp: '2026-11-28 01:50:57+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/library_checker/data_structure/set_xor_min.test.cpp
layout: document
redirect_from:
- /verify/test/library_checker/data_structure/set_xor_min.test.cpp
- /verify/test/library_checker/data_structure/set_xor_min.test.cpp.html
title: test/library_checker/data_structure/set_xor_min.test.cpp
---
