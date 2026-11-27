---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: String/SuffixArray.hpp
    title: Suffix Array
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/library_checker/string/number_of_substrings_suffix_tree.test.cpp
    title: test/library_checker/string/number_of_substrings_suffix_tree.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"String/SuffixTree.hpp\"\n\n#line 2 \"String/SuffixArray.hpp\"\
    \n\n// SA-IS, s[n - 1] = 0 must be the unique minimum and the others >= 1\ninline\
    \ std::vector<int> sa_is(const std::vector<int> &s) {\n    const int n = std::ssize(s),\
    \ z = std::ranges::max(s) + 1;\n    if (n == 1) return {0};\n    std::vector<int>\
    \ c(z), sa(n);\n    for (int x : s) c[x]++;\n    std::partial_sum(c.begin(), c.end(),\
    \ c.begin());\n    std::vector<bool> t(n); // S-type\n    t[n - 1] = true;\n \
    \   for (int i = n - 2; i >= 0; i--) t[i] = s[i] == s[i + 1] ? t[i + 1] : s[i]\
    \ < s[i + 1];\n    auto is_lms = std::views::filter([&t](int x) { return x &&\
    \ t[x] && !t[x - 1]; });\n    auto induce = [&] {\n        for (auto x = c; int\
    \ y : sa)\n            if (y-- && !t[y]) sa[x[s[y] - 1]++] = y;\n        for (auto\
    \ x = c; int y : sa | std::views::reverse)\n            if (y-- && t[y]) sa[--x[s[y]]]\
    \ = y;\n    };\n    std::vector<int> lms, q(n);\n    for (auto x = c; int i :\
    \ std::views::iota(0, n) | is_lms) {\n        q[i] = std::ssize(lms);\n      \
    \  lms.push_back(sa[--x[s[i]]] = i);\n    }\n    induce();\n    std::vector<int>\
    \ ns(lms.size());\n    for (int j = -1, nz = 0; int i : sa | is_lms) {\n     \
    \   if (j >= 0) {\n            int len = std::min({n - i, n - j, lms[q[i] + 1]\
    \ - i});\n            ns[q[i]] = nz += std::lexicographical_compare(s.begin()\
    \ + j, s.begin() + j + len,\n                    s.begin() + i, s.begin() + i\
    \ + len);\n        }\n        j = i;\n    }\n    std::ranges::fill(sa, 0);\n \
    \   for (auto x = c; int y : sa_is(ns) | std::views::reverse)\n        y = lms[y],\
    \ sa[--x[s[y]]] = y;\n    induce();\n    return sa;\n}\n\n// s is any random access\
    \ range compared with <\nstruct SuffixArray {\n    int n;\n    // sa[i]: the i-th\
    \ smallest suffix, rank[sa[i]] = i, lcp[i] = lcp of suffixes sa[i] and sa[i +\
    \ 1]\n    std::vector<int> sa, rank, lcp;\n    SuffixArray(const auto &s): n(std::ssize(s)),\
    \ rank(n), lcp(std::max(n - 1, 0)) {\n        std::vector<int> t(n + 1);\n   \
    \     if constexpr (std::same_as<std::ranges::range_value_t<decltype(s)>, char>)\
    \ {\n            for (int i = 0; i < n; i++) t[i] = s[i] - CHAR_MIN + 1;\n   \
    \     } else {\n            std::vector v(std::ranges::begin(s), std::ranges::end(s));\n\
    \            std::ranges::sort(v);\n            v.erase(std::ranges::unique(v).begin(),\
    \ v.end());\n            for (int i = 0; i < n; i++) t[i] = std::ranges::lower_bound(v,\
    \ s[i]) - v.begin() + 1;\n        }\n        sa = sa_is(t);\n        sa.erase(sa.begin());\n\
    \        for (int i = 0; i < n; i++) rank[sa[i]] = i;\n        for (int i = 0,\
    \ h = 0; i < n; i++) {\n            if (rank[i] == n - 1) { h = 0; continue; }\n\
    \            int j = sa[rank[i] + 1];\n            while (i + h < n && j + h <\
    \ n && s[i + h] == s[j + h]) h++;\n            lcp[rank[i]] = h;\n           \
    \ if (h > 0) h--;\n        }\n    }\n};\n#line 4 \"String/SuffixTree.hpp\"\n\n\
    // the compressed trie of the suffixes of s, where every suffix ends at a node\n\
    // the same tree as the link tree of the suffix automaton of reversed s\nstruct\
    \ SuffixTree {\n    // node 0 is the root, par[0] = -1, len[v] is the length of\
    \ the string of v\n    // the suffixes in the subtree of v are sa[lo[v], hi[v]),\
    \ so the string of v is s[sa[lo[v]], sa[lo[v]] + len[v])\n    // suf[i] is the\
    \ node of suffix i\n    std::vector<int> par, len, lo, hi, suf;\n    SuffixTree(const\
    \ SuffixArray &sa): par{-1}, len{0}, lo{0}, hi{sa.n}, suf(sa.n) {\n        auto\
    \ add = [&](int p, int l, int from) {\n            par.push_back(p), len.push_back(l),\
    \ lo.push_back(from), hi.push_back(sa.n);\n            return size() - 1;\n  \
    \      };\n        std::vector<int> stk{0}; // the path to the last suffix\n \
    \       for (int i = 0; i < sa.n; i++) {\n            if (i > 0) {\n         \
    \       int h = sa.lcp[i - 1], x = -1;\n                while (len[stk.back()]\
    \ > h) x = stk.back(), stk.pop_back(), hi[x] = i;\n                if (len[stk.back()]\
    \ < h) { // split the edge to x\n                    int w = add(stk.back(), h,\
    \ lo[x]);\n                    par[x] = w, stk.push_back(w);\n               \
    \ }\n            }\n            stk.push_back(suf[sa.sa[i]] = add(stk.back(),\
    \ sa.n - sa.sa[i], i));\n        }\n    }\n    int size() const { return std::ssize(par);\
    \ }\n};\n"
  code: "#pragma once\n\n#include \"SuffixArray.hpp\"\n\n// the compressed trie of\
    \ the suffixes of s, where every suffix ends at a node\n// the same tree as the\
    \ link tree of the suffix automaton of reversed s\nstruct SuffixTree {\n    //\
    \ node 0 is the root, par[0] = -1, len[v] is the length of the string of v\n \
    \   // the suffixes in the subtree of v are sa[lo[v], hi[v]), so the string of\
    \ v is s[sa[lo[v]], sa[lo[v]] + len[v])\n    // suf[i] is the node of suffix i\n\
    \    std::vector<int> par, len, lo, hi, suf;\n    SuffixTree(const SuffixArray\
    \ &sa): par{-1}, len{0}, lo{0}, hi{sa.n}, suf(sa.n) {\n        auto add = [&](int\
    \ p, int l, int from) {\n            par.push_back(p), len.push_back(l), lo.push_back(from),\
    \ hi.push_back(sa.n);\n            return size() - 1;\n        };\n        std::vector<int>\
    \ stk{0}; // the path to the last suffix\n        for (int i = 0; i < sa.n; i++)\
    \ {\n            if (i > 0) {\n                int h = sa.lcp[i - 1], x = -1;\n\
    \                while (len[stk.back()] > h) x = stk.back(), stk.pop_back(), hi[x]\
    \ = i;\n                if (len[stk.back()] < h) { // split the edge to x\n  \
    \                  int w = add(stk.back(), h, lo[x]);\n                    par[x]\
    \ = w, stk.push_back(w);\n                }\n            }\n            stk.push_back(suf[sa.sa[i]]\
    \ = add(stk.back(), sa.n - sa.sa[i], i));\n        }\n    }\n    int size() const\
    \ { return std::ssize(par); }\n};\n"
  dependsOn:
  - String/SuffixArray.hpp
  isVerificationFile: false
  path: String/SuffixTree.hpp
  requiredBy: []
  timestamp: '2026-11-28 02:49:40+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/string/number_of_substrings_suffix_tree.test.cpp
documentation_of: String/SuffixTree.hpp
layout: document
title: Suffix Tree
---

The suffix tree of a string, built from its [SuffixArray](SuffixArray.hpp.html).

```cpp
SuffixTree(const SuffixArray &sa);
```

* It is the compressed trie of all suffixes, where every suffix also ends at a node (no terminator is added, so a suffix that is a prefix of another one is an internal node). The nodes are the root, the suffixes, and the substrings followed by at least two distinct characters.
* It is exactly the link tree of the [SuffixAutomaton](SuffixAutomaton.hpp.html) of the reversed string, with the same `len`. SA-IS does not depend on the alphabet size, so this is faster when only the tree is needed, especially for large alphabets.
* $O(n)$ after the suffix array, at most $2n$ nodes. Node $0$ is the root; nodes are not in topological order, so use `RootedTree::from_parents(st.par)` for traversals.

## Members

| Member | Description |
| --- | --- |
| `par[v]` | parent, $-1$ for the root |
| `len[v]` | length of the string of $v$ |
| `lo[v]`, `hi[v]` | the suffixes in the subtree of $v$ are `sa[lo[v], hi[v])` |
| `suf[i]` | node of the suffix starting at $i$ |
| `size()` | number of nodes |

The string of $v$ is `s[sa[lo[v]], sa[lo[v]] + len[v])`, and it occurs `hi[v] - lo[v]` times. The edge to $v$ holds the strings with lengths in `(len[par[v]], len[v]]`.

## Examples

### Example: occurrences of every node

```cpp
std::string s = "abab";
SuffixArray sa(s);
SuffixTree st(sa);
for (int v = 1; v < st.size(); v++) {
    std::string t = s.substr(sa.sa[st.lo[v]], st.len[v]);
    int occ = st.hi[v] - st.lo[v];
    if (t == "ab") assert(occ == 2);
}
```

### Example: tree DP on the suffix tree

The longest substring occurring at least $k$ times, with the tree templates.

```cpp
std::vector<int> s{3, 1, 3, 1, 3, 2};
int k = 2;
SuffixArray sa(s);
SuffixTree st(sa);
RootedTree t = RootedTree::from_parents(st.par);
int best = 0;
t.pre_dfs([&](int v, int) { if (st.hi[v] - st.lo[v] >= k) best = std::max(best, st.len[v]); });
assert(best == 3); // 3 1 3
```

### Example: lcp of two suffixes as an LCA

The lcp of suffixes $i$ and $j$ is the `len` of the LCA of their nodes.

```cpp
std::string s = "banana";
SuffixArray sa(s);
SuffixTree st(sa);
RootedTree t = RootedTree::from_parents(st.par);
SparseTableLCA lca(t);
auto lcp = [&](int i, int j) { return st.len[lca.lca(st.suf[i], st.suf[j])]; };
assert(lcp(1, 3) == 3 && lcp(0, 5) == 0);
```
