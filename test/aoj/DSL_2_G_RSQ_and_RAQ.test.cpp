#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/3/DSL/2/DSL_2_G"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/SegmentTree.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, q;
    std::cin >> n >> q;
    // (sum, length)
    using P = std::pair<long long, long long>;
    SegTree st(1, n + 1, [](int L, int R) { return P(0, R - L); },
            [](P a, P b) { return P(a.first + b.first, a.second + b.second); },
            lazy_tag<long long>([](P v, long long t) { return P(v.first + t * v.second, v.second); }, std::plus<>()));
    while (q--) {
        int type, s, t;
        std::cin >> type >> s >> t;
        if (type == 0) {
            long long x;
            std::cin >> x;
            st.apply(s, t + 1, x);
        } else {
            std::cout << st.query(s, t + 1).first << "\n";
        }
    }
}
