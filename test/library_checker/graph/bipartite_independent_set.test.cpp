#define PROBLEM "https://judge.yosupo.jp/problem/bipartite_independent_set"

#include <cassert>
#include <bits/stdc++.h>
#include "Graph/BipartiteMatching.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int l, r, m;
    std::cin >> l >> r >> m;
    BipartiteGraph g(l, r);
    for (int i = 0; i < m; i++) {
        int a, b;
        std::cin >> a >> b;
        g.add_edge(a, b);
    }
    BipartiteMatching mat(g);
    mat.hopcroft_karp();
    auto [cl, cr] = mat.max_independent_set();
    std::vector<int> ans;
    for (int i = 0; i < l; i++)
        if (cl[i]) ans.emplace_back(i);
    for (int i = 0; i < r; i++)
        if (cr[i]) ans.emplace_back(l + i);
    std::cout << ans.size() << "\n";
    for (int i = 0; i < std::ssize(ans); i++) {
        std::cout << ans[i] << " \n"[i + 1 == std::ssize(ans)];
    }
}
