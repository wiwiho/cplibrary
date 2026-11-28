---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: String/MainLorentz.hpp
    title: Main-Lorentz
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/library_checker/string/runenumerate.test.cpp
    title: test/library_checker/string/runenumerate.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/string/zalgorithm.test.cpp
    title: test/library_checker/string/zalgorithm.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"String/ZFunction.hpp\"\n\n// z[i] = lcp of s and s[i, n),\
    \ z[0] = n\nstd::vector<int> z_function(const auto &s) {\n    int n = std::ssize(s);\n\
    \    std::vector<int> z(n);\n    if (n > 0) z[0] = n;\n    for (int i = 1, l =\
    \ 0, r = 0; i < n; i++) { // s[l, r) = s[0, r - l) with the largest r\n      \
    \  if (i < r) z[i] = std::min(r - i, z[i - l]);\n        while (i + z[i] < n &&\
    \ s[z[i]] == s[i + z[i]]) z[i]++;\n        if (i + z[i] > r) l = i, r = i + z[i];\n\
    \    }\n    return z;\n}\n"
  code: "#pragma once\n\n// z[i] = lcp of s and s[i, n), z[0] = n\nstd::vector<int>\
    \ z_function(const auto &s) {\n    int n = std::ssize(s);\n    std::vector<int>\
    \ z(n);\n    if (n > 0) z[0] = n;\n    for (int i = 1, l = 0, r = 0; i < n; i++)\
    \ { // s[l, r) = s[0, r - l) with the largest r\n        if (i < r) z[i] = std::min(r\
    \ - i, z[i - l]);\n        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;\n\
    \        if (i + z[i] > r) l = i, r = i + z[i];\n    }\n    return z;\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: String/ZFunction.hpp
  requiredBy:
  - String/MainLorentz.hpp
  timestamp: '2026-11-28 02:35:16+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/string/zalgorithm.test.cpp
  - test/library_checker/string/runenumerate.test.cpp
documentation_of: String/ZFunction.hpp
layout: document
title: Z Function
---

The Z function: the longest common prefix of a string and each of its suffixes.

```cpp
std::vector<int> z_function(const auto &s);
```

* `z[i]` is the lcp of `s` and `s[i, n)`, with `z[0]` $= n$.
* `s` can be any random access range compared with `==`, e.g. `std::vector<int>`.
* $O(n)$.

## Examples

### Example: occurrences of a pattern

Run it on `p + '#' + t` with a separator that occurs in neither; `p` occurs at `i` iff `z[n + 1 + i] >= n`.

```cpp
std::string p = "aba", t = "abababa";
int n = p.size();
auto z = z_function(p + '#' + t);
std::vector<int> pos;
for (int i = 0; i + n <= std::ssize(t); i++)
    if (z[n + 1 + i] >= n) pos.push_back(i);
assert((pos == std::vector{0, 2, 4}));
```

### Example: lcp of a pattern with every suffix of a text

Without a separator, cap the values at `n`.

```cpp
std::vector<int> p{1, 2}, t{1, 2, 1, 1};
std::vector<int> u = p;
u.insert(u.end(), t.begin(), t.end());
auto z = z_function(u);
std::vector<int> lcp;
for (int i = 0; i < std::ssize(t); i++) lcp.push_back(std::min<int>(z[p.size() + i], p.size()));
assert((lcp == std::vector{2, 0, 1, 1}));
```
