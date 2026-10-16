#define PROBLEM "https://judge.yosupo.jp/problem/matrix_product"

#include <cassert>
#include <bits/stdc++.h>
#include "Math/ModInt.hpp"
#include "Math/GaussJordanElimination.hpp"

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, m, k;
    std::cin >> n >> m >> k;

    const long long MOD = 998244353;
    using modint = ModInt<long long, MOD>;
    using matrix = Matrix<modint>;

    matrix a(n, m), b(m, k);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            std::cin >> a[i][j];
    for (int i = 0; i < m; i++)
        for (int j = 0; j < k; j++)
            std::cin >> b[i][j];
    matrix c = a * b;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < k; j++)
            std::cout << c[i][j] << " \n"[j == k - 1];


}
