#pragma once

#include "MatrixF2.hpp"

struct GaussJordanF2 {
    int rank = 0;
    bool det = true; // meaningful only when n == m
    MatrixF2 rref, inv; // inv * a == rref
    std::vector<int> cols; // pivot column of each of the first rank rows
    GaussJordanF2(const MatrixF2 &a, bool compute_inv = false):
            rref(a), inv(compute_inv ? MatrixF2::identity(a.n) : MatrixF2()) {
        int n = rref.n, m = rref.m;
        for (int i = 0; i < m && rank < n; i++) {
            int piv = rank;
            while (piv < n && !rref[piv][i]) piv++;
            if (piv == n) continue;
            std::swap(rref[piv], rref[rank]);
            if (compute_inv) std::swap(inv[piv], inv[rank]);
            for (int j = 0; j < n; j++) {
                if (j == rank || !rref[j][i]) continue;
                rref[j] ^= rref[rank];
                if (compute_inv) inv[j] ^= inv[rank];
            }
            cols.emplace_back(i);
            rank++;
        }
        det = rank == n;
    }
};

inline int matrix_rank(const MatrixF2 &a) { return GaussJordanF2(a).rank; }

inline bool matrix_det(const MatrixF2 &a) {
    assert(a.n == a.m);
    return GaussJordanF2(a).det;
}

// nullopt if a is singular
inline std::optional<MatrixF2> matrix_inverse(const MatrixF2 &a) {
    assert(a.n == a.m);
    GaussJordanF2 elim(a, true);
    if (elim.rank < a.n) return std::nullopt;
    return std::move(elim.inv);
}
