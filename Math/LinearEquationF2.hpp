#pragma once

#include "GaussJordanEliminationF2.hpp"

struct LinearSolutionF2 {
    DynamicBitset x;                   // one solution
    std::vector<DynamicBitset> basis;  // basis of the solutions of a y = 0
};

// Every solution of a x = b is x + a linear combination of basis; nullopt if there is none
inline std::optional<LinearSolutionF2> solve_linear_equation(const MatrixF2 &a, const DynamicBitset &b) {
    assert(b.size() == a.n);
    int n = a.n, m = a.m;
    MatrixF2 aug = a;
    aug.m = m + 1;
    for (int i = 0; i < n; i++) aug[i].resize(m + 1), aug[i].set(m, b[i]);
    GaussJordanF2 elim(aug);
    auto &cols = elim.cols;
    if (!cols.empty() && cols.back() == m) return std::nullopt;
    LinearSolutionF2 res{DynamicBitset(m), {}};
    std::vector<bool> is_pivot(m);
    for (int i = 0; i < elim.rank; i++) {
        res.x.set(cols[i], elim.rref[i][m]);
        is_pivot[cols[i]] = true;
    }
    for (int j = 0; j < m; j++) {
        if (is_pivot[j]) continue;
        DynamicBitset h(m);
        h.set(j);
        for (int i = 0; i < elim.rank; i++) h.set(cols[i], elim.rref[i][j]);
        res.basis.emplace_back(std::move(h));
    }
    return res;
}
