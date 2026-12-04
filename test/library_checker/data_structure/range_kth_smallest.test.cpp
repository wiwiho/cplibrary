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
    for (int i = 0; i < n; i++) std::cin >> a[i];

    std::vector<int> discr = a;
    discr.emplace_back(-1);
    std::ranges::sort(discr);
    discr.resize(std::unique(discr.begin(), discr.end()) - discr.begin());

    for (int i = 0; i < n; i++)
        a[i] = std::ranges::lower_bound(discr, a[i]) - discr.begin();
    SegTree seg(persistent_storage, 0, std::ssize(discr), 0, std::plus<>());
    std::vector<int> rt(n + 1);
    rt[0] = seg.rt;
    std::vector<int> cnt(std::ssize(discr));
    for (int i = 0; i < n; i++)
        cnt[a[i]]++, rt[i + 1] = seg.set(rt[i], a[i], cnt[a[i]]);

    while (q--) {
        int l, r, k;
        std::cin >> l >> r >> k; // (k+1)-th smallest
        int total = 0;
        // the largest p with sum of [0, p) <= k
        int p = seg.binary_search_from_left(std::array{rt[l], rt[r]}, 0, std::size(discr), [&](int cl, int cr) {
            if (total + (cr - cl) > k) return false;
            total += cr - cl;
            return true;
        });
        std::cout << discr[p]  << "\n";
    }
}
