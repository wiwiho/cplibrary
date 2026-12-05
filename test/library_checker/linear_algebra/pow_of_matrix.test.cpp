#define PROBLEM "https://judge.yosupo.jp/problem/pow_of_matrix"

#include <cassert>
#include <bits/stdc++.h>
#include "Math/ModInt.hpp"
#include "Math/Matrix.hpp"

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n;
    long long K;
    std::cin >> n >> K;

    const long long MOD = 998244353;
    using modint = ModInt<long long, MOD>;
    using matrix = Matrix<modint>;

    matrix a(n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            std::cin >> a[i][j];

    matrix c = fast_pow(a, K, std::multiplies<>(), matrix::identity(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            std::cout << c[i][j] << " \n"[j == n - 1];


}
