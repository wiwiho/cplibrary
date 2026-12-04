#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/3/DSL/2/DSL_2_H"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/SegmentTree.hpp"

// std::ranges::min returns a whole LazyNode, with the pending tag of a child.
int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, q;
    std::cin >> n >> q;
    SegTree st(std::vector<long long>(n), std::ranges::min, lazy_tag<long long>(std::plus<>()));
    while (q--) {
        int type, s, t;
        std::cin >> type >> s >> t;
        if (type == 0) {
            long long x;
            std::cin >> x;
            st.apply(s, t + 1, x);
        } else {
            std::cout << st.query(s, t + 1) << "\n";
        }
    }
}
