---
data:
  _extendedDependsOn:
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
    PROBLEM: https://judge.yosupo.jp/problem/zalgorithm
    links:
    - https://judge.yosupo.jp/problem/zalgorithm
  bundledCode: "#line 1 \"test/library_checker/string/zalgorithm.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/zalgorithm\"\n\n#include <cassert>\n\
    #include <bits/stdc++.h>\n#line 2 \"String/ZFunction.hpp\"\n\n// z[i] = lcp of\
    \ s and s[i, n), z[0] = n\nstd::vector<int> z_function(const auto &s) {\n    int\
    \ n = std::ssize(s);\n    std::vector<int> z(n);\n    if (n > 0) z[0] = n;\n \
    \   for (int i = 1, l = 0, r = 0; i < n; i++) { // s[l, r) = s[0, r - l) with\
    \ the largest r\n        if (i < r) z[i] = std::min(r - i, z[i - l]);\n      \
    \  while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;\n        if (i + z[i]\
    \ > r) l = i, r = i + z[i];\n    }\n    return z;\n}\n#line 6 \"test/library_checker/string/zalgorithm.test.cpp\"\
    \n\nint main() {\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\
    \n    std::string s;\n    std::cin >> s;\n    auto z = z_function(s);\n    for\
    \ (int i = 0; i < std::ssize(z); i++) std::cout << z[i] << \" \\n\"[i + 1 == std::ssize(z)];\n\
    }\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/zalgorithm\"\n\n#include\
    \ <cassert>\n#include <bits/stdc++.h>\n#include \"String/ZFunction.hpp\"\n\nint\
    \ main() {\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\
    \n    std::string s;\n    std::cin >> s;\n    auto z = z_function(s);\n    for\
    \ (int i = 0; i < std::ssize(z); i++) std::cout << z[i] << \" \\n\"[i + 1 == std::ssize(z)];\n\
    }\n"
  dependsOn:
  - String/ZFunction.hpp
  isVerificationFile: true
  path: test/library_checker/string/zalgorithm.test.cpp
  requiredBy: []
  timestamp: '2026-11-28 02:35:16+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/library_checker/string/zalgorithm.test.cpp
layout: document
redirect_from:
- /verify/test/library_checker/string/zalgorithm.test.cpp
- /verify/test/library_checker/string/zalgorithm.test.cpp.html
title: test/library_checker/string/zalgorithm.test.cpp
---
