#define PROBLEM "https://judge.yosupo.jp/problem/scc"

#include <cassert>
#include <bits/stdc++.h>
#include "Graph/SCC.hpp"

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, m;
    std::cin >> n >> m;

    Graph<true> graph(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        std::cin >> u >> v;
        graph.add_edge(u, v);
    }
    
    SCC scc = tarjan_SCC(graph);
    std::cout << scc.cnt << "\n";
    for (auto &v : scc.components() | std::views::reverse) {
        std::cout << std::ssize(v);
        for (int i : v) std::cout << " " << i;
        std::cout << "\n";
    }
    

}
