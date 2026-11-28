---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: String/Automaton.hpp
    title: Automaton
  - icon: ':heavy_check_mark:'
    path: String/SuffixAutomaton.hpp
    title: Suffix Automaton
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
    IGNORE: ''
    IGNORE_IF_GCC: ''
    links:
    - https://www.luogu.com.cn/problem/P3804
  bundledCode: "#line 1 \"test/luogu/P3804_suffix_automaton.test.cpp\"\n#define PROBLEM\
    \ \"https://www.luogu.com.cn/problem/P3804\"\n#define IGNORE\n\n#include <cassert>\n\
    #include <bits/stdc++.h>\n#line 2 \"String/SuffixAutomaton.hpp\"\n\n#line 2 \"\
    String/Trie.hpp\"\n\n#line 2 \"String/Automaton.hpp\"\n\n// transitions of one\
    \ automaton state, -1 if absent\ntemplate<typename N>\nconcept NextTable = std::default_initializable<N>\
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
    \ res;\n    }\n};\nstatic_assert(LinkedAutomaton<SuffixAutomaton<Lower>> && TableAutomaton<SuffixAutomaton<Lower>>);\n\
    #line 7 \"test/luogu/P3804_suffix_automaton.test.cpp\"\n\nint main() {\n    std::ios_base::sync_with_stdio(false);\n\
    \    std::cin.tie(0);\n\n    std::string s;\n    std::cin >> s;\n    SuffixAutomaton<Lower>\
    \ sam;\n    std::vector<int> pre = sam.insert(s);\n    std::vector<long long>\
    \ cnt(sam.size());\n    for (int v : pre) cnt[v]++;\n    long long ans = 0;\n\
    \    for (int v : sam.order() | std::views::reverse) {\n        if (v == 0) continue;\n\
    \        if (cnt[v] > 1) ans = std::max(ans, cnt[v] * sam.len[v]);\n        cnt[sam.link[v]]\
    \ += cnt[v];\n    }\n    std::cout << ans << \"\\n\";\n}\n"
  code: "#define PROBLEM \"https://www.luogu.com.cn/problem/P3804\"\n#define IGNORE\n\
    \n#include <cassert>\n#include <bits/stdc++.h>\n#include \"String/SuffixAutomaton.hpp\"\
    \n\nint main() {\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\
    \n    std::string s;\n    std::cin >> s;\n    SuffixAutomaton<Lower> sam;\n  \
    \  std::vector<int> pre = sam.insert(s);\n    std::vector<long long> cnt(sam.size());\n\
    \    for (int v : pre) cnt[v]++;\n    long long ans = 0;\n    for (int v : sam.order()\
    \ | std::views::reverse) {\n        if (v == 0) continue;\n        if (cnt[v]\
    \ > 1) ans = std::max(ans, cnt[v] * sam.len[v]);\n        cnt[sam.link[v]] +=\
    \ cnt[v];\n    }\n    std::cout << ans << \"\\n\";\n}\n"
  dependsOn:
  - String/SuffixAutomaton.hpp
  - String/Trie.hpp
  - String/Automaton.hpp
  isVerificationFile: true
  path: test/luogu/P3804_suffix_automaton.test.cpp
  requiredBy: []
  timestamp: '2026-11-28 18:41:57+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/luogu/P3804_suffix_automaton.test.cpp
layout: document
redirect_from:
- /verify/test/luogu/P3804_suffix_automaton.test.cpp
- /verify/test/luogu/P3804_suffix_automaton.test.cpp.html
title: test/luogu/P3804_suffix_automaton.test.cpp
---
