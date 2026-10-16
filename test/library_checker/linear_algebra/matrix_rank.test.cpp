#define PROBLEM "https://judge.yosupo.jp/problem/matrix_rank"

#include <cassert>
#include <bits/stdc++.h>
#include "Math/ModInt.hpp"
#include "Math/GaussJordanElimination.hpp"

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, m;
    std::cin >> n >> m;

    const long long MOD = 998244353;
    using modint = ModInt<long long, MOD>;
    using matrix = Matrix<modint>;

    matrix a(n, m);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            std::cin >> a[i][j];
    GaussJordan elim(a);
    std::cout << elim.rank << "\n";

}
