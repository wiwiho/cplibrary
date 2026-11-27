---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: Math/GaussJordanElimination.hpp
    title: Math/GaussJordanElimination.hpp
  _extendedVerifiedWith:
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
  bundledCode: "#line 2 \"Math/Matrix.hpp\"\n\ntemplate<typename T>\nstruct Matrix\
    \ {\n    int n, m;\n    std::vector<std::valarray<T>> mat;\n    Matrix(int _n\
    \ = 0, int _m = 0): n(_n), m(_m), mat(n, std::valarray(T(0), m)) {}\n    Matrix(std::initializer_list<std::initializer_list<T>>\
    \ list) {\n        n = list.size();\n        m = n > 0 ? list.begin()->size()\
    \ : 0;\n        mat.reserve(n);\n        for (const auto &row : list) {\n    \
    \        assert(std::ssize(row) == m);\n            mat.emplace_back(row);\n \
    \       }\n    }\n    static Matrix identity(int n) {\n        Matrix res(n, n);\n\
    \        for (int i = 0; i < n; i++) res.mat[i][i] = T(1);\n        return res;\n\
    \    }\n    static Matrix zero(int n, int m) { return Matrix(n, m); }\n    std::valarray<T>\
    \ &operator[](int i) {\n        return mat[i];\n    }\n    Matrix operator*(const\
    \ Matrix &rhs) const {\n        assert(m == rhs.n);\n        Matrix res(n, rhs.m);\n\
    \        for (int i = 0; i < n; i++)\n            for (int k = 0; k < m; k++)\n\
    \                for (int j = 0; j < rhs.m; j++)\n                    res.mat[i][j]\
    \ = res.mat[i][j] + mat[i][k] * rhs.mat[k][j];\n        return res;\n    }\n \
    \   Matrix &operator+=(const Matrix &rhs) {\n        assert(n == rhs.n && m ==\
    \ rhs.m);\n        for (int i = 0; i < n; i++)\n            mat[i] += rhs.mat[i];\n\
    \        return *this;\n    }\n    Matrix &operator-=(const Matrix &rhs) {\n \
    \       assert(n == rhs.n && m == rhs.m);\n        for (int i = 0; i < n; i++)\n\
    \            mat[i] -= rhs.mat[i];\n        return *this;\n    }\n    Matrix &operator*=(const\
    \ T &scalar) {\n        for (int i = 0; i < n; i++)\n            mat[i] *= scalar;\n\
    \        return *this;\n    }\n    friend Matrix operator+(Matrix lhs, const Matrix\
    \ &rhs) { return lhs += rhs; }\n    friend Matrix operator-(Matrix lhs, const\
    \ Matrix &rhs) { return lhs -= rhs; }\n    friend Matrix operator*(Matrix mat,\
    \ const T &scalar) { return mat *= scalar; }\n    friend Matrix operator*(const\
    \ T &scalar, Matrix mat) { return mat *= scalar; }\n    Matrix operator-() { return\
    \ zero(n, m) - *this; }\n    Matrix transpose() {\n        Matrix res(m, n);\n\
    \        for (int i = 0; i < n; i++)\n            for (int j = 0; j < m; j++)\n\
    \                res.mat[j][i] = mat[i][j];\n        return res;\n    }\n};\n"
  code: "#pragma once\n\ntemplate<typename T>\nstruct Matrix {\n    int n, m;\n  \
    \  std::vector<std::valarray<T>> mat;\n    Matrix(int _n = 0, int _m = 0): n(_n),\
    \ m(_m), mat(n, std::valarray(T(0), m)) {}\n    Matrix(std::initializer_list<std::initializer_list<T>>\
    \ list) {\n        n = list.size();\n        m = n > 0 ? list.begin()->size()\
    \ : 0;\n        mat.reserve(n);\n        for (const auto &row : list) {\n    \
    \        assert(std::ssize(row) == m);\n            mat.emplace_back(row);\n \
    \       }\n    }\n    static Matrix identity(int n) {\n        Matrix res(n, n);\n\
    \        for (int i = 0; i < n; i++) res.mat[i][i] = T(1);\n        return res;\n\
    \    }\n    static Matrix zero(int n, int m) { return Matrix(n, m); }\n    std::valarray<T>\
    \ &operator[](int i) {\n        return mat[i];\n    }\n    Matrix operator*(const\
    \ Matrix &rhs) const {\n        assert(m == rhs.n);\n        Matrix res(n, rhs.m);\n\
    \        for (int i = 0; i < n; i++)\n            for (int k = 0; k < m; k++)\n\
    \                for (int j = 0; j < rhs.m; j++)\n                    res.mat[i][j]\
    \ = res.mat[i][j] + mat[i][k] * rhs.mat[k][j];\n        return res;\n    }\n \
    \   Matrix &operator+=(const Matrix &rhs) {\n        assert(n == rhs.n && m ==\
    \ rhs.m);\n        for (int i = 0; i < n; i++)\n            mat[i] += rhs.mat[i];\n\
    \        return *this;\n    }\n    Matrix &operator-=(const Matrix &rhs) {\n \
    \       assert(n == rhs.n && m == rhs.m);\n        for (int i = 0; i < n; i++)\n\
    \            mat[i] -= rhs.mat[i];\n        return *this;\n    }\n    Matrix &operator*=(const\
    \ T &scalar) {\n        for (int i = 0; i < n; i++)\n            mat[i] *= scalar;\n\
    \        return *this;\n    }\n    friend Matrix operator+(Matrix lhs, const Matrix\
    \ &rhs) { return lhs += rhs; }\n    friend Matrix operator-(Matrix lhs, const\
    \ Matrix &rhs) { return lhs -= rhs; }\n    friend Matrix operator*(Matrix mat,\
    \ const T &scalar) { return mat *= scalar; }\n    friend Matrix operator*(const\
    \ T &scalar, Matrix mat) { return mat *= scalar; }\n    Matrix operator-() { return\
    \ zero(n, m) - *this; }\n    Matrix transpose() {\n        Matrix res(m, n);\n\
    \        for (int i = 0; i < n; i++)\n            for (int j = 0; j < m; j++)\n\
    \                res.mat[j][i] = mat[i][j];\n        return res;\n    }\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: Math/Matrix.hpp
  requiredBy:
  - Math/GaussJordanElimination.hpp
  timestamp: '2026-10-17 00:36:21+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/linear_algebra/pow_of_matrix.test.cpp
  - test/library_checker/linear_algebra/matrix_det.test.cpp
  - test/library_checker/linear_algebra/inverse_matrix.test.cpp
  - test/library_checker/linear_algebra/matrix_product.test.cpp
  - test/library_checker/linear_algebra/matrix_rank.test.cpp
documentation_of: Math/Matrix.hpp
layout: document
redirect_from:
- /library/Math/Matrix.hpp
- /library/Math/Matrix.hpp.html
title: Math/Matrix.hpp
---
