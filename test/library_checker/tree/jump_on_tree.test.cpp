#define PROBLEM "https://judge.yosupo.jp/problem/jump_on_tree"

#include <cassert>
#include <bits/stdc++.h>
#include "Graph/TreeTools.hpp"

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);
    
    int n, q;
    std::cin >> n >> q;

    TreeTools tree(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        std::cin >> u >> v;
        tree.add_edge(u, v);
    }
    tree.build_tree();
    tree.build_anc();
    auto query = [&](int s, int t, int i) {
        int lca = tree.get_lca(s, t);
        int d = tree.get_dis(s, t);
        if (i > d) return -1;
        if (i <= tree.dpt[s] - tree.dpt[lca]) return tree.jump(s, i);
        return tree.jump(t, d - i);
        
    };
    while (q--) {
        int u, v, i;
        std::cin >> u >> v >> i;
        std::cout << query(u, v, i) << "\n";
    }

}
