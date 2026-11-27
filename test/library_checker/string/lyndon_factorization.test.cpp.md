---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: String/LyndonFactorization.hpp
    title: Lyndon Factorization
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/lyndon_factorization
    links:
    - https://judge.yosupo.jp/problem/lyndon_factorization
  bundledCode: "#line 1 \"test/library_checker/string/lyndon_factorization.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/lyndon_factorization\"\n\n\
    #include <cassert>\n#include <bits/stdc++.h>\n#line 2 \"String/LyndonFactorization.hpp\"\
    \n\n// Duval: s = w_0 w_1 ... w_{k-1} with w_0 >= w_1 >= ... >= w_{k-1},\n// each\
    \ a Lyndon word (strictly smaller than all its proper suffixes)\n// returns 0\
    \ = a_0 < a_1 < ... < a_k = n with w_i = s[a_i, a_{i+1})\nstd::vector<int> lyndon_factorization(const\
    \ auto &s) {\n    int n = std::ssize(s);\n    std::vector<int> res{0};\n    for\
    \ (int i = 0; i < n;) {\n        int j = i + 1, k = i;\n        for (; j < n &&\
    \ !(s[j] < s[k]); j++) k = s[k] < s[j] ? i : k + 1;\n        for (; i <= k; i\
    \ += j - k) res.push_back(i + j - k);\n    }\n    return res;\n}\n\n// the smallest\
    \ i such that s[i, n) + s[0, i) is the minimum rotation\nint min_rotation(const\
    \ auto &s) {\n    int n = std::ssize(s), res = 0;\n    for (int i = 0; i < n;)\
    \ { // Duval on s + s\n        res = i;\n        int j = i + 1, k = i;\n     \
    \   for (; j < 2 * n && !(s[j % n] < s[k % n]); j++) k = s[k % n] < s[j % n] ?\
    \ i : k + 1;\n        while (i <= k) i += j - k;\n    }\n    return res;\n}\n\
    #line 6 \"test/library_checker/string/lyndon_factorization.test.cpp\"\n\nint main()\
    \ {\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\n    std::string\
    \ s;\n    std::cin >> s;\n    auto a = lyndon_factorization(s);\n    for (int\
    \ i = 0; i < std::ssize(a); i++) std::cout << a[i] << \" \\n\"[i + 1 == std::ssize(a)];\n\
    }\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/lyndon_factorization\"\n\
    \n#include <cassert>\n#include <bits/stdc++.h>\n#include \"String/LyndonFactorization.hpp\"\
    \n\nint main() {\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\
    \n    std::string s;\n    std::cin >> s;\n    auto a = lyndon_factorization(s);\n\
    \    for (int i = 0; i < std::ssize(a); i++) std::cout << a[i] << \" \\n\"[i +\
    \ 1 == std::ssize(a)];\n}\n"
  dependsOn:
  - String/LyndonFactorization.hpp
  isVerificationFile: true
  path: test/library_checker/string/lyndon_factorization.test.cpp
  requiredBy: []
  timestamp: '2026-11-28 02:49:39+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/library_checker/string/lyndon_factorization.test.cpp
layout: document
redirect_from:
- /verify/test/library_checker/string/lyndon_factorization.test.cpp
- /verify/test/library_checker/string/lyndon_factorization.test.cpp.html
title: test/library_checker/string/lyndon_factorization.test.cpp
---
