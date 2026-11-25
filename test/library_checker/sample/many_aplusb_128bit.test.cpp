#define PROBLEM "https://judge.yosupo.jp/problem/many_aplusb_128bit"

#include <cassert>
#include <bits/stdc++.h>
#include "Numeric/BigInt.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        BigInt<4> a, b;
        std::cin >> a >> b;
        std::cout << a + b << "\n";
    }
}
