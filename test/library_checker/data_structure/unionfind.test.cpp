#define PROBLEM "https://judge.yosupo.jp/problem/unionfind"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/DSU.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, q;
    std::cin >> n >> q;
    DSU dsu(n);
    while (q--) {
        int t, u, v;
        std::cin >> t >> u >> v;
        if (t == 0) dsu.unionDSU(u, v);
        else std::cout << dsu.same(u, v) << "\n";
    }
}
