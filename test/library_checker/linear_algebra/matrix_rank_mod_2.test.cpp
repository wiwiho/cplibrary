#define PROBLEM "https://judge.yosupo.jp/problem/matrix_rank_mod_2"

#include <cassert>
#include <bits/stdc++.h>
#include "Math/GaussJordanEliminationF2.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    if (n == 0 || m == 0) {
        std::cout << "0\n";
        return 0;
    }
    // NM <= 2^24 but n may be 2^24 alone: store the transpose when n > m
    bool tr = n > m;
    MatrixF2 a(tr ? m : n, tr ? n : m);
    std::string s;
    for (int i = 0; i < n; i++) {
        std::cin >> s;
        for (int j = 0; j < m; j++)
            if (s[j] == '1') tr ? a[j].set(i) : a[i].set(j);
    }
    std::cout << matrix_rank(a) << "\n";
}
