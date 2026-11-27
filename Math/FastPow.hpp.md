---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: Math/ModInt.hpp
    title: Math/ModInt.hpp
  - icon: ':heavy_check_mark:'
    path: Polynomial/NTT.hpp
    title: Polynomial/NTT.hpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/library_checker/convolution/convolution_mod.test.cpp
    title: test/library_checker/convolution/convolution_mod.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/linear_algebra/inverse_matrix.test.cpp
    title: test/library_checker/linear_algebra/inverse_matrix.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/linear_algebra/matrix_det.test.cpp
    title: test/library_checker/linear_algebra/matrix_det.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/linear_algebra/matrix_product.test.cpp
    title: test/library_checker/linear_algebra/matrix_product.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/linear_algebra/matrix_rank.test.cpp
    title: test/library_checker/linear_algebra/matrix_rank.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/linear_algebra/pow_of_matrix.test.cpp
    title: test/library_checker/linear_algebra/pow_of_matrix.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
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
  requiredBy:
  - Polynomial/NTT.hpp
  - Math/ModInt.hpp
  timestamp: '2026-10-17 00:36:21+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/linear_algebra/pow_of_matrix.test.cpp
  - test/library_checker/linear_algebra/matrix_det.test.cpp
  - test/library_checker/linear_algebra/inverse_matrix.test.cpp
  - test/library_checker/linear_algebra/matrix_product.test.cpp
  - test/library_checker/linear_algebra/matrix_rank.test.cpp
  - test/library_checker/convolution/convolution_mod.test.cpp
documentation_of: Math/FastPow.hpp
layout: document
redirect_from:
- /library/Math/FastPow.hpp
- /library/Math/FastPow.hpp.html
title: Math/FastPow.hpp
---
