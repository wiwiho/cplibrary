#define PROBLEM "https://judge.yosupo.jp/problem/tree_diameter"

#include <cassert>
#include <bits/stdc++.h>
#include "Graph/RootedTree.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    Graph<false, long long> g(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        long long c;
        std::cin >> a >> b >> c;
        g.add_edge(a, b, c);
    }
    RootedTree t(g);
    std::vector<long long> dis(n);
    t.pre_dfs([&](int v, int p) {
        if (p != -1) dis[v] = dis[p] + g.edges[t.par_edge[v]].weight;
    });
    // deep[v]: the deepest vertex in the subtree of v
    std::vector<int> deep(n);
    long long best = -1;
    int x = 0, y = 0;
    t.post_dfs([&](int v, int) {
        deep[v] = v;
        for (int c : t.ch[v]) {
            int a = deep[v], b = deep[c];
            if (dis[a] + dis[b] - 2 * dis[v] > best) best = dis[a] + dis[b] - 2 * dis[v], x = a, y = b;
            if (dis[b] > dis[a]) deep[v] = b;
        }
    });
    if (best < 0) best = 0;
    auto path = t.path(x, y);
    std::cout << best << " " << path.size() << "\n";
    for (int v : path) std::cout << v << " ";
    std::cout << "\n";
}
