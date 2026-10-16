#pragma once

template<typename T>
struct Matrix {
    int n, m;
    std::vector<std::valarray<T>> mat;
    Matrix(int _n = 0, int _m = 0): n(_n), m(_m), mat(n, std::valarray(T(0), m)) {}
    Matrix(std::initializer_list<std::initializer_list<T>> list) {
        n = list.size();
        m = n > 0 ? list.begin()->size() : 0;
        mat.reserve(n);
        for (const auto &row : list) {
            assert(std::ssize(row) == m);
            mat.emplace_back(row);
        }
    }
    static Matrix identity(int n) {
        Matrix res(n, n);
        for (int i = 0; i < n; i++) res.mat[i][i] = T(1);
        return res;
    }
    static Matrix zero(int n, int m) { return Matrix(n, m); }
    std::valarray<T> &operator[](int i) {
        return mat[i];
    }
    Matrix operator*(const Matrix &rhs) const {
        assert(m == rhs.n);
        Matrix res(n, rhs.m);
        for (int i = 0; i < n; i++)
            for (int k = 0; k < m; k++)
                for (int j = 0; j < rhs.m; j++)
                    res.mat[i][j] = res.mat[i][j] + mat[i][k] * rhs.mat[k][j];
        return res;
    }
    Matrix &operator+=(const Matrix &rhs) {
        assert(n == rhs.n && m == rhs.m);
        for (int i = 0; i < n; i++)
            mat[i] += rhs.mat[i];
        return *this;
    }
    Matrix &operator-=(const Matrix &rhs) {
        assert(n == rhs.n && m == rhs.m);
        for (int i = 0; i < n; i++)
            mat[i] -= rhs.mat[i];
        return *this;
    }
    Matrix &operator*=(const T &scalar) {
        for (int i = 0; i < n; i++)
            mat[i] *= scalar;
        return *this;
    }
    friend Matrix operator+(Matrix lhs, const Matrix &rhs) { return lhs += rhs; }
    friend Matrix operator-(Matrix lhs, const Matrix &rhs) { return lhs -= rhs; }
    friend Matrix operator*(Matrix mat, const T &scalar) { return mat *= scalar; }
    friend Matrix operator*(const T &scalar, Matrix mat) { return mat *= scalar; }
    Matrix operator-() { return zero(n, m) - *this; }
    Matrix transpose() {
        Matrix res(m, n);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                res.mat[j][i] = mat[i][j];
        return res;
    }
};
