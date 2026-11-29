#define PROBLEM "https://judge.yosupo.jp/problem/range_affine_range_sum_large_array"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/SegmentTree.hpp"

const long long MOD = 998244353;

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, q;
    std::cin >> n >> q;
    // value (sum, length), tag (b, c) for x -> bx + c
    using P = std::pair<long long, long long>;
    SegTree st(dynamic_storage, 0, n, [](int L, int R) { return P(0, R - L); },
            [](P x, P y) { return P((x.first + y.first) % MOD, x.second + y.second); },
            lazy_tag<P>([](P v, P t) { return P((t.first * v.first + t.second * v.second) % MOD, v.second); },
                    [](P f, P g) { return P(g.first * f.first % MOD, (g.first * f.second + g.second) % MOD); }));
    while (q--) {
        int t, l, r;
        std::cin >> t >> l >> r;
        if (t == 0) {
            long long b, c;
            std::cin >> b >> c;
            st.apply(l, r, P(b, c));
        } else {
            std::cout << st.query(l, r).first << "\n";
        }
    }
}
