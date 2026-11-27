---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/library_checker/string/lyndon_factorization.test.cpp
    title: test/library_checker/string/lyndon_factorization.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"String/LyndonFactorization.hpp\"\n\n// Duval: s = w_0 w_1\
    \ ... w_{k-1} with w_0 >= w_1 >= ... >= w_{k-1},\n// each a Lyndon word (strictly\
    \ smaller than all its proper suffixes)\n// returns 0 = a_0 < a_1 < ... < a_k\
    \ = n with w_i = s[a_i, a_{i+1})\nstd::vector<int> lyndon_factorization(const\
    \ auto &s) {\n    int n = std::ssize(s);\n    std::vector<int> res{0};\n    for\
    \ (int i = 0; i < n;) {\n        int j = i + 1, k = i;\n        for (; j < n &&\
    \ !(s[j] < s[k]); j++) k = s[k] < s[j] ? i : k + 1;\n        for (; i <= k; i\
    \ += j - k) res.push_back(i + j - k);\n    }\n    return res;\n}\n\n// the smallest\
    \ i such that s[i, n) + s[0, i) is the minimum rotation\nint min_rotation(const\
    \ auto &s) {\n    int n = std::ssize(s), res = 0;\n    for (int i = 0; i < n;)\
    \ { // Duval on s + s\n        res = i;\n        int j = i + 1, k = i;\n     \
    \   for (; j < 2 * n && !(s[j % n] < s[k % n]); j++) k = s[k % n] < s[j % n] ?\
    \ i : k + 1;\n        while (i <= k) i += j - k;\n    }\n    return res;\n}\n"
  code: "#pragma once\n\n// Duval: s = w_0 w_1 ... w_{k-1} with w_0 >= w_1 >= ...\
    \ >= w_{k-1},\n// each a Lyndon word (strictly smaller than all its proper suffixes)\n\
    // returns 0 = a_0 < a_1 < ... < a_k = n with w_i = s[a_i, a_{i+1})\nstd::vector<int>\
    \ lyndon_factorization(const auto &s) {\n    int n = std::ssize(s);\n    std::vector<int>\
    \ res{0};\n    for (int i = 0; i < n;) {\n        int j = i + 1, k = i;\n    \
    \    for (; j < n && !(s[j] < s[k]); j++) k = s[k] < s[j] ? i : k + 1;\n     \
    \   for (; i <= k; i += j - k) res.push_back(i + j - k);\n    }\n    return res;\n\
    }\n\n// the smallest i such that s[i, n) + s[0, i) is the minimum rotation\nint\
    \ min_rotation(const auto &s) {\n    int n = std::ssize(s), res = 0;\n    for\
    \ (int i = 0; i < n;) { // Duval on s + s\n        res = i;\n        int j = i\
    \ + 1, k = i;\n        for (; j < 2 * n && !(s[j % n] < s[k % n]); j++) k = s[k\
    \ % n] < s[j % n] ? i : k + 1;\n        while (i <= k) i += j - k;\n    }\n  \
    \  return res;\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: String/LyndonFactorization.hpp
  requiredBy: []
  timestamp: '2026-11-28 02:49:39+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/string/lyndon_factorization.test.cpp
documentation_of: String/LyndonFactorization.hpp
layout: document
title: Lyndon Factorization
---

The Lyndon factorization (Duval's algorithm) and the minimum rotation.

```cpp
std::vector<int> lyndon_factorization(const auto &s);
int min_rotation(const auto &s);
```

* A Lyndon word is strictly smaller than all its proper suffixes (e.g. `aab`, `abac`, but not `aba` or `aa`). Every string is uniquely $w_0 w_1 \cdots w_{k-1}$ with each $w_i$ Lyndon and $w_0 \ge w_1 \ge \cdots \ge w_{k-1}$.
* `lyndon_factorization` returns $0 = a_0 < a_1 < \dots < a_k = n$ with $w_i$ `= s[a_i, a_{i+1})`.
* `min_rotation` returns the smallest $i$ such that `s[i, n) + s[0, i)` is the smallest rotation ($0$ for an empty `s`).
* `s` can be any random access range compared with `<`. $O(n)$.

## Examples

### Example: factors

```cpp
std::string s = "abaabaab";
auto a = lyndon_factorization(s);
std::vector<std::string> w;
for (int i = 0; i + 1 < std::ssize(a); i++) w.push_back(s.substr(a[i], a[i + 1] - a[i]));
assert((w == std::vector<std::string>{"ab", "aab", "aab"}));
```

### Example: minimum rotation

```cpp
std::string s = "baca";
int i = min_rotation(s);
std::string r = s.substr(i) + s.substr(0, i);
assert(r == "abac");
```
