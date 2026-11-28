---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: String/AhoCorasick.hpp
    title: Aho-Corasick
  - icon: ':heavy_check_mark:'
    path: String/Automaton.hpp
    title: Automaton
  - icon: ':heavy_check_mark:'
    path: String/KMP.hpp
    title: KMP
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
    PROBLEM: https://onlinejudge.u-aizu.ac.jp/courses/lesson/1/ALDS1/14/ALDS1_14_B
    links:
    - https://onlinejudge.u-aizu.ac.jp/courses/lesson/1/ALDS1/14/ALDS1_14_B
  bundledCode: "#line 1 \"test/aoj/ALDS1_14_B_string_search_aho_corasick.test.cpp\"\
    \n#define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/courses/lesson/1/ALDS1/14/ALDS1_14_B\"\
    \n\n#include <cassert>\n#include <bits/stdc++.h>\n#line 2 \"String/AhoCorasick.hpp\"\
    \n\n#line 2 \"String/Trie.hpp\"\n\n#line 2 \"String/Automaton.hpp\"\n\n// transitions\
    \ of one automaton state, -1 if absent\ntemplate<typename N>\nconcept NextTable\
    \ = std::default_initializable<N> && requires(N &n, const N &cn, typename N::Char\
    \ c, int v) {\n    { cn.get(c) } -> std::same_as<int>;\n    n.set(c, v);\n   \
    \ cn.for_each([](typename N::Char, int) {});\n};\n\n// characters in [base, base\
    \ + K)\ntemplate<int K, int base = 'a'>\nstruct ArrayNext {\n    using Char =\
    \ int;\n    std::array<int, K> a;\n    ArrayNext() { a.fill(-1); }\n    int get(Char\
    \ c) const { return a[c - base]; }\n    void set(Char c, int v) { a[c - base]\
    \ = v; }\n    // f(c, v) in increasing order of c\n    void for_each(auto f) const\
    \ {\n        for (int i = 0; i < K; i++)\n            if (a[i] != -1) f(base +\
    \ i, a[i]);\n    }\n};\n\ntemplate<typename Key = int>\nstruct MapNext {\n   \
    \ using Char = Key;\n    std::map<Key, int> m;\n    int get(const Key &c) const\
    \ {\n        auto it = m.find(c);\n        return it == m.end() ? -1 : it->second;\n\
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
    \ 4 \"String/AhoCorasick.hpp\"\n\n// full = false: next is the trie, go walks\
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
    \ && TableAutomaton<AhoCorasick<Lower, true>>);\n#line 2 \"String/KMP.hpp\"\n\n\
    #line 4 \"String/KMP.hpp\"\n\n// states are matched lengths 0..n\n// link[i] is\
    \ the longest proper border of s[0, i), link[0] = -1\ntemplate<typename S = std::string>\n\
    struct KMP {\n    using Char = std::ranges::range_value_t<S>;\n    S s;\n    int\
    \ n;\n    std::vector<int> link;\n    KMP(const S &_s): s(_s), n(std::ssize(s)),\
    \ link(n + 1, -1) {\n        for (int i = 0; i < n; i++) {\n            int k\
    \ = link[i];\n            while (k != -1 && s[k] != s[i]) k = link[k];\n     \
    \       link[i + 1] = k + 1;\n        }\n    }\n\n    int size() const { return\
    \ n + 1; }\n    // the state after reading c in state st, n means a full match\n\
    \    int go(int st, const Char &c) const {\n        if (st == n) st = link[n];\n\
    \        while (st != -1 && s[st] != c) st = link[st];\n        return st + 1;\n\
    \    }\n    // starting positions of the occurrences of s in t\n    std::vector<int>\
    \ match(const auto &t) const {\n        assert(n > 0);\n        std::vector<int>\
    \ res;\n        for (int i = 0, st = 0; i < std::ssize(t); i++)\n            if\
    \ ((st = go(st, t[i])) == n) res.push_back(i - n + 1);\n        return res;\n\
    \    }\n};\nstatic_assert(LinkedAutomaton<KMP<>>);\n#line 7 \"test/aoj/ALDS1_14_B_string_search_aho_corasick.test.cpp\"\
    \n\nint main() {\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\
    \n    std::string t, p;\n    std::cin >> t >> p;\n    using Alnum = ArrayNext<'z'\
    \ - '0' + 1, '0'>;\n    AhoCorasick<Alnum, true> full(std::vector{p});\n    AhoCorasick<Alnum>\
    \ lazy(std::vector{p});\n    KMP kmp(p);\n    // with one word, both are the KMP\
    \ automaton\n    assert(full.link == kmp.link && lazy.link == kmp.link);\n   \
    \ int n = kmp.n;\n    for (int i = 0, a = 0, b = 0, c = 0; i < std::ssize(t);\
    \ i++) {\n        a = full.go(a, t[i]), b = lazy.go(b, t[i]), c = kmp.go(c, t[i]);\n\
    \        assert(a == b && a == c);\n        if (a == n) std::cout << i - n + 1\
    \ << \"\\n\";\n    }\n}\n"
  code: "#define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/courses/lesson/1/ALDS1/14/ALDS1_14_B\"\
    \n\n#include <cassert>\n#include <bits/stdc++.h>\n#include \"String/AhoCorasick.hpp\"\
    \n#include \"String/KMP.hpp\"\n\nint main() {\n    std::ios_base::sync_with_stdio(false);\n\
    \    std::cin.tie(0);\n\n    std::string t, p;\n    std::cin >> t >> p;\n    using\
    \ Alnum = ArrayNext<'z' - '0' + 1, '0'>;\n    AhoCorasick<Alnum, true> full(std::vector{p});\n\
    \    AhoCorasick<Alnum> lazy(std::vector{p});\n    KMP kmp(p);\n    // with one\
    \ word, both are the KMP automaton\n    assert(full.link == kmp.link && lazy.link\
    \ == kmp.link);\n    int n = kmp.n;\n    for (int i = 0, a = 0, b = 0, c = 0;\
    \ i < std::ssize(t); i++) {\n        a = full.go(a, t[i]), b = lazy.go(b, t[i]),\
    \ c = kmp.go(c, t[i]);\n        assert(a == b && a == c);\n        if (a == n)\
    \ std::cout << i - n + 1 << \"\\n\";\n    }\n}\n"
  dependsOn:
  - String/AhoCorasick.hpp
  - String/Trie.hpp
  - String/Automaton.hpp
  - String/KMP.hpp
  isVerificationFile: true
  path: test/aoj/ALDS1_14_B_string_search_aho_corasick.test.cpp
  requiredBy: []
  timestamp: '2026-11-28 01:54:25+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/aoj/ALDS1_14_B_string_search_aho_corasick.test.cpp
layout: document
redirect_from:
- /verify/test/aoj/ALDS1_14_B_string_search_aho_corasick.test.cpp
- /verify/test/aoj/ALDS1_14_B_string_search_aho_corasick.test.cpp.html
title: test/aoj/ALDS1_14_B_string_search_aho_corasick.test.cpp
---
