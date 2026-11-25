#pragma once

#include "Graph.hpp"

// children are ordered heavy first, so heavy paths are contiguous in order
// the subtree of v is order[in[v], out[v])
struct RootedTree {
    int n;
    std::vector<int> par, par_edge, dpt, sz, heavy, in, out, order;
    std::vector<std::vector<int>> ch;

    // root is visited first, then other components in increasing order of their smallest vertex
    RootedTree(const std::vector<std::vector<int>> &g, int root = 0): RootedTree(std::ssize(g)) {
        build(root, [&](int v, auto f) { for (int u : g[v]) f(u, -1); });
    }
    template<typename EW, typename VW>
    RootedTree(const Graph<false, EW, VW> &g, int root = 0): RootedTree(g.n()) {
        build(root, [&](int v, auto f) { for (auto [u, eid] : g[v]) f(u, eid); });
    }
    // p[v] = -1 for roots, par_edge is -1 if pe is empty
    static RootedTree from_parents(const std::vector<int> &p, const std::vector<int> &pe = {}) {
        RootedTree t(std::ssize(p));
        t.par = p;
        if (!pe.empty()) t.par_edge = pe;
        for (int v = 0; v < t.n; v++)
            if (p[v] != -1) t.ch[p[v]].push_back(v);
        std::vector<int> roots;
        for (int v = 0; v < t.n; v++)
            if (p[v] == -1) roots.push_back(v);
        std::vector<int> bfs(roots);
        for (int i = 0; i < std::ssize(bfs); i++)
            for (int u : t.ch[bfs[i]]) t.dpt[u] = t.dpt[bfs[i]] + 1, bfs.push_back(u);
        assert(std::ssize(bfs) == t.n); // p has no cycle
        t.finish(roots, bfs);
        return t;
    }

    bool is_anc(int u, int v) const { return in[u] <= in[v] && in[v] < out[u]; }
    // vertices from u to v, O(length)
    std::vector<int> path(int u, int v) const {
        std::vector<int> a, b;
        while (u != v) {
            if (dpt[u] >= dpt[v]) a.push_back(u), u = par[u];
            else b.push_back(v), v = par[v];
        }
        a.push_back(u);
        a.insert(a.end(), b.rbegin(), b.rend());
        return a;
    }

    // f(v, par[v]) in preorder, the parent of a root is -1
    template<std::invocable<int, int> F>
    void pre_dfs(F f) const {
        for (int v : order) f(v, par[v]);
    }
    // f(v, par[v], enter) as a dfs would, enter is true before the subtree of v and false after it
    template<std::invocable<int, int, bool> F>
    void dfs(F f) const {
        int x = -1;
        for (int v : order) {
            // the vertices from the previous one up to par[v] are finished
            for (; x != par[v]; x = par[x]) f(x, par[x], false);
            f(v, par[v], true);
            x = v;
        }
        for (; x != -1; x = par[x]) f(x, par[x], false);
    }
    // f(v, par[v]) in postorder
    template<std::invocable<int, int> F>
    void post_dfs(F f) const {
        dfs([&](int v, int p, bool enter) { if (!enter) f(v, p); });
    }

private:
    explicit RootedTree(int _n): n(_n), par(n, -1), par_edge(n, -1), dpt(n), sz(n, 1), heavy(n, -1),
            in(n, -1), out(n), ch(n) {}

    // adj(v, f) calls f(u, eid) for each neighbor
    void build(int root, auto adj) {
        std::vector<int> roots, bfs;
        std::vector<bool> vis(n);
        auto visit = [&](int s) {
            if (vis[s]) return;
            roots.push_back(s), vis[s] = true, bfs.push_back(s);
            for (int i = std::ssize(bfs) - 1; i < std::ssize(bfs); i++) {
                int v = bfs[i];
                adj(v, [&](int u, int eid) {
                    if (vis[u]) return;
                    vis[u] = true, par[u] = v, par_edge[u] = eid, dpt[u] = dpt[v] + 1;
                    ch[v].push_back(u), bfs.push_back(u);
                });
            }
        };
        visit(root);
        for (int r = 0; r < n; r++) visit(r);
        finish(roots, bfs);
    }
    // par, ch and dpt are set, and every vertex comes after its parent in bfs
    void finish(const std::vector<int> &roots, const std::vector<int> &bfs) {
        for (int v : bfs | std::views::reverse) {
            for (int &u : ch[v]) {
                sz[v] += sz[u];
                if (sz[u] > sz[ch[v][0]]) std::swap(u, ch[v][0]);
            }
            if (!ch[v].empty()) heavy[v] = ch[v][0];
        }
        order.reserve(n);
        std::vector<int> stk(roots.rbegin(), roots.rend());
        while (!stk.empty()) {
            int v = stk.back();
            stk.pop_back();
            in[v] = std::ssize(order), out[v] = in[v] + sz[v];
            order.push_back(v);
            stk.insert(stk.end(), ch[v].rbegin(), ch[v].rend());
        }
    }
};

template<typename L>
concept LCAImpl = requires(const L &l, int u, int v) {
    { l.t } -> std::convertible_to<const RootedTree &>;
    { l.lca(u, v) } -> std::same_as<int>;
};
template<typename L>
concept LCAWithJump = LCAImpl<L> && requires(const L &l, int v, int k) {
    { l.jump(v, k) } -> std::same_as<int>;
};

template<LCAImpl L>
int tree_dist(const L &l, int u, int v) {
    return l.t.dpt[u] + l.t.dpt[v] - 2 * l.t.dpt[l.lca(u, v)];
}
// the k-th vertex on the path u -> v (0-indexed), -1 if k > dist(u, v)
template<LCAWithJump L>
int path_kth(const L &l, int u, int v, int k) {
    int w = l.lca(u, v), du = l.t.dpt[u] - l.t.dpt[w], dv = l.t.dpt[v] - l.t.dpt[w];
    if (k <= du) return l.jump(u, k);
    if (k <= du + dv) return l.jump(v, du + dv - k);
    return -1;
}
