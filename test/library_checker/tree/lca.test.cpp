#define PROBLEM "https://judge.yosupo.jp/problem/lca"

#include <cassert>
#include <bits/stdc++.h>
#include "Graph/BinaryLifting.hpp"
#include "Graph/HLD.hpp"
#include "Graph/SparseTableLCA.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<std::vector<int>> g(n);
    for (int i = 1; i < n; i++) {
        int p;
        std::cin >> p;
        g[p].push_back(i);
        g[i].push_back(p);
    }
    RootedTree t(g, 0);
    BinaryLifting bl(t);
    HLD hld(t);
    SparseTableLCA st(t);
    while (q--) {
        int u, v;
        std::cin >> u >> v;
        int w = bl.lca(u, v);
        assert(w == hld.lca(u, v) && w == st.lca(u, v));
        std::cout << w << "\n";
    }
}
