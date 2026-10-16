---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Math/Combinatorics.hpp\"\n\ntemplate<typename T>\nstruct\
    \ Combinatorics {\n    std::vector<T> fac, invfac;\n    Combinatorics(int n):\
    \ fac(n + 1), invfac(n + 1) {\n        fac[0] = invfac[0] = T(1);\n        for\
    \ (int i = 1; i <= n; i++)\n            fac[i] = fac[i - 1] * T(i);\n        invfac[n]\
    \ = T(1) / fac[n];\n        for (int i = n - 1; i >= 1; i--)\n            invfac[i]\
    \ = invfac[i + 1] * T(i + 1);\n    }\n    T C(int n, int k) {\n        if (k <\
    \ 0 || k > n) return T(0);\n        return fac[n] * invfac[k] * invfac[n - k];\n\
    \    }\n    T P(int n, int k) {\n        if (k < 0 || k > n) return T(0);\n  \
    \      return fac[n] * invfac[n - k];\n    }\n    T H(int n, int k) {\n      \
    \  return C(n + k - 1, k);\n    }\n};\n"
  code: "#pragma once\n\ntemplate<typename T>\nstruct Combinatorics {\n    std::vector<T>\
    \ fac, invfac;\n    Combinatorics(int n): fac(n + 1), invfac(n + 1) {\n      \
    \  fac[0] = invfac[0] = T(1);\n        for (int i = 1; i <= n; i++)\n        \
    \    fac[i] = fac[i - 1] * T(i);\n        invfac[n] = T(1) / fac[n];\n       \
    \ for (int i = n - 1; i >= 1; i--)\n            invfac[i] = invfac[i + 1] * T(i\
    \ + 1);\n    }\n    T C(int n, int k) {\n        if (k < 0 || k > n) return T(0);\n\
    \        return fac[n] * invfac[k] * invfac[n - k];\n    }\n    T P(int n, int\
    \ k) {\n        if (k < 0 || k > n) return T(0);\n        return fac[n] * invfac[n\
    \ - k];\n    }\n    T H(int n, int k) {\n        return C(n + k - 1, k);\n   \
    \ }\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: Math/Combinatorics.hpp
  requiredBy: []
  timestamp: '2026-10-17 00:36:21+08:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: Math/Combinatorics.hpp
layout: document
redirect_from:
- /library/Math/Combinatorics.hpp
- /library/Math/Combinatorics.hpp.html
title: Math/Combinatorics.hpp
---
