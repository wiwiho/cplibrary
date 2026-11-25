#define PROBLEM "https://judge.yosupo.jp/problem/vertex_add_subtree_sum"

#include <cassert>
#include <bits/stdc++.h>
#include "Graph/RootedTree.hpp"
#include "DataStructure/BIT.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto &x : a) std::cin >> x;
    std::vector<int> par(n, -1);
    for (int i = 1; i < n; i++) std::cin >> par[i];
    auto t = RootedTree::from_parents(par);
    BIT<long long> bit(n);
    for (int v = 0; v < n; v++) bit.modify(t.in[v] + 1, a[v]);
    while (q--) {
        int type, u;
        std::cin >> type >> u;
        if (type == 0) {
            int x;
            std::cin >> x;
            bit.modify(t.in[u] + 1, x);
        } else {
            std::cout << bit.query(t.out[u]) - bit.query(t.in[u]) << "\n";
        }
    }
}
