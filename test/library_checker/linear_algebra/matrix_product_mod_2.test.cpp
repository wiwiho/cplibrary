#define PROBLEM "https://judge.yosupo.jp/problem/matrix_product_mod_2"

#include <cassert>
#include <bits/stdc++.h>
#include "Math/MatrixF2.hpp"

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

    int n, m, k;
    std::cin >> n >> m >> k;
    MatrixF2 a(n, m), b(m, k);
    for (int i = 0; i < n; i++) a[i] = read_row();
    for (int i = 0; i < m; i++) b[i] = read_row();
    MatrixF2 c = a * b;
    for (int i = 0; i < n; i++) print_row(c[i]);
}
