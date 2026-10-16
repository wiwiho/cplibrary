---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Math/Matrix.hpp
    title: Math/Matrix.hpp
  _extendedRequiredBy: []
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
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Math/GaussJordanElimination.hpp\"\n\n#line 2 \"Math/Matrix.hpp\"\
    \n\ntemplate<typename T>\nstruct Matrix {\n    int n, m;\n    std::vector<std::valarray<T>>\
    \ mat;\n    Matrix(int _n = 0, int _m = 0): n(_n), m(_m), mat(n, std::valarray(T(0),\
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
    #line 4 \"Math/GaussJordanElimination.hpp\"\n\ntemplate<typename T>\nstruct GaussJordan\
    \ {\n    int rank = 0; T det = 1; // UB if n!=m\n    Matrix<T> rref, inv;\n  \
    \  std::vector<int> cols;\n    GaussJordan(const Matrix<T> &_rref, bool compute_inv\
    \ = false): \n            rref(_rref), inv(compute_inv ? Matrix<T>::identity(rref.n)\
    \ : 0) {\n        if (rref.mat.empty()) return;\n        int n = rref.n, m = rref.m;\n\
    \        auto swap_row = [&](int x, int y) {\n            rref[x].swap(rref[y]);\
    \ \n            if (compute_inv) inv[x].swap(inv[y]);\n            if (x != y)\
    \ det = -det;\n        };\n        auto mul_row = [&](int x, T mul) {\n      \
    \      rref[x] *= mul;\n            if (compute_inv) inv[x] *= mul;\n        \
    \    det = det / mul;\n        };\n        auto minus_row = [&](int x, int y,\
    \ T mul) {\n            rref[x] -= rref[y] * mul;\n            if (compute_inv)\
    \ inv[x] -= inv[y] * mul;\n        };\n        for (int i = 0; i < m; i++) {\n\
    \            int cnt = -1;\n            for (int j = n - 1; j >= rank; j--)\n\
    \                if (rref[j][i] != T(0)) cnt = j;\n            if (cnt == -1)\
    \ continue;\n            swap_row(rank, cnt);\n            mul_row(rank, T(1)\
    \ / rref[rank][i]);\n            for (int j = 0; j < n; j++)\n               \
    \ if (j != rank) minus_row(j, rank, rref[j][i]);\n            cols.emplace_back(i);\
    \ rank++;\n        }\n        if (rank < n) det = T(0);\n    }\n};\n"
  code: "#pragma once\n\n#include \"Matrix.hpp\"\n\ntemplate<typename T>\nstruct GaussJordan\
    \ {\n    int rank = 0; T det = 1; // UB if n!=m\n    Matrix<T> rref, inv;\n  \
    \  std::vector<int> cols;\n    GaussJordan(const Matrix<T> &_rref, bool compute_inv\
    \ = false): \n            rref(_rref), inv(compute_inv ? Matrix<T>::identity(rref.n)\
    \ : 0) {\n        if (rref.mat.empty()) return;\n        int n = rref.n, m = rref.m;\n\
    \        auto swap_row = [&](int x, int y) {\n            rref[x].swap(rref[y]);\
    \ \n            if (compute_inv) inv[x].swap(inv[y]);\n            if (x != y)\
    \ det = -det;\n        };\n        auto mul_row = [&](int x, T mul) {\n      \
    \      rref[x] *= mul;\n            if (compute_inv) inv[x] *= mul;\n        \
    \    det = det / mul;\n        };\n        auto minus_row = [&](int x, int y,\
    \ T mul) {\n            rref[x] -= rref[y] * mul;\n            if (compute_inv)\
    \ inv[x] -= inv[y] * mul;\n        };\n        for (int i = 0; i < m; i++) {\n\
    \            int cnt = -1;\n            for (int j = n - 1; j >= rank; j--)\n\
    \                if (rref[j][i] != T(0)) cnt = j;\n            if (cnt == -1)\
    \ continue;\n            swap_row(rank, cnt);\n            mul_row(rank, T(1)\
    \ / rref[rank][i]);\n            for (int j = 0; j < n; j++)\n               \
    \ if (j != rank) minus_row(j, rank, rref[j][i]);\n            cols.emplace_back(i);\
    \ rank++;\n        }\n        if (rank < n) det = T(0);\n    }\n};\n"
  dependsOn:
  - Math/Matrix.hpp
  isVerificationFile: false
  path: Math/GaussJordanElimination.hpp
  requiredBy: []
  timestamp: '2026-10-17 00:36:21+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/linear_algebra/matrix_product.test.cpp
  - test/library_checker/linear_algebra/inverse_matrix.test.cpp
  - test/library_checker/linear_algebra/matrix_rank.test.cpp
  - test/library_checker/linear_algebra/matrix_det.test.cpp
documentation_of: Math/GaussJordanElimination.hpp
layout: document
redirect_from:
- /library/Math/GaussJordanElimination.hpp
- /library/Math/GaussJordanElimination.hpp.html
title: Math/GaussJordanElimination.hpp
---
