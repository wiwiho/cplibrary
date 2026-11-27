---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: String/MainLorentz.hpp
    title: Main-Lorentz
  - icon: ':heavy_check_mark:'
    path: String/ZFunction.hpp
    title: Z Function
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/runenumerate
    links:
    - https://judge.yosupo.jp/problem/runenumerate
  bundledCode: "#line 1 \"test/library_checker/string/runenumerate.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/runenumerate\"\n\n#include <cassert>\n\
    #include <bits/stdc++.h>\n#line 2 \"String/MainLorentz.hpp\"\n\n#line 2 \"String/ZFunction.hpp\"\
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
    \ };\n    if (!a.empty()) rec(rec, 0, std::ssize(a));\n    return res;\n}\n#line\
    \ 6 \"test/library_checker/string/runenumerate.test.cpp\"\n\nint main() {\n  \
    \  std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\n    std::string\
    \ s;\n    std::cin >> s;\n    auto g = main_lorentz(s);\n    std::ranges::sort(g,\
    \ {}, [](auto &x) { return std::pair(x.len, x.l); });\n    // for a fixed period\
    \ p, merging the starting positions gives the maximal intervals of period p;\n\
    \    // an interval found for several p is a run of the smallest one\n    std::map<std::pair<int,\
    \ int>, int> runs;\n    for (int i = 0; i < std::ssize(g);) {\n        int p =\
    \ g[i].len, l = g[i].l, r = g[i].r;\n        for (i++; i < std::ssize(g) && g[i].len\
    \ == p && g[i].l <= r + 1; i++) r = std::max(r, g[i].r);\n        runs.try_emplace({l,\
    \ r + 2 * p}, p);\n    }\n    std::vector<std::array<int, 3>> res;\n    for (auto\
    \ [lr, p] : runs) res.push_back({p, lr.first, lr.second});\n    std::ranges::sort(res);\n\
    \    std::cout << res.size() << \"\\n\";\n    for (auto [t, l, r] : res) std::cout\
    \ << t << \" \" << l << \" \" << r << \"\\n\";\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/runenumerate\"\n\n#include\
    \ <cassert>\n#include <bits/stdc++.h>\n#include \"String/MainLorentz.hpp\"\n\n\
    int main() {\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\
    \n    std::string s;\n    std::cin >> s;\n    auto g = main_lorentz(s);\n    std::ranges::sort(g,\
    \ {}, [](auto &x) { return std::pair(x.len, x.l); });\n    // for a fixed period\
    \ p, merging the starting positions gives the maximal intervals of period p;\n\
    \    // an interval found for several p is a run of the smallest one\n    std::map<std::pair<int,\
    \ int>, int> runs;\n    for (int i = 0; i < std::ssize(g);) {\n        int p =\
    \ g[i].len, l = g[i].l, r = g[i].r;\n        for (i++; i < std::ssize(g) && g[i].len\
    \ == p && g[i].l <= r + 1; i++) r = std::max(r, g[i].r);\n        runs.try_emplace({l,\
    \ r + 2 * p}, p);\n    }\n    std::vector<std::array<int, 3>> res;\n    for (auto\
    \ [lr, p] : runs) res.push_back({p, lr.first, lr.second});\n    std::ranges::sort(res);\n\
    \    std::cout << res.size() << \"\\n\";\n    for (auto [t, l, r] : res) std::cout\
    \ << t << \" \" << l << \" \" << r << \"\\n\";\n}\n"
  dependsOn:
  - String/MainLorentz.hpp
  - String/ZFunction.hpp
  isVerificationFile: true
  path: test/library_checker/string/runenumerate.test.cpp
  requiredBy: []
  timestamp: '2026-11-28 02:49:39+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/library_checker/string/runenumerate.test.cpp
layout: document
redirect_from:
- /verify/test/library_checker/string/runenumerate.test.cpp
- /verify/test/library_checker/string/runenumerate.test.cpp.html
title: test/library_checker/string/runenumerate.test.cpp
---
