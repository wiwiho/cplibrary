#pragma once

#include "GaussJordanElimination.hpp"

template<typename T>
struct LinearSolution {
    std::vector<T> x;                  // one solution
    std::vector<std::vector<T>> basis; // basis of the solutions of a y = 0
};

// Every solution of a x = b is x + a linear combination of basis; nullopt if there is none
template<typename T>
std::optional<LinearSolution<T>> solve_linear_equation(const Matrix<T> &a, const std::vector<T> &b) {
    assert(std::ssize(b) == a.n);
    int n = a.n, m = a.m;
    Matrix<T> aug(n, m + 1);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) aug[i][j] = a.mat[i][j];
        aug[i][m] = b[i];
    }
    GaussJordan<T> elim(aug);
    auto &cols = elim.cols;
    if (!cols.empty() && cols.back() == m) return std::nullopt;
    LinearSolution<T> res{std::vector<T>(m, T(0)), {}};
    std::vector<bool> is_pivot(m);
    for (int i = 0; i < elim.rank; i++) {
        res.x[cols[i]] = elim.rref[i][m];
        is_pivot[cols[i]] = true;
    }
    for (int j = 0; j < m; j++) {
        if (is_pivot[j]) continue;
        std::vector<T> h(m, T(0));
        h[j] = T(1);
        for (int i = 0; i < elim.rank; i++) h[cols[i]] = -elim.rref[i][j];
        res.basis.emplace_back(std::move(h));
    }
    return res;
}
