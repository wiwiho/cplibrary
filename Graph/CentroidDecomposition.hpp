#pragma once

#include "RootedTree.hpp"

// g must be a tree or a forest
template<typename G> requires std::constructible_from<RootedTree, const G &>
struct CentroidDecomposition {
    const G &g;
    RootedTree cen; // the centroid tree
    std::vector<std::vector<int>> cens; // cens[k]: the vertices with cen.dpt = k

    CentroidDecomposition(const G &_g): g(_g), cen(RootedTree::from_parents(centroid_parents(_g))) {
        for (int v : cen.order) {
            if (cen.dpt[v] == std::ssize(cens)) cens.emplace_back();
            cens[cen.dpt[v]].emplace_back(v);
        }
    }
    CentroidDecomposition(const G &&) = delete;

    int layers() const { return std::ssize(cens); }
    // the components after removing every vertex with cen.dpt < k, each rooted at its centroid
    // removed vertices are isolated roots, so iterate over cens[k] instead of all roots
    RootedTree layer(int k) const {
        std::vector<int> par(cen.n, -1), par_edge(cen.n, -1), bfs(cens[k]);
        for (int i = 0; i < std::ssize(bfs); i++) {
            int v = bfs[i];
            for_adj(g, v, [&](int u, int eid) {
                if (u != par[v] && cen.dpt[u] >= k) par[u] = v, par_edge[u] = eid, bfs.emplace_back(u);
            });
        }
        return RootedTree::from_parents(par, par_edge);
    }

private:
    static void for_adj(const G &g, int v, auto f) {
        if constexpr (requires { g.edges; }) for (auto [u, eid] : g[v]) f(u, eid);
        else for (int u : g[v]) f(u, -1);
    }
    static std::vector<int> centroid_parents(const G &g) {
        int n;
        if constexpr (requires { g.n(); }) n = g.n();
        else n = std::ssize(g);
        std::vector<int> res(n, -1), par(n), sz(n), bfs;
        std::vector<bool> vis(n), done(n);
        std::vector<std::pair<int, int>> stk; // (a vertex of the component, parent centroid)
        auto collect = [&](int s) {
            bfs.assign(1, s), par[s] = -1;
            for (int i = 0; i < std::ssize(bfs); i++) {
                int v = bfs[i];
                vis[v] = true, sz[v] = 1;
                for_adj(g, v, [&](int u, int) {
                    if (u != par[v] && !done[u]) par[u] = v, bfs.emplace_back(u);
                });
            }
        };
        for (int r = 0; r < n; r++) {
            if (vis[r]) continue;
            stk.emplace_back(r, -1);
            while (!stk.empty()) {
                auto [s, p] = stk.back();
                stk.pop_back();
                collect(s);
                // the first v from the bottom with sz[v] >= total / 2 is a centroid
                int i = std::ssize(bfs) - 1;
                for (; sz[bfs[i]] * 2 < std::ssize(bfs); i--) sz[par[bfs[i]]] += sz[bfs[i]];
                int c = bfs[i];
                res[c] = p, done[c] = true;
                for_adj(g, c, [&](int u, int) { if (!done[u]) stk.emplace_back(u, c); });
            }
        }
        return res;
    }
};
