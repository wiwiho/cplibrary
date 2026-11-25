#define PROBLEM "https://judge.yosupo.jp/problem/shortest_path"

#include <cassert>
#include <bits/stdc++.h>
#include "Graph/Dijkstra.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, s, t;
    std::cin >> n >> m >> s >> t;
    Graph<true, int> g(n);
    for (int i = 0; i < m; i++) {
        int u, v, w;
        std::cin >> u >> v >> w;
        g.add_edge(u, v, w);
    }
    auto sp = dijkstra<long long>(g, s);
    if (!sp.reachable[t]) {
        std::cout << "-1\n";
        return 0;
    }
    auto path = sp.path(t);
    std::cout << sp.dis[t] << " " << std::ssize(path) - 1 << "\n";
    for (int i = 0; i + 1 < std::ssize(path); i++)
        std::cout << path[i] << " " << path[i + 1] << "\n";
}
