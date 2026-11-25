#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/lesson/1/ALDS1/11/ALDS1_11_C"

#include <cassert>
#include <bits/stdc++.h>
#include "Graph/BFS.hpp"

int main() {
    int n;
    std::cin >> n;
    std::vector<std::vector<int>> g(n + 1);
    for (int i = 0; i < n; i++) {
        int u, k;
        std::cin >> u >> k;
        for (int j = 0; j < k; j++) {
            int v;
            std::cin >> v;
            g[u].push_back(v);
        }
    }
    auto sp = bfs(g, 1);
    for (int v = 1; v <= n; v++)
        std::cout << v << " " << (sp.reachable[v] ? sp.dis[v] : -1) << "\n";
}
