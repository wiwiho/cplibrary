#define PROBLEM "https://www.luogu.com.cn/problem/P5632"
#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Graph/StoerWagner.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    Graph<false, long long> g(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        long long w;
        std::cin >> u >> v >> w;
        g.add_edge(u - 1, v - 1, w);
    }
    std::cout << stoer_wagner(g).first << "\n";
}
