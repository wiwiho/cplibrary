#define PROBLEM "https://judge.yosupo.jp/problem/system_of_linear_equations"

#include <cassert>
#include <bits/stdc++.h>
#include "Math/ModInt.hpp"
#include "Math/LinearEquation.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    using modint = ModInt<long long, 998244353>;
    int n, m;
    std::cin >> n >> m;
    Matrix<modint> a(n, m);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            std::cin >> a[i][j];
    std::vector<modint> b(n);
    for (auto &v : b) std::cin >> v;

    auto sol = solve_linear_equation(a, b);
    if (!sol) {
        std::cout << "-1\n";
        return 0;
    }
    auto print = [&](const std::vector<modint> &v) {
        for (int j = 0; j < m; j++) std::cout << v[j] << " \n"[j == m - 1];
    };
    std::cout << sol->basis.size() << "\n";
    print(sol->x);
    for (auto &h : sol->basis) print(h);
}
