#define PROBLEM "https://judge.yosupo.jp/problem/lca"

#include <cassert>
#include <bits/stdc++.h>
#include "Graph/TreeTools.hpp"

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);
    
    int n, q;
    std::cin >> n >> q;

    TreeTools tree(n);
    for (int i = 1; i <= n - 1; i++) {
        int p;
        std::cin >> p;
        tree.add_edge(p, i);
    }
    tree.build_tree(0);
    tree.build_anc();
    while (q--) {
        int u, v;
        std::cin >> u >> v;
        std::cout << tree.get_lca(u, v) << "\n";
    }

}
