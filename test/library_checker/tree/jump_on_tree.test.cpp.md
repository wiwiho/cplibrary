---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Graph/TreeTools.hpp
    title: Graph/TreeTools.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/jump_on_tree
    links:
    - https://judge.yosupo.jp/problem/jump_on_tree
  bundledCode: "#line 1 \"test/library_checker/tree/jump_on_tree.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/jump_on_tree\"\n\n#include <cassert>\n\
    #include <bits/stdc++.h>\n#line 1 \"Graph/TreeTools.hpp\"\nstruct TreeTools {\n\
    \    int n, lg;\n    std::vector<std::vector<int>> g;\n    std::vector<std::vector<int>>\
    \ anc;\n    std::vector<int> in, out, dpt, par;\n    explicit TreeTools(int _n):\
    \ \n            n(_n), lg(std::__lg(n) + 1), g(n) {\n    }\n    void add_edge(int\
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
    \      return dpt[a] + dpt[b] - 2 * dpt[lca];\n    }\n};\n#line 6 \"test/library_checker/tree/jump_on_tree.test.cpp\"\
    \n\nint main(){\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\
    \    \n    int n, q;\n    std::cin >> n >> q;\n\n    TreeTools tree(n);\n    for\
    \ (int i = 0; i < n - 1; i++) {\n        int u, v;\n        std::cin >> u >> v;\n\
    \        tree.add_edge(u, v);\n    }\n    tree.build_tree();\n    tree.build_anc();\n\
    \    auto query = [&](int s, int t, int i) {\n        int lca = tree.get_lca(s,\
    \ t);\n        int d = tree.get_dis(s, t);\n        if (i > d) return -1;\n  \
    \      if (i <= tree.dpt[s] - tree.dpt[lca]) return tree.jump(s, i);\n       \
    \ return tree.jump(t, d - i);\n        \n    };\n    while (q--) {\n        int\
    \ u, v, i;\n        std::cin >> u >> v >> i;\n        std::cout << query(u, v,\
    \ i) << \"\\n\";\n    }\n\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/jump_on_tree\"\n\n#include\
    \ <cassert>\n#include <bits/stdc++.h>\n#include \"Graph/TreeTools.hpp\"\n\nint\
    \ main(){\n    std::ios_base::sync_with_stdio(false);\n    std::cin.tie(0);\n\
    \    \n    int n, q;\n    std::cin >> n >> q;\n\n    TreeTools tree(n);\n    for\
    \ (int i = 0; i < n - 1; i++) {\n        int u, v;\n        std::cin >> u >> v;\n\
    \        tree.add_edge(u, v);\n    }\n    tree.build_tree();\n    tree.build_anc();\n\
    \    auto query = [&](int s, int t, int i) {\n        int lca = tree.get_lca(s,\
    \ t);\n        int d = tree.get_dis(s, t);\n        if (i > d) return -1;\n  \
    \      if (i <= tree.dpt[s] - tree.dpt[lca]) return tree.jump(s, i);\n       \
    \ return tree.jump(t, d - i);\n        \n    };\n    while (q--) {\n        int\
    \ u, v, i;\n        std::cin >> u >> v >> i;\n        std::cout << query(u, v,\
    \ i) << \"\\n\";\n    }\n\n}\n"
  dependsOn:
  - Graph/TreeTools.hpp
  isVerificationFile: true
  path: test/library_checker/tree/jump_on_tree.test.cpp
  requiredBy: []
  timestamp: '2026-10-17 00:51:13+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/library_checker/tree/jump_on_tree.test.cpp
layout: document
redirect_from:
- /verify/test/library_checker/tree/jump_on_tree.test.cpp
- /verify/test/library_checker/tree/jump_on_tree.test.cpp.html
title: test/library_checker/tree/jump_on_tree.test.cpp
---
