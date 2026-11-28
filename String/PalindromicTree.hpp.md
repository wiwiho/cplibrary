---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: String/Automaton.hpp
    title: Automaton
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/codeforces/932G_palindrome_partition.test.cpp
    title: test/codeforces/932G_palindrome_partition.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/string/eertree.test.cpp
    title: test/library_checker/string/eertree.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"String/PalindromicTree.hpp\"\n\n#line 2 \"String/Automaton.hpp\"\
    \n\n// transitions of one automaton state, -1 if absent\ntemplate<typename N>\n\
    concept NextTable = std::default_initializable<N> && requires(N &n, const N &cn,\
    \ typename N::Char c, int v) {\n    { cn.get(c) } -> std::same_as<int>;\n    n.set(c,\
    \ v);\n    cn.for_each([](typename N::Char, int) {});\n};\n\n// characters in\
    \ [base, base + K)\ntemplate<int K, int base = 'a'>\nstruct ArrayNext {\n    using\
    \ Char = int;\n    std::array<int, K> a;\n    ArrayNext() { a.fill(-1); }\n  \
    \  int get(Char c) const { return a[c - base]; }\n    void set(Char c, int v)\
    \ { a[c - base] = v; }\n    // f(c, v) in increasing order of c\n    void for_each(auto\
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
    \ && TableAutomaton<PalindromicTree<Lower>>);\n"
  code: "#pragma once\n\n#include \"Automaton.hpp\"\n\n// state 0 has len -1 (the\
    \ root), state 1 is the empty string with link 0\n// go(v, c) is c + (palindrome\
    \ of v) + c, and link[v] < v for v > 0\n// for v > 1: dif[v] = len[v] - len[link[v]],\
    \ slink[v] is the first of link[v], link[link[v]], ... with another dif\ntemplate<NextTable\
    \ Next>\nstruct PalindromicTree {\n    using Char = typename Next::Char;\n   \
    \ std::vector<Next> next;\n    std::vector<int> link, len, dif, slink;\n    std::vector<Char>\
    \ s;\n    int last = 1; // the longest palindromic suffix of s\n    PalindromicTree():\
    \ next(2), link{-1, 0}, len{-1, 0}, dif{0, 0}, slink{0, 0} {}\n\n    int size()\
    \ const { return std::ssize(next); }\n    int go(int v, const Char &c) const {\
    \ return next[v].get(c); }\n\n    // appends c, returns the longest palindromic\
    \ suffix\n    int add(const Char &c) {\n        s.push_back(c);\n        int i\
    \ = std::ssize(s) - 1;\n        auto fit = [&](int v) { return i - len[v] - 1\
    \ >= 0 && s[i - len[v] - 1] == c; };\n        int v = last;\n        while (!fit(v))\
    \ v = link[v];\n        if (int u = go(v, c); u != -1) return last = u;\n    \
    \    int w = 1;\n        if (v != 0) {\n            w = link[v];\n           \
    \ while (!fit(w)) w = link[w];\n            w = go(w, c);\n        }\n       \
    \ next.emplace_back(), link.push_back(w), len.push_back(len[v] + 2);\n       \
    \ dif.push_back(len.back() - len[w]), slink.push_back(dif.back() == dif[w] ? slink[w]\
    \ : w);\n        next[v].set(c, size() - 1);\n        return last = size() - 1;\n\
    \    }\n    // the nonempty palindromic suffixes of v form O(log n) series, longest\
    \ first\n    // f(u, d, k): the series is u, link[u], ... (k states) with lengths\
    \ len[u], len[u] - d, ..., and then slink[u]\n    void for_each_series(int v,\
    \ auto f) const {\n        for (; v > 1; v = slink[v]) f(v, dif[v], (len[v] -\
    \ len[slink[v]]) / dif[v]);\n    }\n    // appends s, returns the longest palindromic\
    \ suffix of each prefix\n    std::vector<int> insert(const auto &t) {\n      \
    \  std::vector<int> res;\n        for (auto c : t) res.push_back(add(c));\n  \
    \      return res;\n    }\n};\nstatic_assert(LinkedAutomaton<PalindromicTree<Lower>>\
    \ && TableAutomaton<PalindromicTree<Lower>>);\n"
  dependsOn:
  - String/Automaton.hpp
  isVerificationFile: false
  path: String/PalindromicTree.hpp
  requiredBy: []
  timestamp: '2026-11-28 02:25:12+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/string/eertree.test.cpp
  - test/codeforces/932G_palindrome_partition.test.cpp
documentation_of: String/PalindromicTree.hpp
layout: document
title: Palindromic Tree
---

The palindromic tree (eertree) of a string, built online: one state for every distinct palindromic substring.

```cpp
template<NextTable Next> struct PalindromicTree;
PalindromicTree();
int add(const Char &c); // appends c, returns the longest palindromic suffix
std::vector<int> insert(const auto &t); // appends t, returns add(c) for each c
void for_each_series(int v, auto f) const; // f(u, d, k) for each series of palindromic suffixes of v
```

* State $0$ has `len` $-1$ and is the root; state $1$ is the empty palindrome with `link[1]` $= 0$. So `link` is one tree rooted at $0$, and [`link_tree(pam)`](AutomatonGraph.hpp.html) works directly. The distinct nonempty palindromes are states $2, \dots$, `size() - 1`.
* `go(v, c)` is the palindrome `c + (palindrome of v) + c`; from state $0$ it is the single character `c`.
* `link[v]` is the longest proper palindromic suffix. New states are appended, so `link[v] < v` and `u > v` for every transition `v -> u`: loop over states in reverse to push values up the links.
* At most $\lvert s \rvert + 2$ states. $O(\lvert s \rvert)$ amortized time with `ArrayNext` (times $O(\log \sigma)$ with `MapNext`).
* The string is stored in `s`, and `last` is the state of its longest palindromic suffix. Only one string is supported.

## Series links

The nonempty palindromic suffixes of a palindrome $v$ (the states $v$, `link[v]`, ..., up to $1$) split into $O(\log \lvert v \rvert)$ series whose lengths are arithmetic progressions. This is the tool for DP over all palindromic suffixes, such as palindrome partition, in $O(n \log n)$.

* `dif[v]` $=$ `len[v] - len[link[v]]`, and `slink[v]` is the first state among `link[v]`, `link[link[v]]`, ... whose `dif` differs from `dif[v]`. Both are defined for $v \ge 2$.
* `for_each_series(v, f)` calls `f(u, d, k)` for each series, longest first: the states `u`, `link[u]`, ... ($k$ of them, the last one's link is `slink[u]`), with lengths `len[u]`, `len[u] - d`, ..., `len[u] - (k - 1) d`. The next series starts at `slink[u]`.
* The standard DP keeps a value `g[u]` per series top: when it is visited at position $i$, the series is the one of `link[u]` at position $i - d$ (which was the last time `link[u]` was visited) plus the shortest palindrome, so `g[u] = dp[i - (len[u] - (k - 1) d)]`, combined with `g[link[u]]` if $k > 1$. See the example below.

## Members

| Member | Description |
| --- | --- |
| `next[v]` | transitions |
| `link[v]` | longest proper palindromic suffix, $-1$ for $0$ |
| `len[v]` | length of the palindrome, $-1$ for $0$ |
| `dif[v]`, `slink[v]` | `len[v] - len[link[v]]`, and the series link |
| `s`, `last` | the string so far and its longest palindromic suffix |
| `size()` | number of states |
| `add(c)`, `insert(t)` | appends characters |
| `for_each_series(v, f)` | the series of palindromic suffixes of $v$ |

## Examples

### Example: occurrences of every palindrome

```cpp
std::string s = "abaaba";
PalindromicTree<Lower> pam;
std::vector<int> lst = pam.insert(s);
std::vector<int> cnt(pam.size());
for (int v : lst) cnt[v]++;
for (int v = pam.size() - 1; v > 1; v--) cnt[pam.link[v]] += cnt[v];
int distinct = pam.size() - 2; // a, b, aa, aba, baab, abaaba
assert(distinct == 6);
```

### Example: number of palindromic suffixes at each position

The number of nonempty palindromic suffixes of a state is its depth in the link tree, minus one for state $1$.

```cpp
std::string s = "aabaa";
PalindromicTree<Lower> pam;
std::vector<int> lst = pam.insert(s);
RootedTree t = link_tree(pam);
std::vector<int> num;
for (int v : lst) num.push_back(t.dpt[v] - 1);
assert((num == std::vector{1, 2, 1, 2, 3}));
```

### Example: minimum palindrome partition

`dp[i]` is the minimum number of palindromes that `s[0, i)` splits into.

```cpp
std::string s = "abaab";
int n = s.size();
PalindromicTree<Lower> pam;
std::vector<int> dp{0}, g;
for (int i = 1; i <= n; i++) {
    int v = pam.add(s[i - 1]);
    g.resize(pam.size());
    int best = INT_MAX;
    pam.for_each_series(v, [&](int u, int d, int k) {
        g[u] = dp[i - (pam.len[u] - (k - 1) * d)];
        if (k > 1) g[u] = std::min(g[u], g[pam.link[u]]);
        best = std::min(best, g[u]);
    });
    dp.push_back(best + 1);
}
assert(dp[n] == 2); // a + baab
```
