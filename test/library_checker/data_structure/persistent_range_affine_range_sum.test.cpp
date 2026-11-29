#define PROBLEM "https://judge.yosupo.jp/problem/persistent_range_affine_range_sum"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/SegmentTree.hpp"

const long long MOD = 998244353;

struct Node {
    long long sum = 0, len = 0;
    std::pair<long long, long long> tag = {1, 0};
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, q;
    std::cin >> n >> q;
    std::vector<Node> a(n);
    for (auto &x : a) std::cin >> x.sum, x.len = 1;
    auto apply = [](Node &x, std::pair<long long, long long> t) {
        auto [b, c] = t;
        x.sum = (b * x.sum + c * x.len) % MOD;
        x.tag = {b * x.tag.first % MOD, (b * x.tag.second + c) % MOD};
    };
    SegTree st(persistent_storage, a, [](const Node &x, const Node &y) { return Node{(x.sum + y.sum) % MOD, x.len + y.len}; },
            LazyPush{apply});
    // version[k + 1] is A_k
    std::vector<int> version{st.rt};
    while (q--) {
        int t, k;
        std::cin >> t >> k;
        int v = version[k + 1];
        if (t == 0) {
            int l, r;
            long long b, c;
            std::cin >> l >> r >> b >> c;
            v = st.modify(v, l, r, [&](Node &x) { apply(x, {b, c}); });
        } else if (t == 1) {
            int s, l, r;
            std::cin >> s >> l >> r;
            v = st.copy_range(v, version[s + 1], l, r);
        } else {
            int l, r;
            std::cin >> l >> r;
            std::cout << st.query(v, l, r).sum << "\n";
        }
        version.push_back(v);
    }
}
