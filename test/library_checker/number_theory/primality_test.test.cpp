#define PROBLEM "https://judge.yosupo.jp/problem/primality_test"

#include <cassert>
#include <bits/stdc++.h>
#include "Math/MillerRabin.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;
    while (q--) {
        std::uint64_t n;
        std::cin >> n;
        std::cout << (miller_rabin(n) ? "Yes" : "No") << "\n";
    }
}
