#define PROBLEM "https://judge.yosupo.jp/problem/zalgorithm"

#include <cassert>
#include <bits/stdc++.h>
#include "String/ZFunction.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    std::string s;
    std::cin >> s;
    auto z = z_function(s);
    for (int i = 0; i < std::ssize(z); i++) std::cout << z[i] << " \n"[i + 1 == std::ssize(z)];
}
