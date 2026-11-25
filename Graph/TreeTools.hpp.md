---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"Graph/TreeTools.hpp\"\nstruct TreeTools {\n    int n, lg;\n\
    \    std::vector<std::vector<int>> g;\n    std::vector<std::vector<int>> anc;\n\
    \    std::vector<int> in, out, dpt, par;\n    explicit TreeTools(int _n): \n \
    \           n(_n), lg(std::__lg(n) + 1), g(n) {\n    }\n    void add_edge(int\
    \ x, int y) {\n        g[x].emplace_back(y);\n        g[y].emplace_back(x);\n\
    \    }\n    void build_tree(int root = -1) {\n        in.assign(n, -1);\n    \
    \    out.assign(n, -1);\n        dpt.assign(n, -1);\n        par.assign(n, -1);\n\
    \        int ts = 0;\n        auto dfs1 = [&](auto self, int now, int p) -> void\
    \ {\n            par[now] = p;\n            if (p == now) dpt[now] = 0;\n    \
    \        in[now] = ts++;\n            for (int i : g[now]) {\n               \
    \ if (i == p) continue;\n                dpt[i] = dpt[now] + 1;\n            \
    \    self(self, i, now);\n            }\n            out[now] = ts++;\n      \
    \  };\n        if (root != -1) dfs1(dfs1, root, root);\n        else for (int\
    \ i = 0; i < n; i++)\n            if (par[i] == -1) dfs1(dfs1, i, i);\n    }\n\
    \    void build_anc() {\n        anc.assign(lg, std::vector<int>(n));\n      \
    \  anc[0] = par;\n        for (int i = 0; i < n; i++) if (anc[0][i] == -1) anc[0][i]\
    \ = i;\n        for (int i = 1; i < lg; i++)\n            for (int j = 0; j <\
    \ n; j++)\n                anc[i][j] = anc[i - 1][anc[i - 1][j]];\n    }\n   \
    \ bool is_anc(int a, int b) {\n        return in[a] <= in[b] && out[b] <= out[a];\n\
    \    }\n    int get_lca(int a, int b) {\n        if (is_anc(a, b)) return a;\n\
    \        for (int i = lg - 1; i >= 0; i--)\n            if (!is_anc(anc[i][a],\
    \ b)) a = anc[i][a];\n        return anc[0][a];\n    }\n    int jump(int v, int\
    \ x) {\n        x = std::min(x, n);\n        for (int i = 0; i < lg; i++)\n  \
    \          if (1 << i & x)\n                v = anc[i][v];\n        return v;\n\
    \    }\n    int get_dis(int a, int b) {\n        int lca = get_lca(a, b);\n  \
    \      return dpt[a] + dpt[b] - 2 * dpt[lca];\n    }\n};\n"
  code: "struct TreeTools {\n    int n, lg;\n    std::vector<std::vector<int>> g;\n\
    \    std::vector<std::vector<int>> anc;\n    std::vector<int> in, out, dpt, par;\n\
    \    explicit TreeTools(int _n): \n            n(_n), lg(std::__lg(n) + 1), g(n)\
    \ {\n    }\n    void add_edge(int x, int y) {\n        g[x].emplace_back(y);\n\
    \        g[y].emplace_back(x);\n    }\n    void build_tree(int root = -1) {\n\
    \        in.assign(n, -1);\n        out.assign(n, -1);\n        dpt.assign(n,\
    \ -1);\n        par.assign(n, -1);\n        int ts = 0;\n        auto dfs1 = [&](auto\
    \ self, int now, int p) -> void {\n            par[now] = p;\n            if (p\
    \ == now) dpt[now] = 0;\n            in[now] = ts++;\n            for (int i :\
    \ g[now]) {\n                if (i == p) continue;\n                dpt[i] = dpt[now]\
    \ + 1;\n                self(self, i, now);\n            }\n            out[now]\
    \ = ts++;\n        };\n        if (root != -1) dfs1(dfs1, root, root);\n     \
    \   else for (int i = 0; i < n; i++)\n            if (par[i] == -1) dfs1(dfs1,\
    \ i, i);\n    }\n    void build_anc() {\n        anc.assign(lg, std::vector<int>(n));\n\
    \        anc[0] = par;\n        for (int i = 0; i < n; i++) if (anc[0][i] == -1)\
    \ anc[0][i] = i;\n        for (int i = 1; i < lg; i++)\n            for (int j\
    \ = 0; j < n; j++)\n                anc[i][j] = anc[i - 1][anc[i - 1][j]];\n \
    \   }\n    bool is_anc(int a, int b) {\n        return in[a] <= in[b] && out[b]\
    \ <= out[a];\n    }\n    int get_lca(int a, int b) {\n        if (is_anc(a, b))\
    \ return a;\n        for (int i = lg - 1; i >= 0; i--)\n            if (!is_anc(anc[i][a],\
    \ b)) a = anc[i][a];\n        return anc[0][a];\n    }\n    int jump(int v, int\
    \ x) {\n        x = std::min(x, n);\n        for (int i = 0; i < lg; i++)\n  \
    \          if (1 << i & x)\n                v = anc[i][v];\n        return v;\n\
    \    }\n    int get_dis(int a, int b) {\n        int lca = get_lca(a, b);\n  \
    \      return dpt[a] + dpt[b] - 2 * dpt[lca];\n    }\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: Graph/TreeTools.hpp
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: Graph/TreeTools.hpp
layout: document
redirect_from:
- /library/Graph/TreeTools.hpp
- /library/Graph/TreeTools.hpp.html
title: Graph/TreeTools.hpp
---
