#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/3/DSL/2/DSL_2_F"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/SegmentTree.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, q;
    std::cin >> n >> q;
    SegTree st(0, n, INT_MAX, [](int x, int y) { return std::min(x, y); },
            lazy_tag<int>([](int, int t) { return t; }));
    while (q--) {
        int type, s, t;
        std::cin >> type >> s >> t;
        if (type == 0) {
            int x;
            std::cin >> x;
            st.apply(s, t + 1, x);
        } else {
            std::cout << st.query(s, t + 1) << "\n";
        }
    }
}
