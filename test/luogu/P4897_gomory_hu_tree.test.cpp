#define PROBLEM "https://www.luogu.com.cn/problem/P4897"
#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Graph/Graph.hpp"
#include "Graph/RootedTree.hpp"
#include "Graph/HLD.hpp"
#include "Flow/GomoryHu.hpp"
#include "DataStructure/SparseTable.hpp"

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);
    
    int n, m;
    std::cin >> n >> m;
    n++;

    Graph<false, int> g(n);
    for (int i = 0; i < m; i++) {
        int u, v, w;
        std::cin >> u >> v >> w;
        g.add_edge(u, v, w);
    }

    auto ret = gomory_hu(g);
    auto tree = RootedTree(ret);
    auto hld = HLD(tree);

    std::vector<int> par_edge_weight(n);
    for (int i = 1; i < n; i++) {
        int id = tree.par_edge[tree.order[i]];
        int weight = ret.edges[id].weight;
        par_edge_weight[i] = weight;
    }
    SparseTable<int> tab(n, par_edge_weight);

    int q;
    std::cin >> q;
    while (q--) {
        int u, v;
        std::cin >> u >> v;
        int ans = INT_MAX;
        hld.path(u, v, true, [&](int l, int r, [[maybe_unused]] bool up) {
            ans = std::min(ans, tab.query(l, r - 1).second);
        });
        std::cout << ans << "\n";
    }

}
