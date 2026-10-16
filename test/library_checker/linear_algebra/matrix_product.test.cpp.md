---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Math/FastPow.hpp
    title: Math/FastPow.hpp
  - icon: ':heavy_check_mark:'
    path: Math/GaussJordanElimination.hpp
    title: Math/GaussJordanElimination.hpp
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
    PROBLEM: https://judge.yosupo.jp/problem/matrix_product
    links:
    - https://judge.yosupo.jp/problem/matrix_product
  bundledCode: "#line 1 \"test/library_checker/linear_algebra/matrix_product.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/matrix_product\"\n\n#include\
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
    \ lhs.val == rhs.val; }\n};\n#line 2 \"Math/GaussJordanElimination.hpp\"\n\n#line\
    \ 2 \"Math/Matrix.hpp\"\n\ntemplate<typename T>\nstruct Matrix {\n    int n, m;\n\
    \    std::vector<std::valarray<T>> mat;\n    Matrix(int _n = 0, int _m = 0): n(_n),\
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
    \ rank++;\n        }\n        if (rank < n) det = T(0);\n    }\n};\n#line 7 \"\
    test/library_checker/linear_algebra/matrix_product.test.cpp\"\n\nint main(){\n\
    \    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\n    int n,\
    \ m, k;\n    std::cin >> n >> m >> k;\n\n    const long long MOD = 998244353;\n\
    \    using modint = ModInt<long long, MOD>;\n    using matrix = Matrix<modint>;\n\
    \n    matrix a(n, m), b(m, k);\n    for (int i = 0; i < n; i++)\n        for (int\
    \ j = 0; j < m; j++)\n            std::cin >> a[i][j];\n    for (int i = 0; i\
    \ < m; i++)\n        for (int j = 0; j < k; j++)\n            std::cin >> b[i][j];\n\
    \    matrix c = a * b;\n    for (int i = 0; i < n; i++)\n        for (int j =\
    \ 0; j < k; j++)\n            std::cout << c[i][j] << \" \\n\"[j == k - 1];\n\n\
    \n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/matrix_product\"\n\n#include\
    \ <cassert>\n#include <bits/stdc++.h>\n#include \"Math/ModInt.hpp\"\n#include\
    \ \"Math/GaussJordanElimination.hpp\"\n\nint main(){\n    std::ios_base::sync_with_stdio(false);\n\
    \    std::cin.tie(0);\n\n    int n, m, k;\n    std::cin >> n >> m >> k;\n\n  \
    \  const long long MOD = 998244353;\n    using modint = ModInt<long long, MOD>;\n\
    \    using matrix = Matrix<modint>;\n\n    matrix a(n, m), b(m, k);\n    for (int\
    \ i = 0; i < n; i++)\n        for (int j = 0; j < m; j++)\n            std::cin\
    \ >> a[i][j];\n    for (int i = 0; i < m; i++)\n        for (int j = 0; j < k;\
    \ j++)\n            std::cin >> b[i][j];\n    matrix c = a * b;\n    for (int\
    \ i = 0; i < n; i++)\n        for (int j = 0; j < k; j++)\n            std::cout\
    \ << c[i][j] << \" \\n\"[j == k - 1];\n\n\n}\n"
  dependsOn:
  - Math/ModInt.hpp
  - Math/FastPow.hpp
  - Math/GaussJordanElimination.hpp
  - Math/Matrix.hpp
  isVerificationFile: true
  path: test/library_checker/linear_algebra/matrix_product.test.cpp
  requiredBy: []
  timestamp: '2026-10-17 00:36:21+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/library_checker/linear_algebra/matrix_product.test.cpp
layout: document
redirect_from:
- /verify/test/library_checker/linear_algebra/matrix_product.test.cpp
- /verify/test/library_checker/linear_algebra/matrix_product.test.cpp.html
title: test/library_checker/linear_algebra/matrix_product.test.cpp
---
