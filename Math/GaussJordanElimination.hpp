#pragma once

#include "Matrix.hpp"

template<typename T>
struct GaussJordan {
    int rank = 0; T det = 1; // UB if n!=m
    Matrix<T> rref, inv;
    std::vector<int> cols;
    GaussJordan(const Matrix<T> &_rref, bool compute_inv = false): 
            rref(_rref), inv(compute_inv ? Matrix<T>::identity(rref.n) : 0) {
        if (rref.mat.empty()) return;
        int n = rref.n, m = rref.m;
        auto swap_row = [&](int x, int y) {
            rref[x].swap(rref[y]); 
            if (compute_inv) inv[x].swap(inv[y]);
            if (x != y) det = -det;
        };
        auto mul_row = [&](int x, T mul) {
            rref[x] *= mul;
            if (compute_inv) inv[x] *= mul;
            det = det / mul;
        };
        auto minus_row = [&](int x, int y, T mul) {
            rref[x] -= rref[y] * mul;
            if (compute_inv) inv[x] -= inv[y] * mul;
        };
        for (int i = 0; i < m; i++) {
            int cnt = -1;
            for (int j = n - 1; j >= rank; j--)
                if (rref[j][i] != T(0)) cnt = j;
            if (cnt == -1) continue;
            swap_row(rank, cnt);
            mul_row(rank, T(1) / rref[rank][i]);
            for (int j = 0; j < n; j++)
                if (j != rank) minus_row(j, rank, rref[j][i]);
            cols.emplace_back(i); rank++;
        }
        if (rank < n) det = T(0);
    }
};
