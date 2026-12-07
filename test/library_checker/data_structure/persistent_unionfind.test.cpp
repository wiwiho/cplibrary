#define PROBLEM "https://judge.yosupo.jp/problem/persistent_unionfind"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/DSU.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, q;
    std::cin >> n >> q;
    // Version i + 1 is created by query i; version 0 is the initial graph.
    std::vector<int> t(q), u(q), v(q);
    std::vector<std::vector<int>> ch(q + 1);
    for (int i = 0; i < q; i++) {
        int k;
        std::cin >> t[i] >> k >> u[i] >> v[i];
        ch[k + 1].emplace_back(i + 1);
    }
    RollbackDSU dsu(n);
    std::vector<int> ans(q, -1);
    // A positive entry enters a version, a negative one leaves it.
    std::vector<int> stk{0};
    while (!stk.empty()) {
        int x = stk.back();
        stk.pop_back();
        if (x < 0) {
            if (t[-x - 1] == 0) dsu.undo();
            continue;
        }
        if (x > 0) {
            int i = x - 1;
            if (t[i] == 0) dsu.unionDSU(u[i], v[i]);
            else ans[i] = dsu.same(u[i], v[i]);
            stk.emplace_back(-x);
        }
        for (int y : ch[x]) stk.emplace_back(y);
    }
    for (int i = 0; i < q; i++)
        if (t[i] == 1) std::cout << ans[i] << "\n";
}
