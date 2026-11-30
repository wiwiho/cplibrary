#define PROBLEM "https://judge.yosupo.jp/problem/static_range_frequency"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/Discretizer.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int &x : a) std::cin >> x;
    Discretizer<int> d(a);
    std::vector<int> c = d.compress(a);
    std::vector<std::vector<int>> pos(d.size());
    for (int i = 0; i < n; i++) pos[c[i]].emplace_back(i);
    while (q--) {
        int l, r, x;
        std::cin >> l >> r >> x;
        int i = d.id(x);
        if (i == -1) {
            std::cout << 0 << "\n";
            continue;
        }
        auto &p = pos[i];
        std::cout << std::ranges::lower_bound(p, r) - std::ranges::lower_bound(p, l) << "\n";
    }
}
