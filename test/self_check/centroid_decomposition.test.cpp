#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Graph/CentroidDecomposition.hpp"

std::mt19937 rng(7122);
int rnd(int l, int r) { return std::uniform_int_distribution<int>(l, r)(rng); }

template<typename G>
void check(const G &g, const std::vector<std::vector<int>> &adj, auto edge_id) {
    int n = std::ssize(adj);
    CentroidDecomposition cd(g);
    assert(cd.cen.n == n && cd.layers() == std::ssize(cd.cens));
    std::vector<int> removed(n);
    for (int k = 0; k < cd.layers(); k++) {
        RootedTree t = cd.layer(k);
        assert(!cd.cens[k].empty());
        // the brute force components
        std::vector<int> comp(n, -1), dis(n);
        for (int c : cd.cens[k]) {
            assert(cd.cen.dpt[c] == k && !removed[c] && comp[c] == -1);
            std::vector<int> q{c};
            comp[c] = c;
            for (int i = 0; i < std::ssize(q); i++)
                for (int u : adj[q[i]])
                    if (!removed[u] && comp[u] == -1) comp[u] = c, dis[u] = dis[q[i]] + 1, q.emplace_back(u);
            int total = std::ssize(q);
            assert(t.par[c] == -1 && t.sz[c] == total && cd.cen.sz[c] == total);
            for (int u : t.ch[c]) assert(t.sz[u] * 2 <= total);
            for (int v : q) {
                assert(t.is_anc(c, v) && cd.cen.is_anc(c, v) && t.dpt[v] == dis[v]);
                if (v != c) {
                    assert(comp[t.par[v]] == c && dis[t.par[v]] == dis[v] - 1);
                    assert(t.par_edge[v] == edge_id(v, t.par[v]));
                }
            }
        }
        for (int v = 0; v < n; v++) {
            assert(removed[v] == (comp[v] == -1));
            if (removed[v]) assert(t.par[v] == -1 && t.sz[v] == 1);
        }
        for (int c : cd.cens[k]) removed[c] = 1;
    }
    assert(std::ranges::count(removed, 1) == n);
    assert(n == 0 ? cd.layers() == 0 : (1 << (cd.layers() - 1)) <= n);
}

int main() {
    for (int it = 0; it < 20000; it++) {
        int n = rnd(0, it % 10 ? 12 : 60), type = rnd(0, 3);
        std::vector<int> id(n);
        std::iota(id.begin(), id.end(), 0);
        std::ranges::shuffle(id, rng);
        std::vector<std::vector<int>> adj(n);
        Graph<false> g(n);
        std::map<std::pair<int, int>, int> eid;
        for (int i = 1; i < n; i++) {
            if (type == 3 && rnd(0, 4) == 0) continue; // forest
            int u = id[i], v = id[type == 0 ? i - 1 : type == 1 ? 0 : rnd(0, i - 1)];
            adj[u].emplace_back(v), adj[v].emplace_back(u);
            eid[{u, v}] = eid[{v, u}] = g.add_edge(u, v);
        }
        check(adj, adj, [](int, int) { return -1; });
        check(g, adj, [&](int u, int v) { return eid.at({u, v}); });
    }
    // no recursion on a long path
    int n = 200000;
    std::vector<std::vector<int>> path(n);
    for (int i = 1; i < n; i++) path[i].emplace_back(i - 1), path[i - 1].emplace_back(i);
    CentroidDecomposition cd(path);
    assert(cd.layers() == 18);
    std::cout << "ok\n";
}
