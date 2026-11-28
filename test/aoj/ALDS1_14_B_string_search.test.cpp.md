---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: String/Automaton.hpp
    title: Automaton
  - icon: ':heavy_check_mark:'
    path: String/KMP.hpp
    title: KMP
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://onlinejudge.u-aizu.ac.jp/courses/lesson/1/ALDS1/14/ALDS1_14_B
    links:
    - https://onlinejudge.u-aizu.ac.jp/courses/lesson/1/ALDS1/14/ALDS1_14_B
  bundledCode: "#line 1 \"test/aoj/ALDS1_14_B_string_search.test.cpp\"\n#define PROBLEM\
    \ \"https://onlinejudge.u-aizu.ac.jp/courses/lesson/1/ALDS1/14/ALDS1_14_B\"\n\n\
    #include <cassert>\n#include <bits/stdc++.h>\n#line 2 \"String/KMP.hpp\"\n\n#line\
    \ 2 \"String/Automaton.hpp\"\n\n// transitions of one automaton state, -1 if absent\n\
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
    \        return res;\n    }\n};\nstatic_assert(LinkedAutomaton<KMP<>>);\n#line\
    \ 6 \"test/aoj/ALDS1_14_B_string_search.test.cpp\"\n\nint main() {\n    std::ios_base::sync_with_stdio(false);\n\
    \    std::cin.tie(0);\n\n    std::string t, p;\n    std::cin >> t >> p;\n    for\
    \ (int i : KMP(p).match(t)) std::cout << i << \"\\n\";\n}\n"
  code: "#define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/courses/lesson/1/ALDS1/14/ALDS1_14_B\"\
    \n\n#include <cassert>\n#include <bits/stdc++.h>\n#include \"String/KMP.hpp\"\n\
    \nint main() {\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\
    \n    std::string t, p;\n    std::cin >> t >> p;\n    for (int i : KMP(p).match(t))\
    \ std::cout << i << \"\\n\";\n}\n"
  dependsOn:
  - String/KMP.hpp
  - String/Automaton.hpp
  isVerificationFile: true
  path: test/aoj/ALDS1_14_B_string_search.test.cpp
  requiredBy: []
  timestamp: '2026-11-28 01:50:57+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/aoj/ALDS1_14_B_string_search.test.cpp
layout: document
redirect_from:
- /verify/test/aoj/ALDS1_14_B_string_search.test.cpp
- /verify/test/aoj/ALDS1_14_B_string_search.test.cpp.html
title: test/aoj/ALDS1_14_B_string_search.test.cpp
---
