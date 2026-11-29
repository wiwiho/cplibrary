#define PROBLEM "https://judge.yosupo.jp/problem/point_set_range_composite_large_array"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/SegmentTree.hpp"

const long long MOD = 998244353;

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, q;
    std::cin >> n >> q;
    // (a, b) means x -> ax + b
    using F = std::pair<long long, long long>;
    SegTree st(dynamic_storage, 0, n, F(1, 0), [](const F &g, const F &h) {
        return F(h.first * g.first % MOD, (h.first * g.second + h.second) % MOD);
    });
    while (q--) {
        int t;
        std::cin >> t;
        if (t == 0) {
            int p;
            long long c, d;
            std::cin >> p >> c >> d;
            st.set(p, F(c, d));
        } else {
            int l, r;
            long long x;
            std::cin >> l >> r >> x;
            auto [a, b] = st.query(l, r);
            std::cout << (a * x + b) % MOD << "\n";
        }
    }
}
