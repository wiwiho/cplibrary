---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: String/Manacher.hpp
    title: Manacher
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/enumerate_palindromes
    links:
    - https://judge.yosupo.jp/problem/enumerate_palindromes
  bundledCode: "#line 1 \"test/library_checker/string/enumerate_palindromes.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/enumerate_palindromes\"\n\n\
    #include <cassert>\n#include <bits/stdc++.h>\n#line 2 \"String/Manacher.hpp\"\n\
    \n// res[i] is the length of the longest palindrome centered at i / 2:\n// at\
    \ s[i / 2] for even i, between s[(i - 1) / 2] and s[(i + 1) / 2] for odd i\n//\
    \ s[l, r) is a palindrome iff res[l + r - 1] >= r - l\nstd::vector<int> manacher(const\
    \ auto &s) {\n    int n = std::ssize(s), m = 2 * n + 1;\n    if (n == 0) return\
    \ {};\n    // positions of \"#s0#s1#...#\", odd ones are characters\n    auto\
    \ eq = [&](int a, int b) { return a % 2 == 0 || s[a / 2] == s[b / 2]; };\n   \
    \ std::vector<int> p(m);\n    for (int i = 0, l = 0, r = -1; i < m; i++) { //\
    \ [l, r] is the palindrome with the largest r\n        int k = i > r ? 1 : std::min(p[l\
    \ + r - i], r - i + 1);\n        while (i - k >= 0 && i + k < m && eq(i - k, i\
    \ + k)) k++;\n        p[i] = k;\n        if (i + k - 1 > r) l = i - k + 1, r =\
    \ i + k - 1;\n    }\n    std::vector<int> res(m - 2);\n    for (int i = 0; i <\
    \ m - 2; i++) res[i] = p[i + 1] - 1;\n    return res;\n}\n#line 6 \"test/library_checker/string/enumerate_palindromes.test.cpp\"\
    \n\nint main() {\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\
    \n    std::string s;\n    std::cin >> s;\n    auto r = manacher(s);\n    for (int\
    \ i = 0; i < std::ssize(r); i++) std::cout << r[i] << \" \\n\"[i + 1 == std::ssize(r)];\n\
    }\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/enumerate_palindromes\"\
    \n\n#include <cassert>\n#include <bits/stdc++.h>\n#include \"String/Manacher.hpp\"\
    \n\nint main() {\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\
    \n    std::string s;\n    std::cin >> s;\n    auto r = manacher(s);\n    for (int\
    \ i = 0; i < std::ssize(r); i++) std::cout << r[i] << \" \\n\"[i + 1 == std::ssize(r)];\n\
    }\n"
  dependsOn:
  - String/Manacher.hpp
  isVerificationFile: true
  path: test/library_checker/string/enumerate_palindromes.test.cpp
  requiredBy: []
  timestamp: '2026-11-28 02:35:16+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/library_checker/string/enumerate_palindromes.test.cpp
layout: document
redirect_from:
- /verify/test/library_checker/string/enumerate_palindromes.test.cpp
- /verify/test/library_checker/string/enumerate_palindromes.test.cpp.html
title: test/library_checker/string/enumerate_palindromes.test.cpp
---
