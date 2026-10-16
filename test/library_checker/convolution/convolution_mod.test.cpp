#define PROBLEM "https://judge.yosupo.jp/problem/convolution_mod"

#include <cassert>
#include <bits/stdc++.h>
#include "Polynomial/NTT.hpp"

const int MOD = 998244353;
using modint = ModInt<int, MOD>;

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, m;
    std::cin >> n >> m;

    std::vector<modint> a(n), b(m);
    for (int i = 0; i < n; i++) std::cin >> a[i];
    for (int i = 0; i < m; i++) std::cin >> b[i];

    NTT<1 << 20, int, MOD, 3> ntt;
    std::vector<modint> c = ntt.convolution(a, b);
    for (int i = 0; i < std::ssize(c); i++)
        std::cout << c[i] << " \n"[i + 1 == std::ssize(c)];


}
