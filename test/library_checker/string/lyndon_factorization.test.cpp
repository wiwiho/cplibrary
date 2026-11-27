#define PROBLEM "https://judge.yosupo.jp/problem/lyndon_factorization"

#include <cassert>
#include <bits/stdc++.h>
#include "String/LyndonFactorization.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    std::string s;
    std::cin >> s;
    auto a = lyndon_factorization(s);
    for (int i = 0; i < std::ssize(a); i++) std::cout << a[i] << " \n"[i + 1 == std::ssize(a)];
}
