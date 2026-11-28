---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: String/SuffixTree.hpp
    title: Suffix Tree
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/library_checker/string/number_of_substrings_suffix_array.test.cpp
    title: test/library_checker/string/number_of_substrings_suffix_array.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/string/number_of_substrings_suffix_tree.test.cpp
    title: test/library_checker/string/number_of_substrings_suffix_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/string/suffixarray.test.cpp
    title: test/library_checker/string/suffixarray.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"String/SuffixArray.hpp\"\n\n// SA-IS, s[n - 1] = 0 must\
    \ be the unique minimum and the others >= 1\ninline std::vector<int> sa_is(const\
    \ std::vector<int> &s) {\n    const int n = std::ssize(s), z = std::ranges::max(s)\
    \ + 1;\n    if (n == 1) return {0};\n    std::vector<int> c(z), sa(n);\n    for\
    \ (int x : s) c[x]++;\n    std::partial_sum(c.begin(), c.end(), c.begin());\n\
    \    std::vector<bool> t(n); // S-type\n    t[n - 1] = true;\n    for (int i =\
    \ n - 2; i >= 0; i--) t[i] = s[i] == s[i + 1] ? t[i + 1] : s[i] < s[i + 1];\n\
    \    auto is_lms = std::views::filter([&t](int x) { return x && t[x] && !t[x -\
    \ 1]; });\n    auto induce = [&] {\n        for (auto x = c; int y : sa)\n   \
    \         if (y-- && !t[y]) sa[x[s[y] - 1]++] = y;\n        for (auto x = c; int\
    \ y : sa | std::views::reverse)\n            if (y-- && t[y]) sa[--x[s[y]]] =\
    \ y;\n    };\n    std::vector<int> lms, q(n);\n    for (auto x = c; int i : std::views::iota(0,\
    \ n) | is_lms) {\n        q[i] = std::ssize(lms);\n        lms.push_back(sa[--x[s[i]]]\
    \ = i);\n    }\n    induce();\n    std::vector<int> ns(lms.size());\n    for (int\
    \ j = -1, nz = 0; int i : sa | is_lms) {\n        if (j >= 0) {\n            int\
    \ len = std::min({n - i, n - j, lms[q[i] + 1] - i});\n            ns[q[i]] = nz\
    \ += std::lexicographical_compare(s.begin() + j, s.begin() + j + len,\n      \
    \              s.begin() + i, s.begin() + i + len);\n        }\n        j = i;\n\
    \    }\n    std::ranges::fill(sa, 0);\n    for (auto x = c; int y : sa_is(ns)\
    \ | std::views::reverse)\n        y = lms[y], sa[--x[s[y]]] = y;\n    induce();\n\
    \    return sa;\n}\n\n// s is any random access range compared with <\nstruct\
    \ SuffixArray {\n    int n;\n    // sa[i]: the i-th smallest suffix, rank[sa[i]]\
    \ = i, lcp[i] = lcp of suffixes sa[i] and sa[i + 1]\n    std::vector<int> sa,\
    \ rank, lcp;\n    SuffixArray(const auto &s): n(std::ssize(s)), rank(n), lcp(std::max(n\
    \ - 1, 0)) {\n        std::vector<int> t(n + 1);\n        if constexpr (std::same_as<std::ranges::range_value_t<decltype(s)>,\
    \ char>) {\n            for (int i = 0; i < n; i++) t[i] = s[i] - CHAR_MIN + 1;\n\
    \        } else {\n            std::vector v(std::ranges::begin(s), std::ranges::end(s));\n\
    \            std::ranges::sort(v);\n            v.erase(std::ranges::unique(v).begin(),\
    \ v.end());\n            for (int i = 0; i < n; i++) t[i] = std::ranges::lower_bound(v,\
    \ s[i]) - v.begin() + 1;\n        }\n        sa = sa_is(t);\n        sa.erase(sa.begin());\n\
    \        for (int i = 0; i < n; i++) rank[sa[i]] = i;\n        for (int i = 0,\
    \ h = 0; i < n; i++) {\n            if (rank[i] == n - 1) { h = 0; continue; }\n\
    \            int j = sa[rank[i] + 1];\n            while (i + h < n && j + h <\
    \ n && s[i + h] == s[j + h]) h++;\n            lcp[rank[i]] = h;\n           \
    \ if (h > 0) h--;\n        }\n    }\n};\n"
  code: "#pragma once\n\n// SA-IS, s[n - 1] = 0 must be the unique minimum and the\
    \ others >= 1\ninline std::vector<int> sa_is(const std::vector<int> &s) {\n  \
    \  const int n = std::ssize(s), z = std::ranges::max(s) + 1;\n    if (n == 1)\
    \ return {0};\n    std::vector<int> c(z), sa(n);\n    for (int x : s) c[x]++;\n\
    \    std::partial_sum(c.begin(), c.end(), c.begin());\n    std::vector<bool> t(n);\
    \ // S-type\n    t[n - 1] = true;\n    for (int i = n - 2; i >= 0; i--) t[i] =\
    \ s[i] == s[i + 1] ? t[i + 1] : s[i] < s[i + 1];\n    auto is_lms = std::views::filter([&t](int\
    \ x) { return x && t[x] && !t[x - 1]; });\n    auto induce = [&] {\n        for\
    \ (auto x = c; int y : sa)\n            if (y-- && !t[y]) sa[x[s[y] - 1]++] =\
    \ y;\n        for (auto x = c; int y : sa | std::views::reverse)\n           \
    \ if (y-- && t[y]) sa[--x[s[y]]] = y;\n    };\n    std::vector<int> lms, q(n);\n\
    \    for (auto x = c; int i : std::views::iota(0, n) | is_lms) {\n        q[i]\
    \ = std::ssize(lms);\n        lms.push_back(sa[--x[s[i]]] = i);\n    }\n    induce();\n\
    \    std::vector<int> ns(lms.size());\n    for (int j = -1, nz = 0; int i : sa\
    \ | is_lms) {\n        if (j >= 0) {\n            int len = std::min({n - i, n\
    \ - j, lms[q[i] + 1] - i});\n            ns[q[i]] = nz += std::lexicographical_compare(s.begin()\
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
    \ if (h > 0) h--;\n        }\n    }\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: String/SuffixArray.hpp
  requiredBy:
  - String/SuffixTree.hpp
  timestamp: '2026-11-28 02:35:16+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/string/number_of_substrings_suffix_array.test.cpp
  - test/library_checker/string/suffixarray.test.cpp
  - test/library_checker/string/number_of_substrings_suffix_tree.test.cpp
documentation_of: String/SuffixArray.hpp
layout: document
title: Suffix Array
---

The suffix array of a string with its rank and LCP arrays, by SA-IS.

```cpp
SuffixArray(const auto &s);
std::vector<int> sa_is(const std::vector<int> &s); // the raw SA-IS
```

* `s` can be any random access range compared with `<` (e.g. `std::vector<long long>`, with negative or large values): values other than `char` are compressed first, in $O(n \log n)$.
* There is no sentinel: `sa` is a permutation of $0, \dots, n - 1$.
* [SuffixTree](SuffixTree.hpp.html) builds the suffix tree from it.
* $O(n)$ for `std::string`.
* `sa_is(s)` needs `s.back()` $= 0$ and every other value $\ge 1$; it uses `max(s) + 1` buckets, so keep the values small. Its result includes the sentinel, so it starts with `s.size() - 1`.

## Members

| Member | Description |
| --- | --- |
| `n` | the length |
| `sa[i]` | start of the $i$-th smallest suffix |
| `rank[i]` | position of the suffix $i$ in `sa`, `rank[sa[i]] = i` |
| `lcp[i]` | lcp of the suffixes `sa[i]` and `sa[i + 1]`, $n - 1$ values |

## Examples

### Example: lcp of any two suffixes

The lcp of two suffixes is the minimum of `lcp` between their ranks, with a [SparseTable](../DataStructure/SparseTable.hpp.html).

```cpp
std::string s = "banana";
SuffixArray sa(s);
SparseTable<int> st(sa.n - 1, sa.lcp);
auto lcp = [&](int i, int j) { // i != j
    auto [a, b] = std::minmax(sa.rank[i], sa.rank[j]);
    return st.query(a, b).second;
};
assert(lcp(1, 3) == 3 && lcp(0, 5) == 0);
```

### Example: number of distinct substrings

```cpp
std::string s = "abab";
SuffixArray sa(s);
long long n = sa.n, cnt = n * (n + 1) / 2;
for (int x : sa.lcp) cnt -= x;
assert(cnt == 7);
```

### Example: integer strings

```cpp
std::vector<long long> a{5, -3, 1000000000000, -3};
SuffixArray sa(a);
assert((sa.sa == std::vector{3, 1, 0, 2}));
```
