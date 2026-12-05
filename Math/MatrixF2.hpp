#pragma once

#include "DataStructure/DynamicBitset.hpp"

// Matrix over F_2 with bitset rows; + is xor
struct MatrixF2 {
    int n, m;
    std::vector<DynamicBitset> mat;
    MatrixF2(int _n = 0, int _m = 0): n(_n), m(_m), mat(_n, DynamicBitset(_m)) {}
    static MatrixF2 identity(int k) {
        MatrixF2 res(k, k);
        for (int i = 0; i < k; i++) res[i].set(i);
        return res;
    }
    DynamicBitset &operator[](int i) { return mat[i]; }
    const DynamicBitset &operator[](int i) const { return mat[i]; }
    MatrixF2 &operator+=(const MatrixF2 &rhs) {
        assert(n == rhs.n && m == rhs.m);
        for (int i = 0; i < n; i++) mat[i] ^= rhs.mat[i];
        return *this;
    }
    friend MatrixF2 operator+(MatrixF2 lhs, const MatrixF2 &rhs) { return lhs += rhs; }
    friend MatrixF2 operator*(const MatrixF2 &lhs, const MatrixF2 &rhs) {
        assert(lhs.m == rhs.n);
        MatrixF2 res(lhs.n, rhs.m);
        for (int i = 0; i < lhs.n; i++)
            for (int k = lhs[i].find_first(); k < lhs.m; k = lhs[i].find_next(k))
                res[i] ^= rhs[k];
        return res;
    }
    MatrixF2 transpose() const {
        MatrixF2 res(m, n);
        for (int i = 0; i < n; i++)
            for (int j = mat[i].find_first(); j < m; j = mat[i].find_next(j))
                res[j].set(i);
        return res;
    }
    friend bool operator==(const MatrixF2 &, const MatrixF2 &) = default;
};
