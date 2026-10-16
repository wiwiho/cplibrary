struct TreeTools {
    int n, lg;
    std::vector<std::vector<int>> g;
    std::vector<std::vector<int>> anc;
    std::vector<int> in, out, dpt, par;
    explicit TreeTools(int _n): 
            n(_n), lg(std::__lg(n) + 1), g(n) {
    }
    void add_edge(int x, int y) {
        g[x].emplace_back(y);
        g[y].emplace_back(x);
    }
    void build_tree(int root = -1) {
        in.assign(n, -1);
        out.assign(n, -1);
        dpt.assign(n, -1);
        par.assign(n, -1);
        int ts = 0;
        auto dfs1 = [&](auto self, int now, int p) -> void {
            par[now] = p;
            if (p == now) dpt[now] = 0;
            in[now] = ts++;
            for (int i : g[now]) {
                if (i == p) continue;
                dpt[i] = dpt[now] + 1;
                self(self, i, now);
            }
            out[now] = ts++;
        };
        if (root != -1) dfs1(dfs1, root, root);
        else for (int i = 0; i < n; i++)
            if (par[i] == -1) dfs1(dfs1, i, i);
    }
    void build_anc() {
        anc.assign(lg, std::vector<int>(n));
        anc[0] = par;
        for (int i = 0; i < n; i++) if (anc[0][i] == -1) anc[0][i] = i;
        for (int i = 1; i < lg; i++)
            for (int j = 0; j < n; j++)
                anc[i][j] = anc[i - 1][anc[i - 1][j]];
    }
    bool is_anc(int a, int b) {
        return in[a] <= in[b] && out[b] <= out[a];
    }
    int get_lca(int a, int b) {
        if (is_anc(a, b)) return a;
        for (int i = lg - 1; i >= 0; i--)
            if (!is_anc(anc[i][a], b)) a = anc[i][a];
        return anc[0][a];
    }
    int jump(int v, int x) {
        x = std::min(x, n);
        for (int i = 0; i < lg; i++)
            if (1 << i & x)
                v = anc[i][v];
        return v;
    }
    int get_dis(int a, int b) {
        int lca = get_lca(a, b);
        return dpt[a] + dpt[b] - 2 * dpt[lca];
    }
};
