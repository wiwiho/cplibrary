#define PROBLEM "https://judge.yosupo.jp/problem/vertex_add_path_sum"

#include <cassert>
#include <bits/stdc++.h>
#include "Graph/HLD.hpp"
#include "DataStructure/BIT.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto &x : a) std::cin >> x;
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        std::cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    RootedTree t(g);
    HLD hld(t);
    BIT<long long> bit(n);
    for (int v = 0; v < n; v++) bit.modify(t.in[v] + 1, a[v]);
    while (q--) {
        int type, x, y;
        std::cin >> type >> x >> y;
        if (type == 0) {
            bit.modify(t.in[x] + 1, y);
        } else {
            long long ans = 0;
            hld.path(x, y, false, [&](int l, int r, bool) { ans += bit.query(r) - bit.query(l); });
            std::cout << ans << "\n";
        }
    }
}
