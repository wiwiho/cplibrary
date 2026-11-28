---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: String/Automaton.hpp
    title: Automaton
  - icon: ':heavy_check_mark:'
    path: String/PalindromicTree.hpp
    title: Palindromic Tree
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/eertree
    links:
    - https://judge.yosupo.jp/problem/eertree
  bundledCode: "#line 1 \"test/library_checker/string/eertree.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/eertree\"\n\n#include <cassert>\n\
    #include <bits/stdc++.h>\n#line 2 \"String/PalindromicTree.hpp\"\n\n#line 2 \"\
    String/Automaton.hpp\"\n\n// transitions of one automaton state, -1 if absent\n\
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
    \ Digit = ArrayNext<10, '0'>;\n#line 4 \"String/PalindromicTree.hpp\"\n\n// state\
    \ 0 has len -1 (the root), state 1 is the empty string with link 0\n// go(v, c)\
    \ is c + (palindrome of v) + c, and link[v] < v for v > 0\n// for v > 1: dif[v]\
    \ = len[v] - len[link[v]], slink[v] is the first of link[v], link[link[v]], ...\
    \ with another dif\ntemplate<NextTable Next>\nstruct PalindromicTree {\n    using\
    \ Char = typename Next::Char;\n    std::vector<Next> next;\n    std::vector<int>\
    \ link, len, dif, slink;\n    std::vector<Char> s;\n    int last = 1; // the longest\
    \ palindromic suffix of s\n    PalindromicTree(): next(2), link{-1, 0}, len{-1,\
    \ 0}, dif{0, 0}, slink{0, 0} {}\n\n    int size() const { return std::ssize(next);\
    \ }\n    int go(int v, const Char &c) const { return next[v].get(c); }\n\n   \
    \ // appends c, returns the longest palindromic suffix\n    int add(const Char\
    \ &c) {\n        s.push_back(c);\n        int i = std::ssize(s) - 1;\n       \
    \ auto fit = [&](int v) { return i - len[v] - 1 >= 0 && s[i - len[v] - 1] == c;\
    \ };\n        int v = last;\n        while (!fit(v)) v = link[v];\n        if\
    \ (int u = go(v, c); u != -1) return last = u;\n        int w = 1;\n        if\
    \ (v != 0) {\n            w = link[v];\n            while (!fit(w)) w = link[w];\n\
    \            w = go(w, c);\n        }\n        next.emplace_back(), link.push_back(w),\
    \ len.push_back(len[v] + 2);\n        dif.push_back(len.back() - len[w]), slink.push_back(dif.back()\
    \ == dif[w] ? slink[w] : w);\n        next[v].set(c, size() - 1);\n        return\
    \ last = size() - 1;\n    }\n    // the nonempty palindromic suffixes of v form\
    \ O(log n) series, longest first\n    // f(u, d, k): the series is u, link[u],\
    \ ... (k states) with lengths len[u], len[u] - d, ..., and then slink[u]\n   \
    \ void for_each_series(int v, auto f) const {\n        for (; v > 1; v = slink[v])\
    \ f(v, dif[v], (len[v] - len[slink[v]]) / dif[v]);\n    }\n    // appends s, returns\
    \ the longest palindromic suffix of each prefix\n    std::vector<int> insert(const\
    \ auto &t) {\n        std::vector<int> res;\n        for (auto c : t) res.push_back(add(c));\n\
    \        return res;\n    }\n};\nstatic_assert(LinkedAutomaton<PalindromicTree<Lower>>\
    \ && TableAutomaton<PalindromicTree<Lower>>);\n#line 6 \"test/library_checker/string/eertree.test.cpp\"\
    \n\nint main() {\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\
    \n    std::string s;\n    std::cin >> s;\n    PalindromicTree<Lower> pam;\n  \
    \  std::vector<int> lst = pam.insert(s);\n    // the problem numbers ODD = -1,\
    \ EVEN = 0, the others by first occurrence: ours minus one\n    std::vector<int>\
    \ par(pam.size());\n    for (int v = 0; v < pam.size(); v++) pam.next[v].for_each([&](char,\
    \ int u) { par[u] = v; });\n    std::cout << pam.size() - 2 << \"\\n\";\n    for\
    \ (int v = 2; v < pam.size(); v++) std::cout << par[v] - 1 << \" \" << pam.link[v]\
    \ - 1 << \"\\n\";\n    for (int i = 0; i < std::ssize(s); i++) std::cout << lst[i]\
    \ - 1 << \" \\n\"[i + 1 == std::ssize(s)];\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/eertree\"\n\n#include <cassert>\n\
    #include <bits/stdc++.h>\n#include \"String/PalindromicTree.hpp\"\n\nint main()\
    \ {\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\n    std::string\
    \ s;\n    std::cin >> s;\n    PalindromicTree<Lower> pam;\n    std::vector<int>\
    \ lst = pam.insert(s);\n    // the problem numbers ODD = -1, EVEN = 0, the others\
    \ by first occurrence: ours minus one\n    std::vector<int> par(pam.size());\n\
    \    for (int v = 0; v < pam.size(); v++) pam.next[v].for_each([&](char, int u)\
    \ { par[u] = v; });\n    std::cout << pam.size() - 2 << \"\\n\";\n    for (int\
    \ v = 2; v < pam.size(); v++) std::cout << par[v] - 1 << \" \" << pam.link[v]\
    \ - 1 << \"\\n\";\n    for (int i = 0; i < std::ssize(s); i++) std::cout << lst[i]\
    \ - 1 << \" \\n\"[i + 1 == std::ssize(s)];\n}\n"
  dependsOn:
  - String/PalindromicTree.hpp
  - String/Automaton.hpp
  isVerificationFile: true
  path: test/library_checker/string/eertree.test.cpp
  requiredBy: []
  timestamp: '2026-11-28 02:49:39+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/library_checker/string/eertree.test.cpp
layout: document
redirect_from:
- /verify/test/library_checker/string/eertree.test.cpp
- /verify/test/library_checker/string/eertree.test.cpp.html
title: test/library_checker/string/eertree.test.cpp
---
