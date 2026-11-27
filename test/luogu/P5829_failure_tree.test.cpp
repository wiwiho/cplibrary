#define PROBLEM "https://www.luogu.com.cn/problem/P5829"
#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "String/KMP.hpp"
#include "String/AutomatonGraph.hpp"
#include "Graph/SparseTableLCA.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    std::string s;
    int m;
    std::cin >> s >> m;
    KMP kmp(s);
    RootedTree t = link_tree(kmp);
    SparseTableLCA lca(t);
    while (m--) {
        int p, q;
        std::cin >> p >> q;
        // a border of a prefix is a proper ancestor in the border tree
        int w = lca.lca(kmp.link[p], kmp.link[q]);
        std::cout << w << "\n";
    }
}
