#pragma once

#include "Matrix.hpp"

// eps is used only when T is floating-point
template<typename T, auto eps = 1e-9>
struct GaussJordan {
    int rank = 0;
    T det = T(1); // meaningful only when n == m
    Matrix<T> rref, inv; // inv * a == rref
    std::vector<int> cols; // pivot column of each of the first rank rows
    static bool is_zero(const T &x) {
        if constexpr (std::floating_point<T>) return std::abs(x) <= eps;
        else return x == T(0);
    }
    GaussJordan(const Matrix<T> &a, bool compute_inv = false):
            rref(a), inv(compute_inv ? Matrix<T>::identity(a.n) : Matrix<T>()) {
        int n = rref.n, m = rref.m;
        for (int i = 0; i < m && rank < n; i++) {
            int piv = -1;
            for (int j = rank; j < n; j++) {
                if (is_zero(rref[j][i])) continue;
                if constexpr (std::floating_point<T>) {
                    if (piv == -1 || std::abs(rref[j][i]) > std::abs(rref[piv][i])) piv = j;
                } else {
                    piv = j;
                    break;
                }
            }
            if (piv == -1) continue;
            if (piv != rank) {
                rref[piv].swap(rref[rank]);
                if (compute_inv) inv[piv].swap(inv[rank]);
                det = -det;
            }
            T p = rref[rank][i];
            det = det * p;
            rref[rank] *= T(1) / p;
            if (compute_inv) inv[rank] *= T(1) / p;
            for (int j = 0; j < n; j++) {
                if (j == rank || rref[j][i] == T(0)) continue;
                T c = rref[j][i];
                rref[j] -= rref[rank] * c;
                if (compute_inv) inv[j] -= inv[rank] * c;
            }
            cols.emplace_back(i);
            rank++;
        }
        if (rank < n) det = T(0);
    }
};

template<typename T>
int matrix_rank(const Matrix<T> &a) { return GaussJordan(a).rank; }

template<typename T>
T matrix_det(const Matrix<T> &a) {
    assert(a.n == a.m);
    return GaussJordan(a).det;
}

// nullopt if a is singular
template<typename T>
std::optional<Matrix<T>> matrix_inverse(const Matrix<T> &a) {
    assert(a.n == a.m);
    GaussJordan elim(a, true);
    if (elim.rank < a.n) return std::nullopt;
    return std::move(elim.inv);
}
