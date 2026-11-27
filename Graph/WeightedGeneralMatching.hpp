#pragma once

#include "Graph.hpp"

template<std::integral W>
struct WeightedGeneralMatching {
    W weight;
    // partner, -1 if unmatched; mate_edge[v] is the id of the matched edge of v
    std::vector<int> mate, mate_edge;
};

// the weighted blossom algorithm on 1-indexed vertices; blossoms are n + 1 .. 2n
template<std::integral W>
struct _WeightedBlossom {
    struct Edge { int u, v; W w; };
    int n, nx, stamp = 0;
    std::vector<W> lab;
    std::vector<std::vector<Edge>> g;
    std::vector<int> slk, match, st, pa, S, vis;
    std::vector<std::vector<int>> flo, flo_from;
    std::queue<int> q;

    explicit _WeightedBlossom(int _n): n(_n), nx(2 * n), lab(nx + 1), g(nx + 1, std::vector<Edge>(nx + 1)),
            slk(nx + 1), match(nx + 1), st(nx + 1), pa(nx + 1), S(nx + 1), vis(nx + 1), flo(nx + 1),
            flo_from(nx + 1, std::vector<int>(n + 1)) {
        for (int u = 1; u <= n; u++)
            for (int v = 1; v <= n; v++) g[u][v] = {u, v, 0};
    }
    W slack(const Edge &e) const { return lab[e.u] + lab[e.v] - g[e.u][e.v].w * 2; }
    void update_slk(int u, int x, int &s) {
        if (!s || slack(g[u][x]) < slack(g[s][x])) s = u;
    }
    void set_slk(int x) {
        slk[x] = 0;
        for (int u = 1; u <= n; u++)
            if (g[u][x].w > 0 && st[u] != x && S[st[u]] == 0) update_slk(u, x, slk[x]);
    }
    void q_push(int x) {
        if (x <= n) q.push(x);
        else for (int y : flo[x]) q_push(y);
    }
    void set_st(int x, int b) {
        st[x] = b;
        if (x > n) for (int y : flo[x]) set_st(y, b);
    }
    std::vector<int> split_flo(std::vector<int> &f, int xr) {
        auto it = std::ranges::find(f, xr);
        if (int pr = it - f.begin(); pr % 2 == 1) std::reverse(f.begin() + 1, f.end()), it = f.end() - pr;
        std::vector<int> res(f.begin(), it);
        f.erase(f.begin(), it);
        return res;
    }
    void set_match(int u, int v) {
        match[u] = g[u][v].v;
        if (u <= n) return;
        int xr = flo_from[u][g[u][v].u];
        auto &f = flo[u];
        auto z = split_flo(f, xr);
        for (int i = 0; i < std::ssize(z); i++) set_match(z[i], z[i ^ 1]);
        set_match(xr, v);
        f.insert(f.end(), z.begin(), z.end());
    }
    void augment(int u, int v) {
        while (true) {
            int xnv = st[match[u]];
            set_match(u, v);
            if (!xnv) return;
            set_match(v = xnv, u = st[pa[xnv]]);
        }
    }
    int lca(int u, int v) {
        for (stamp += 2; u || v; std::swap(u, v))
            if (u) {
                if (vis[u] == stamp) return u;
                vis[u] = stamp, u = st[match[u]];
                if (u) u = st[pa[u]];
            }
        return 0;
    }
    void add_blossom(int u, int o, int v) {
        int b = std::find(st.begin() + n + 1, st.end(), 0) - st.begin();
        lab[b] = 0, S[b] = 0, match[b] = match[o];
        std::vector<int> f{o};
        for (int side : {u, v}) {
            std::reverse(f.begin() + 1, f.end());
            for (int x = side, y; x != o; x = st[pa[y]])
                f.push_back(x), f.push_back(y = st[match[x]]), q_push(y);
        }
        flo[b] = f;
        set_st(b, b);
        for (int x = 1; x <= nx; x++) g[b][x].w = g[x][b].w = 0;
        std::ranges::fill(flo_from[b], 0);
        for (int xs : flo[b]) {
            for (int x = 1; x <= nx; x++)
                if (g[b][x].w == 0 || slack(g[xs][x]) < slack(g[b][x])) g[b][x] = g[xs][x], g[x][b] = g[x][xs];
            for (int x = 1; x <= n; x++)
                if (flo_from[xs][x]) flo_from[b][x] = xs;
        }
        set_slk(b);
    }
    void expand_blossom(int b) {
        for (int x : flo[b]) set_st(x, x);
        int xr = flo_from[b][g[b][pa[b]].u], xs = -1;
        for (int x : split_flo(flo[b], xr)) {
            if (xs == -1) { xs = x; continue; }
            pa[xs] = g[x][xs].u, S[xs] = 1, S[x] = 0;
            slk[xs] = 0, set_slk(x), q_push(x), xs = -1;
        }
        for (int x : flo[b])
            if (x == xr) S[x] = 1, pa[x] = pa[b];
            else S[x] = -1, set_slk(x);
        st[b] = 0;
    }
    bool on_found_edge(const Edge &e) {
        int u = st[e.u], v = st[e.v];
        if (S[v] == -1) {
            int nu = st[match[v]];
            pa[v] = e.u, S[v] = 1;
            slk[v] = slk[nu] = S[nu] = 0;
            q_push(nu);
        } else if (S[v] == 0) {
            if (int o = lca(u, v)) add_blossom(u, o, v);
            else return augment(u, v), augment(v, u), true;
        }
        return false;
    }
    // one augmentation, false if there is none that increases the weight
    bool matching() {
        std::ranges::fill(S, -1), std::ranges::fill(slk, 0);
        q = std::queue<int>();
        for (int x = 1; x <= nx; x++)
            if (st[x] == x && !match[x]) pa[x] = S[x] = 0, q_push(x);
        if (q.empty()) return false;
        while (true) {
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                if (S[st[u]] == 1) continue;
                for (int v = 1; v <= n; v++)
                    if (g[u][v].w > 0 && st[u] != st[v]) {
                        if (slack(g[u][v]) != 0) update_slk(u, st[v], slk[st[v]]);
                        else if (on_found_edge(g[u][v])) return true;
                    }
            }
            W d = std::numeric_limits<W>::max();
            for (int b = n + 1; b <= nx; b++)
                if (st[b] == b && S[b] == 1) d = std::min(d, lab[b] / 2);
            for (int x = 1; x <= nx; x++)
                if (int s = slk[x]; st[x] == x && s && S[x] <= 0) d = std::min(d, slack(g[s][x]) / (S[x] + 2));
            // checked before updating so that d = max never overflows
            for (int u = 1; u <= n; u++)
                if (S[st[u]] == 0 && lab[u] <= d) return false;
            for (int u = 1; u <= n; u++) {
                if (S[st[u]] == 1) lab[u] += d;
                else if (S[st[u]] == 0) lab[u] -= d;
            }
            for (int b = n + 1; b <= nx; b++)
                if (st[b] == b && S[b] >= 0) lab[b] += d * (2 - 4 * S[b]);
            for (int x = 1; x <= nx; x++)
                if (int s = slk[x]; st[x] == x && s && st[s] != x && slack(g[s][x]) == 0)
                    if (on_found_edge(g[s][x])) return true;
            for (int b = n + 1; b <= nx; b++)
                if (st[b] == b && S[b] == 1 && lab[b] == 0) expand_blossom(b);
        }
    }
    void solve() {
        for (int u = 0; u <= n; u++) st[u] = u, flo[u].clear();
        W w_max = 0;
        for (int u = 1; u <= n; u++)
            for (int v = 1; v <= n; v++) {
                flo_from[u][v] = u == v ? u : 0;
                w_max = std::max(w_max, g[u][v].w);
            }
        std::ranges::fill(lab, w_max);
        while (matching());
    }
};

// maximum weight matching (of any size) on a general graph, O(n^3)
// edges of weight <= 0 are never used; among multiple edges the heaviest one is used
template<std::integral W>
WeightedGeneralMatching<W> weighted_general_matching(const Graph<false, W> &g) {
    int n = g.n();
    _WeightedBlossom<W> b(n);
    std::vector<std::vector<int>> id(n, std::vector<int>(n, -1));
    for (int eid = 0; eid < g.m(); eid++) {
        auto [u, v, w] = g.edges[eid];
        if (u == v || w <= 0 || w <= b.g[u + 1][v + 1].w) continue;
        b.g[u + 1][v + 1].w = b.g[v + 1][u + 1].w = w;
        id[u][v] = id[v][u] = eid;
    }
    b.solve();
    WeightedGeneralMatching<W> res{0, std::vector<int>(n, -1), std::vector<int>(n, -1)};
    for (int u = 0; u < n; u++) {
        int v = b.match[u + 1] - 1;
        if (v < 0) continue;
        res.mate[u] = v, res.mate_edge[u] = id[u][v];
        if (u < v) res.weight += g.edges[id[u][v]].weight;
    }
    return res;
}
