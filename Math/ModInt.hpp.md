---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Math/FastPow.hpp
    title: Math/FastPow.hpp
  _extendedRequiredBy:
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
  bundledCode: "#line 2 \"Math/ModInt.hpp\"\n\n#line 2 \"Math/FastPow.hpp\"\n\ntemplate<typename\
    \ T>\nT fast_pow(T a, std::integral auto b, T identity) {\n    T ans = std::move(identity);\n\
    \    while (b > 0) {\n        if (b & 1) ans = ans * a;\n        a = a * a;\n\
    \        b >>= 1;\n    }\n    return ans;\n}\n#line 4 \"Math/ModInt.hpp\"\n\n\
    template<std::signed_integral T, auto MOD>\nstruct ModInt {\n    using V = std::conditional_t<(sizeof(T)\
    \ <= 4), long long, __int128>;\n    T val;\n    ModInt(): val(0) {}\n    ModInt(auto\
    \ _val): val(_val % MOD) {\n        if (val < 0) val += MOD;\n    }\n    explicit\
    \ operator T() const { return val; }\n    ModInt operator-() const { return ModInt()\
    \ -= *this; }\n    friend ModInt operator+(ModInt lhs, const ModInt &rhs) { return\
    \ lhs += rhs; }\n    friend ModInt operator-(ModInt lhs, const ModInt &rhs) {\
    \ return lhs -= rhs; }\n    friend ModInt operator*(ModInt lhs, const ModInt &rhs)\
    \ { return lhs *= rhs; }\n    friend ModInt operator/(ModInt lhs, const ModInt\
    \ &rhs) { return lhs /= rhs; }\n    ModInt &operator+=(ModInt rhs) { return (val\
    \ += rhs.val) >= MOD ? val -= MOD : val, *this; }\n    ModInt &operator-=(ModInt\
    \ rhs) { return (val -= rhs.val) < 0 ? val += MOD : val, *this; }\n    ModInt\
    \ &operator*=(ModInt rhs) { return val = val * V(rhs.val) % MOD, *this; }\n  \
    \  ModInt &operator/=(ModInt rhs) { return val = val * V(rhs.inv().val) % MOD,\
    \ *this; }\n    ModInt pow(auto b) const { return fast_pow(*this, b, ModInt(1));\
    \ }\n    ModInt inv() const { return pow(MOD - 2); }\n    friend std::ostream\
    \ &operator<<(std::ostream &o, const ModInt &v) {\n        return o << v.val;\n\
    \    }\n    friend std::istream &operator>>(std::istream &i, ModInt &v) {\n  \
    \      T tmp;\n        i >> tmp;\n        v = ModInt(tmp);\n        return i;\n\
    \    }\n    friend bool operator==(const ModInt &lhs, const ModInt &rhs) { return\
    \ lhs.val == rhs.val; }\n};\n"
  code: "#pragma once\n\n#include \"FastPow.hpp\"\n\ntemplate<std::signed_integral\
    \ T, auto MOD>\nstruct ModInt {\n    using V = std::conditional_t<(sizeof(T) <=\
    \ 4), long long, __int128>;\n    T val;\n    ModInt(): val(0) {}\n    ModInt(auto\
    \ _val): val(_val % MOD) {\n        if (val < 0) val += MOD;\n    }\n    explicit\
    \ operator T() const { return val; }\n    ModInt operator-() const { return ModInt()\
    \ -= *this; }\n    friend ModInt operator+(ModInt lhs, const ModInt &rhs) { return\
    \ lhs += rhs; }\n    friend ModInt operator-(ModInt lhs, const ModInt &rhs) {\
    \ return lhs -= rhs; }\n    friend ModInt operator*(ModInt lhs, const ModInt &rhs)\
    \ { return lhs *= rhs; }\n    friend ModInt operator/(ModInt lhs, const ModInt\
    \ &rhs) { return lhs /= rhs; }\n    ModInt &operator+=(ModInt rhs) { return (val\
    \ += rhs.val) >= MOD ? val -= MOD : val, *this; }\n    ModInt &operator-=(ModInt\
    \ rhs) { return (val -= rhs.val) < 0 ? val += MOD : val, *this; }\n    ModInt\
    \ &operator*=(ModInt rhs) { return val = val * V(rhs.val) % MOD, *this; }\n  \
    \  ModInt &operator/=(ModInt rhs) { return val = val * V(rhs.inv().val) % MOD,\
    \ *this; }\n    ModInt pow(auto b) const { return fast_pow(*this, b, ModInt(1));\
    \ }\n    ModInt inv() const { return pow(MOD - 2); }\n    friend std::ostream\
    \ &operator<<(std::ostream &o, const ModInt &v) {\n        return o << v.val;\n\
    \    }\n    friend std::istream &operator>>(std::istream &i, ModInt &v) {\n  \
    \      T tmp;\n        i >> tmp;\n        v = ModInt(tmp);\n        return i;\n\
    \    }\n    friend bool operator==(const ModInt &lhs, const ModInt &rhs) { return\
    \ lhs.val == rhs.val; }\n};\n"
  dependsOn:
  - Math/FastPow.hpp
  isVerificationFile: false
  path: Math/ModInt.hpp
  requiredBy:
  - Polynomial/NTT.hpp
  timestamp: '2026-10-17 00:36:21+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/convolution/convolution_mod.test.cpp
  - test/library_checker/linear_algebra/matrix_product.test.cpp
  - test/library_checker/linear_algebra/pow_of_matrix.test.cpp
  - test/library_checker/linear_algebra/inverse_matrix.test.cpp
  - test/library_checker/linear_algebra/matrix_rank.test.cpp
  - test/library_checker/linear_algebra/matrix_det.test.cpp
documentation_of: Math/ModInt.hpp
layout: document
redirect_from:
- /library/Math/ModInt.hpp
- /library/Math/ModInt.hpp.html
title: Math/ModInt.hpp
---
