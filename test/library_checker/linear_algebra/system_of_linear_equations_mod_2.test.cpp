#define PROBLEM "https://judge.yosupo.jp/problem/system_of_linear_equations_mod_2"

#include <cassert>
#include <bits/stdc++.h>
#include "Math/LinearEquationF2.hpp"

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

    int n, m;
    std::cin >> n >> m;
    MatrixF2 a(n, m);
    for (int i = 0; i < n; i++) a[i] = read_row();
    DynamicBitset b = read_row();
    auto sol = solve_linear_equation(a, b);
    if (!sol) {
        std::cout << "-1\n";
        return 0;
    }
    std::cout << sol->basis.size() << "\n";
    print_row(sol->x);
    for (auto &h : sol->basis) print_row(h);
}
