#define PROBLEM "https://judge.yosupo.jp/problem/factorize"

#include <cassert>
#include <bits/stdc++.h>
#include "Math/PollardRho.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;
    while (q--) {
        std::uint64_t a;
        std::cin >> a;
        std::vector<std::uint64_t> ps;
        for (auto [p, e] : factorize(a))
            while (e--) ps.emplace_back(p);
        std::cout << ps.size();
        for (auto p : ps) std::cout << " " << p;
        std::cout << "\n";
    }
}
