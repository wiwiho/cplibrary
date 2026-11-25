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
  bundledCode: "#line 2 \"Math/FastPow.hpp\"\n\ntemplate<typename T>\nT fast_pow(T\
    \ a, std::integral auto b, T identity) {\n    T ans = std::move(identity);\n \
    \   while (b > 0) {\n        if (b & 1) ans = ans * a;\n        a = a * a;\n \
    \       b >>= 1;\n    }\n    return ans;\n}\n"
  code: "#pragma once\n\ntemplate<typename T>\nT fast_pow(T a, std::integral auto\
    \ b, T identity) {\n    T ans = std::move(identity);\n    while (b > 0) {\n  \
    \      if (b & 1) ans = ans * a;\n        a = a * a;\n        b >>= 1;\n    }\n\
    \    return ans;\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: Math/FastPow.hpp
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: Math/FastPow.hpp
layout: document
redirect_from:
- /library/Math/FastPow.hpp
- /library/Math/FastPow.hpp.html
title: Math/FastPow.hpp
---
