#define PROBLEM "https://judge.yosupo.jp/problem/frequency_table_of_tree_distance"

#include <cassert>
#include <bits/stdc++.h>
#include "Graph/CentroidDecomposition.hpp"
#include "Polynomial/NTT.hpp"

const long long P1 = 998244353, P2 = 1315962881;
NTT<1 << 18, long long, P1, 3> ntt1;
NTT<1 << 18, long long, P2, 3> ntt2;

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        std::cin >> u >> v;
        g[u].emplace_back(v), g[v].emplace_back(u);
    }

    // ordered pairs modulo P1 and P2
    std::vector<ModInt<long long, P1>> ans1(n);
    std::vector<ModInt<long long, P2>> ans2(n);
    CentroidDecomposition cd(g);
    for (int k = 0; k < cd.layers(); k++) {
        RootedTree t = cd.layer(k);
        auto add = [&](int x, int sign) {
            std::vector<int> cnt;
            for (int i = t.in[x]; i < t.out[x]; i++) {
                int d = t.dpt[t.order[i]];
                if (d >= std::ssize(cnt)) cnt.resize(d + 1);
                cnt[d]++;
            }
            auto run = [&]<typename M>(auto &ntt, std::vector<M> &ans) {
                std::vector<M> a(cnt.begin(), cnt.end());
                a = ntt.convolution(a, a);
                // the depths may sum to n or more only for pairs in the same subtree, which cancel out
                for (int i = 0; i < std::min<int>(n, std::ssize(a)); i++)
                    if (sign == 1) ans[i] += a[i];
                    else ans[i] -= a[i];
            };
            run(ntt1, ans1), run(ntt2, ans2);
        };
        for (int c : cd.cens[k]) {
            add(c, 1);
            for (int x : t.ch[c]) add(x, -1);
        }
    }
    ModInt<long long, P2> inv = ModInt<long long, P2>(P1).inv();
    for (int i = 1; i < n; i++) {
        long long a = ans1[i].val;
        long long b = ((ans2[i] - ModInt<long long, P2>(a)) * inv).val;
        std::cout << (a + b * P1) / 2 << " \n"[i + 1 == n];
    }
}
