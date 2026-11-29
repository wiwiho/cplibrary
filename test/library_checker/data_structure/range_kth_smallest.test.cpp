#define PROBLEM "https://judge.yosupo.jp/problem/range_kth_smallest"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/SegmentTree.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int &x : a) std::cin >> x;
    std::vector<int> vals = a;
    std::ranges::sort(vals);
    vals.erase(std::unique(vals.begin(), vals.end()), vals.end());

    // version[i]: counts of values among a[0..i)
    SegTree st(persistent_storage, 0, int(vals.size()), 0, std::plus<>());
    std::vector<int> version{st.rt};
    for (int x : a) {
        int p = int(std::ranges::lower_bound(vals, x) - vals.begin());
        st.modify(p, p + 1, [](int &c) { c++; });
        version.push_back(st.rt);
    }
    while (q--) {
        int l, r, k;
        std::cin >> l >> r >> k;
        int p = st.find_first(std::array{version[r], version[l]}, 0, int(vals.size()), [&](int cr, int cl) {
            if (cr - cl > k) return true;
            k -= cr - cl;
            return false;
        });
        std::cout << vals[p] << "\n";
    }
}
