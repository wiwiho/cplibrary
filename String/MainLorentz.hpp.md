---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: String/ZFunction.hpp
    title: Z Function
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/library_checker/string/runenumerate.test.cpp
    title: test/library_checker/string/runenumerate.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"String/MainLorentz.hpp\"\n\n#line 2 \"String/ZFunction.hpp\"\
    \n\n// z[i] = lcp of s and s[i, n), z[0] = n\nstd::vector<int> z_function(const\
    \ auto &s) {\n    int n = std::ssize(s);\n    std::vector<int> z(n);\n    if (n\
    \ > 0) z[0] = n;\n    for (int i = 1, l = 0, r = 0; i < n; i++) { // s[l, r) =\
    \ s[0, r - l) with the largest r\n        if (i < r) z[i] = std::min(r - i, z[i\
    \ - l]);\n        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;\n   \
    \     if (i + z[i] > r) l = i, r = i + z[i];\n    }\n    return z;\n}\n#line 4\
    \ \"String/MainLorentz.hpp\"\n\n// for every p in [l, r]: s[p, p + len) = s[p\
    \ + len, p + 2 len)\nstruct TandemRepeats {\n    int l, r, len;\n};\n\n// every\
    \ tandem repeat is in exactly one group, O(n log n) groups\nstd::vector<TandemRepeats>\
    \ main_lorentz(const auto &s) {\n    using T = std::ranges::range_value_t<decltype(s)>;\n\
    \    std::vector<T> a(std::ranges::begin(s), std::ranges::end(s));\n    std::vector<TandemRepeats>\
    \ res;\n    // lcp of p and t[i, |t|) for each i, 0 for i = |t|\n    auto lcp_with\
    \ = [](const std::vector<T> &p, const std::vector<T> &t) {\n        std::vector<T>\
    \ u = p;\n        u.insert(u.end(), t.begin(), t.end());\n        auto z = z_function(u);\n\
    \        std::vector<int> r(t.size() + 1);\n        for (int i = 0; i < std::ssize(t);\
    \ i++) r[i] = std::min<int>(z[p.size() + i], p.size());\n        return r;\n \
    \   };\n    auto at = [](const std::vector<int> &z, int i) { return i < std::ssize(z)\
    \ ? z[i] : 0; };\n    auto rec = [&](auto &self, int lo, int hi) -> void {\n \
    \       int n = hi - lo, nu = n / 2, nv = n - nu, mid = lo + nu;\n        if (n\
    \ == 1) return;\n        self(self, lo, mid), self(self, mid, hi);\n        std::vector<T>\
    \ u(a.begin() + lo, a.begin() + mid), v(a.begin() + mid, a.begin() + hi);\n  \
    \      std::vector<T> ru(u.rbegin(), u.rend()), rv(v.rbegin(), v.rend());\n  \
    \      auto z1 = z_function(ru), z2 = lcp_with(v, u), z3 = lcp_with(ru, rv), z4\
    \ = z_function(v);\n        // repeats of length l centered at c, k1 and k2 are\
    \ the matches to the left and right\n        for (int c = 0; c < n; c++) {\n \
    \           bool left = c < nu;\n            int l = left ? nu - c : c - nu +\
    \ 1;\n            int k1 = left ? at(z1, nu - c) : z3[nv - 1 - (c - nu)];\n  \
    \          int k2 = left ? z2[c] : at(z4, c - nu + 1);\n            int L = std::max(1,\
    \ l - k2), R = std::min(l - left, k1);\n            if (L > R) continue;\n   \
    \         if (left) res.push_back({lo + c - R, lo + c - L, l});\n            else\
    \ res.push_back({lo + c - R - l + 1, lo + c - L - l + 1, l});\n        }\n   \
    \ };\n    if (!a.empty()) rec(rec, 0, std::ssize(a));\n    return res;\n}\n"
  code: "#pragma once\n\n#include \"ZFunction.hpp\"\n\n// for every p in [l, r]: s[p,\
    \ p + len) = s[p + len, p + 2 len)\nstruct TandemRepeats {\n    int l, r, len;\n\
    };\n\n// every tandem repeat is in exactly one group, O(n log n) groups\nstd::vector<TandemRepeats>\
    \ main_lorentz(const auto &s) {\n    using T = std::ranges::range_value_t<decltype(s)>;\n\
    \    std::vector<T> a(std::ranges::begin(s), std::ranges::end(s));\n    std::vector<TandemRepeats>\
    \ res;\n    // lcp of p and t[i, |t|) for each i, 0 for i = |t|\n    auto lcp_with\
    \ = [](const std::vector<T> &p, const std::vector<T> &t) {\n        std::vector<T>\
    \ u = p;\n        u.insert(u.end(), t.begin(), t.end());\n        auto z = z_function(u);\n\
    \        std::vector<int> r(t.size() + 1);\n        for (int i = 0; i < std::ssize(t);\
    \ i++) r[i] = std::min<int>(z[p.size() + i], p.size());\n        return r;\n \
    \   };\n    auto at = [](const std::vector<int> &z, int i) { return i < std::ssize(z)\
    \ ? z[i] : 0; };\n    auto rec = [&](auto &self, int lo, int hi) -> void {\n \
    \       int n = hi - lo, nu = n / 2, nv = n - nu, mid = lo + nu;\n        if (n\
    \ == 1) return;\n        self(self, lo, mid), self(self, mid, hi);\n        std::vector<T>\
    \ u(a.begin() + lo, a.begin() + mid), v(a.begin() + mid, a.begin() + hi);\n  \
    \      std::vector<T> ru(u.rbegin(), u.rend()), rv(v.rbegin(), v.rend());\n  \
    \      auto z1 = z_function(ru), z2 = lcp_with(v, u), z3 = lcp_with(ru, rv), z4\
    \ = z_function(v);\n        // repeats of length l centered at c, k1 and k2 are\
    \ the matches to the left and right\n        for (int c = 0; c < n; c++) {\n \
    \           bool left = c < nu;\n            int l = left ? nu - c : c - nu +\
    \ 1;\n            int k1 = left ? at(z1, nu - c) : z3[nv - 1 - (c - nu)];\n  \
    \          int k2 = left ? z2[c] : at(z4, c - nu + 1);\n            int L = std::max(1,\
    \ l - k2), R = std::min(l - left, k1);\n            if (L > R) continue;\n   \
    \         if (left) res.push_back({lo + c - R, lo + c - L, l});\n            else\
    \ res.push_back({lo + c - R - l + 1, lo + c - L - l + 1, l});\n        }\n   \
    \ };\n    if (!a.empty()) rec(rec, 0, std::ssize(a));\n    return res;\n}\n"
  dependsOn:
  - String/ZFunction.hpp
  isVerificationFile: false
  path: String/MainLorentz.hpp
  requiredBy: []
  timestamp: '2026-11-28 02:49:39+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/string/runenumerate.test.cpp
documentation_of: String/MainLorentz.hpp
layout: document
title: Main-Lorentz
---

All tandem repeats (squares $ww$) of a string, grouped, by the Main-Lorentz divide and conquer.

```cpp
struct TandemRepeats { int l, r, len; };
std::vector<TandemRepeats> main_lorentz(const auto &s);
```

* Each group `{l, r, len}` means `s[p, p + len) == s[p + len, p + 2 len)` for every $p \in [l, r]$. Every tandem repeat $(p, \mathit{len})$ is in exactly one group.
* $O(n \log n)$ time and groups; the number of tandem repeats itself can be $\Theta(n^2)$, e.g. for `aaa...a`.
* `s` can be any random access range compared with `==`.

## Examples

### Example: counting tandem repeats

```cpp
std::string s = "aabaab";
long long cnt = 0;
for (auto [l, r, len] : main_lorentz(s)) cnt += r - l + 1;
assert(cnt == 3); // "aa" at 0 and 3, "aabaab" at 0
```

### Example: the shortest square starting at each position

```cpp
std::string s = "abcabcaa";
std::vector<int> best(s.size(), INT_MAX);
for (auto [l, r, len] : main_lorentz(s))
    for (int p = l; p <= r; p++) best[p] = std::min(best[p], len);
assert(best[0] == 3 && best[6] == 1 && best[7] == INT_MAX);
```

### Example: runs

For a fixed `len`, merging the groups gives the maximal intervals with period `len`. An interval found for several `len` is a run of the smallest one.

```cpp
std::string s = "aabaabaa";
auto g = main_lorentz(s);
std::ranges::sort(g, {}, [](auto &x) { return std::pair(x.len, x.l); });
std::map<std::pair<int, int>, int> runs; // [l, r) -> period
for (int i = 0; i < std::ssize(g);) {
    int p = g[i].len, l = g[i].l, r = g[i].r;
    for (i++; i < std::ssize(g) && g[i].len == p && g[i].l <= r + 1; i++) r = std::max(r, g[i].r);
    runs.try_emplace({l, r + 2 * p}, p);
}
assert(runs.at({0, 8}) == 3);
```
