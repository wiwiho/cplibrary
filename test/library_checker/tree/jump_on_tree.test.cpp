#define PROBLEM "https://judge.yosupo.jp/problem/jump_on_tree"

#include <cassert>
#include <bits/stdc++.h>
#include "Graph/BinaryLifting.hpp"
#include "Graph/HLD.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    Graph<false> g(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        std::cin >> u >> v;
        g.add_edge(u, v);
    }
    RootedTree t(g);
    BinaryLifting bl(t);
    HLD hld(t);
    while (q--) {
        int u, v, k;
        std::cin >> u >> v >> k;
        int x = path_kth(bl, u, v, k);
        assert(x == path_kth(hld, u, v, k));
        std::cout << x << "\n";
    }
}
