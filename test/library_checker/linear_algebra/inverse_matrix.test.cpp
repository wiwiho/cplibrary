#define PROBLEM "https://judge.yosupo.jp/problem/inverse_matrix"

#include <cassert>
#include <bits/stdc++.h>
#include "Math/ModInt.hpp"
#include "Math/GaussJordanElimination.hpp"

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n;
    std::cin >> n;

    const long long MOD = 998244353;
    using modint = ModInt<long long, MOD>;
    using matrix = Matrix<modint>;

    matrix a(n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            std::cin >> a[i][j];

    GaussJordan elim(a, true);
    if (elim.rank < n) {
        std::cout << "-1\n";
        return 0;
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            std::cout << elim.inv[i][j] << " \n"[j == n - 1];


}
