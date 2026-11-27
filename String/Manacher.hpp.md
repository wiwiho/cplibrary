---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/library_checker/string/enumerate_palindromes.test.cpp
    title: test/library_checker/string/enumerate_palindromes.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"String/Manacher.hpp\"\n\n// res[i] is the length of the\
    \ longest palindrome centered at i / 2:\n// at s[i / 2] for even i, between s[(i\
    \ - 1) / 2] and s[(i + 1) / 2] for odd i\n// s[l, r) is a palindrome iff res[l\
    \ + r - 1] >= r - l\nstd::vector<int> manacher(const auto &s) {\n    int n = std::ssize(s),\
    \ m = 2 * n + 1;\n    if (n == 0) return {};\n    // positions of \"#s0#s1#...#\"\
    , odd ones are characters\n    auto eq = [&](int a, int b) { return a % 2 == 0\
    \ || s[a / 2] == s[b / 2]; };\n    std::vector<int> p(m);\n    for (int i = 0,\
    \ l = 0, r = -1; i < m; i++) { // [l, r] is the palindrome with the largest r\n\
    \        int k = i > r ? 1 : std::min(p[l + r - i], r - i + 1);\n        while\
    \ (i - k >= 0 && i + k < m && eq(i - k, i + k)) k++;\n        p[i] = k;\n    \
    \    if (i + k - 1 > r) l = i - k + 1, r = i + k - 1;\n    }\n    std::vector<int>\
    \ res(m - 2);\n    for (int i = 0; i < m - 2; i++) res[i] = p[i + 1] - 1;\n  \
    \  return res;\n}\n"
  code: "#pragma once\n\n// res[i] is the length of the longest palindrome centered\
    \ at i / 2:\n// at s[i / 2] for even i, between s[(i - 1) / 2] and s[(i + 1) /\
    \ 2] for odd i\n// s[l, r) is a palindrome iff res[l + r - 1] >= r - l\nstd::vector<int>\
    \ manacher(const auto &s) {\n    int n = std::ssize(s), m = 2 * n + 1;\n    if\
    \ (n == 0) return {};\n    // positions of \"#s0#s1#...#\", odd ones are characters\n\
    \    auto eq = [&](int a, int b) { return a % 2 == 0 || s[a / 2] == s[b / 2];\
    \ };\n    std::vector<int> p(m);\n    for (int i = 0, l = 0, r = -1; i < m; i++)\
    \ { // [l, r] is the palindrome with the largest r\n        int k = i > r ? 1\
    \ : std::min(p[l + r - i], r - i + 1);\n        while (i - k >= 0 && i + k < m\
    \ && eq(i - k, i + k)) k++;\n        p[i] = k;\n        if (i + k - 1 > r) l =\
    \ i - k + 1, r = i + k - 1;\n    }\n    std::vector<int> res(m - 2);\n    for\
    \ (int i = 0; i < m - 2; i++) res[i] = p[i + 1] - 1;\n    return res;\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: String/Manacher.hpp
  requiredBy: []
  timestamp: '2026-11-28 02:35:16+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/string/enumerate_palindromes.test.cpp
documentation_of: String/Manacher.hpp
layout: document
title: Manacher
---

The longest palindrome at every center of a string, both odd and even.

```cpp
std::vector<int> manacher(const auto &s);
```

* Returns $2n - 1$ values (none for an empty `s`). `res[i]` is the length of the longest palindrome centered at $i / 2$: at the character `s[i / 2]` for even $i$, and between `s[(i - 1) / 2]` and `s[(i + 1) / 2]` for odd $i$ (it can be $0$).
* `s[l, r)` is a palindrome iff `res[l + r - 1] >= r - l`.
* `s` can be any random access range compared with `==`.
* $O(n)$.

## Examples

### Example: palindrome queries and the longest palindrome

```cpp
std::string s = "abacaba";
auto res = manacher(s);
auto is_pal = [&](int l, int r) { return res[l + r - 1] >= r - l; }; // s[l, r), l < r
assert(is_pal(0, 7) && is_pal(1, 2) && !is_pal(0, 2));
int i = std::ranges::max_element(res) - res.begin();
int l = (i + 1 - res[i]) / 2; // the longest palindrome is s[l, l + res[i])
assert(l == 0 && res[i] == 7);
```

### Example: number of palindromic substrings

A palindrome of length $L$ at a center contains $\lceil L / 2 \rceil$ palindromes there.

```cpp
std::string s = "aaa";
long long cnt = 0;
for (int x : manacher(s)) cnt += (x + 1) / 2;
assert(cnt == 6);
```
