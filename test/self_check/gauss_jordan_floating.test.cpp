#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Math/GaussJordanElimination.hpp"
#include "Math/LinearEquation.hpp"

// Checks GaussJordan with double, where pivots need partial pivoting and eps.
int main() {
    std::mt19937 rng(12345);
    auto rnd = [&] { return std::uniform_real_distribution<double>(-10, 10)(rng); };
    auto close = [](double x, double y) { return std::abs(x - y) <= 1e-6 * std::max(1.0, std::abs(y)); };

    // needs a row swap: the naive first nonzero pivot 1e-20 loses everything
    Matrix<double> s{ {1e-20, 1}, {1, 1} };
    auto si = matrix_inverse(s);
    assert(si && close((*si)[0][0], -1) && close((*si)[0][1], 1) && close((*si)[1][0], 1));
    assert(close(matrix_det(s), -1));

    for (int iter = 0; iter < 200; iter++) {
        int n = rng() % 8 + 1, m = rng() % 8 + 1, r = rng() % (std::min(n, m) + 1);
        // a = b * c has rank r almost surely
        Matrix<double> b(n, r), c(r, m);
        for (int i = 0; i < n; i++) for (int j = 0; j < r; j++) b[i][j] = rnd();
        for (int i = 0; i < r; i++) for (int j = 0; j < m; j++) c[i][j] = rnd();
        Matrix<double> a = r ? b * c : Matrix<double>(n, m);
        GaussJordan elim(a, true);
        assert(elim.rank == r && matrix_rank(a) == r);
        Matrix<double> pa = elim.inv * a;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) assert(std::abs(pa[i][j] - elim.rref[i][j]) < 1e-6);

        // a x = a x0 is solvable and every returned vector solves it
        std::vector<double> x0(m), rhs(n, 0);
        for (auto &v : x0) v = rnd();
        for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) rhs[i] += a[i][j] * x0[j];
        auto sol = solve_linear_equation(a, rhs);
        assert(sol && std::ssize(sol->basis) == m - r);
        for (int i = 0; i < n; i++) {
            double s1 = 0;
            for (int j = 0; j < m; j++) s1 += a[i][j] * sol->x[j];
            assert(close(s1, rhs[i]));
            for (auto &h : sol->basis) {
                double s2 = 0;
                for (int j = 0; j < m; j++) s2 += a[i][j] * h[j];
                assert(std::abs(s2) < 1e-6);
            }
        }

        if (n == m) {
            auto inv = matrix_inverse(a);
            assert(inv.has_value() == (r == n));
            if (inv) {
                Matrix<double> id = *inv * a;
                for (int i = 0; i < n; i++)
                    for (int j = 0; j < n; j++) assert(std::abs(id[i][j] - (i == j)) < 1e-6);
                // det(a^-1) = 1 / det(a)
                assert(close(matrix_det(a) * matrix_det(*inv), 1));
            } else {
                assert(matrix_det(a) == 0);
            }
        }
    }
}
