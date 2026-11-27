---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Math/FastPow.hpp
    title: Math/FastPow.hpp
  - icon: ':heavy_check_mark:'
    path: Math/Matrix.hpp
    title: Math/Matrix.hpp
  - icon: ':heavy_check_mark:'
    path: Math/ModInt.hpp
    title: Math/ModInt.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/pow_of_matrix
    links:
    - https://judge.yosupo.jp/problem/pow_of_matrix
  bundledCode: "#line 1 \"test/library_checker/linear_algebra/pow_of_matrix.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/pow_of_matrix\"\n\n#include\
    \ <cassert>\n#include <bits/stdc++.h>\n#line 2 \"Math/ModInt.hpp\"\n\n#line 2\
    \ \"Math/FastPow.hpp\"\n\ntemplate<typename T>\nT fast_pow(T a, std::integral\
    \ auto b, T identity) {\n    T ans = std::move(identity);\n    while (b > 0) {\n\
    \        if (b & 1) ans = ans * a;\n        a = a * a;\n        b >>= 1;\n   \
    \ }\n    return ans;\n}\n#line 4 \"Math/ModInt.hpp\"\n\ntemplate<std::signed_integral\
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
    \ lhs.val == rhs.val; }\n};\n#line 2 \"Math/Matrix.hpp\"\n\ntemplate<typename\
    \ T>\nstruct Matrix {\n    int n, m;\n    std::vector<std::valarray<T>> mat;\n\
    \    Matrix(int _n = 0, int _m = 0): n(_n), m(_m), mat(n, std::valarray(T(0),\
    \ m)) {}\n    Matrix(std::initializer_list<std::initializer_list<T>> list) {\n\
    \        n = list.size();\n        m = n > 0 ? list.begin()->size() : 0;\n   \
    \     mat.reserve(n);\n        for (const auto &row : list) {\n            assert(std::ssize(row)\
    \ == m);\n            mat.emplace_back(row);\n        }\n    }\n    static Matrix\
    \ identity(int n) {\n        Matrix res(n, n);\n        for (int i = 0; i < n;\
    \ i++) res.mat[i][i] = T(1);\n        return res;\n    }\n    static Matrix zero(int\
    \ n, int m) { return Matrix(n, m); }\n    std::valarray<T> &operator[](int i)\
    \ {\n        return mat[i];\n    }\n    Matrix operator*(const Matrix &rhs) const\
    \ {\n        assert(m == rhs.n);\n        Matrix res(n, rhs.m);\n        for (int\
    \ i = 0; i < n; i++)\n            for (int k = 0; k < m; k++)\n              \
    \  for (int j = 0; j < rhs.m; j++)\n                    res.mat[i][j] = res.mat[i][j]\
    \ + mat[i][k] * rhs.mat[k][j];\n        return res;\n    }\n    Matrix &operator+=(const\
    \ Matrix &rhs) {\n        assert(n == rhs.n && m == rhs.m);\n        for (int\
    \ i = 0; i < n; i++)\n            mat[i] += rhs.mat[i];\n        return *this;\n\
    \    }\n    Matrix &operator-=(const Matrix &rhs) {\n        assert(n == rhs.n\
    \ && m == rhs.m);\n        for (int i = 0; i < n; i++)\n            mat[i] -=\
    \ rhs.mat[i];\n        return *this;\n    }\n    Matrix &operator*=(const T &scalar)\
    \ {\n        for (int i = 0; i < n; i++)\n            mat[i] *= scalar;\n    \
    \    return *this;\n    }\n    friend Matrix operator+(Matrix lhs, const Matrix\
    \ &rhs) { return lhs += rhs; }\n    friend Matrix operator-(Matrix lhs, const\
    \ Matrix &rhs) { return lhs -= rhs; }\n    friend Matrix operator*(Matrix mat,\
    \ const T &scalar) { return mat *= scalar; }\n    friend Matrix operator*(const\
    \ T &scalar, Matrix mat) { return mat *= scalar; }\n    Matrix operator-() { return\
    \ zero(n, m) - *this; }\n    Matrix transpose() {\n        Matrix res(m, n);\n\
    \        for (int i = 0; i < n; i++)\n            for (int j = 0; j < m; j++)\n\
    \                res.mat[j][i] = mat[i][j];\n        return res;\n    }\n};\n\
    #line 7 \"test/library_checker/linear_algebra/pow_of_matrix.test.cpp\"\n\nint\
    \ main(){\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\n\
    \    int n;\n    long long K;\n    std::cin >> n >> K;\n\n    const long long\
    \ MOD = 998244353;\n    using modint = ModInt<long long, MOD>;\n    using matrix\
    \ = Matrix<modint>;\n\n    matrix a(n, n);\n    for (int i = 0; i < n; i++)\n\
    \        for (int j = 0; j < n; j++)\n            std::cin >> a[i][j];\n\n   \
    \ matrix c = fast_pow(a, K, matrix::identity(n));\n    for (int i = 0; i < n;\
    \ i++)\n        for (int j = 0; j < n; j++)\n            std::cout << c[i][j]\
    \ << \" \\n\"[j == n - 1];\n\n\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/pow_of_matrix\"\n\n#include\
    \ <cassert>\n#include <bits/stdc++.h>\n#include \"Math/ModInt.hpp\"\n#include\
    \ \"Math/Matrix.hpp\"\n\nint main(){\n    std::ios_base::sync_with_stdio(false);\n\
    \    std::cin.tie(0);\n\n    int n;\n    long long K;\n    std::cin >> n >> K;\n\
    \n    const long long MOD = 998244353;\n    using modint = ModInt<long long, MOD>;\n\
    \    using matrix = Matrix<modint>;\n\n    matrix a(n, n);\n    for (int i = 0;\
    \ i < n; i++)\n        for (int j = 0; j < n; j++)\n            std::cin >> a[i][j];\n\
    \n    matrix c = fast_pow(a, K, matrix::identity(n));\n    for (int i = 0; i <\
    \ n; i++)\n        for (int j = 0; j < n; j++)\n            std::cout << c[i][j]\
    \ << \" \\n\"[j == n - 1];\n\n\n}\n"
  dependsOn:
  - Math/ModInt.hpp
  - Math/FastPow.hpp
  - Math/Matrix.hpp
  isVerificationFile: true
  path: test/library_checker/linear_algebra/pow_of_matrix.test.cpp
  requiredBy: []
  timestamp: '2026-10-17 00:36:21+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/library_checker/linear_algebra/pow_of_matrix.test.cpp
layout: document
redirect_from:
- /verify/test/library_checker/linear_algebra/pow_of_matrix.test.cpp
- /verify/test/library_checker/linear_algebra/pow_of_matrix.test.cpp.html
title: test/library_checker/linear_algebra/pow_of_matrix.test.cpp
---
