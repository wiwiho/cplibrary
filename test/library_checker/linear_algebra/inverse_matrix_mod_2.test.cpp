#define PROBLEM "https://judge.yosupo.jp/problem/inverse_matrix_mod_2"

#include <cassert>
#include <bits/stdc++.h>
#include "Math/GaussJordanEliminationF2.hpp"

// the input and output have column j at s[j], the reverse of DynamicBitset strings
DynamicBitset read_row() {
    std::string s;
    std::cin >> s;
    std::ranges::reverse(s);
    return DynamicBitset(s);
}
void print_row(const DynamicBitset &r) {
    std::string s = r.to_string();
    std::ranges::reverse(s);
    std::cout << s << "\n";
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    MatrixF2 a(n, n);
    for (int i = 0; i < n; i++) a[i] = read_row();
    auto inv = matrix_inverse(a);
    if (!inv) {
        std::cout << "-1\n";
        return 0;
    }
    for (int i = 0; i < n; i++) print_row((*inv)[i]);
}
