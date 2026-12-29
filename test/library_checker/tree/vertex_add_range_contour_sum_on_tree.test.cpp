#define PROBLEM "https://judge.yosupo.jp/problem/vertex_add_range_contour_sum_on_tree"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/BIT.hpp"
#include "Graph/CentroidDecomposition.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto &x : a) std::cin >> x;
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        std::cin >> u >> v;
        g[u].emplace_back(v), g[v].emplace_back(u);
    }

    CentroidDecomposition cd(g);
    const RootedTree &cen = cd.cen;
    std::vector<std::vector<int>> dis; // dis[k][v]: distance to the centroid of v in layer k
    for (int k = 0; k < cd.layers(); k++) dis.emplace_back(cd.layer(k).dpt);
    // sums over the component of c, by the distance to c and to cen.par[c]
    std::vector<BIT<long long>> own, up;
    for (int c = 0; c < n; c++) own.emplace_back(cen.sz[c]), up.emplace_back(cen.sz[c] + 1);
    auto add = [&](int v, long long x) {
        for (int c = v, k = cen.dpt[v]; c != -1; c = cen.par[c], k--) {
            own[c].modify(dis[k][v] + 1, x);
            if (k) up[c].modify(dis[k - 1][v] + 1, x);
        }
    };
    // vertices with distance < r
    auto query = [&](int v, int r) {
        long long res = 0;
        for (int c = v, k = cen.dpt[v]; c != -1; c = cen.par[c], k--) {
            res += own[c].query(std::min(r - dis[k][v], own[c].n));
            if (k) res -= up[c].query(std::min(r - dis[k - 1][v], up[c].n));
        }
        return res;
    };
    for (int v = 0; v < n; v++) add(v, a[v]);
    while (q--) {
        int op, v;
        std::cin >> op >> v;
        if (op == 0) {
            long long x;
            std::cin >> x;
            add(v, x);
        } else {
            int l, r;
            std::cin >> l >> r;
            std::cout << query(v, r) - query(v, l) << "\n";
        }
    }
}
