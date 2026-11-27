#define PROBLEM "https://judge.yosupo.jp/problem/enumerate_palindromes"

#include <cassert>
#include <bits/stdc++.h>
#include "String/Manacher.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    std::string s;
    std::cin >> s;
    auto r = manacher(s);
    for (int i = 0; i < std::ssize(r); i++) std::cout << r[i] << " \n"[i + 1 == std::ssize(r)];
}
