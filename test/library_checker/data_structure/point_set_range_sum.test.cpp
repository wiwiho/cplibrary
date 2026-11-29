#define PROBLEM "https://judge.yosupo.jp/problem/point_add_range_sum"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/SegmentTree.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (int i = 0; i < n; i++) std::cin >> a[i];
    SegTree seg(a, std::plus<>());
    while (q--) {
        int op;
        std::cin >> op;
        if (op == 0) {
            int p, x;
            std::cin >> p >> x;
            a[p] += x;
            seg.set(p, a[p]);
        }
        else {
            int l, r;
            std::cin >> l >> r;
            std::cout << seg.query(l, r) << "\n";
        }
    }

}
