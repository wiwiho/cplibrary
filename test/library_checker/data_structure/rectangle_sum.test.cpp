#define PROBLEM "https://judge.yosupo.jp/problem/rectangle_sum"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/SegmentTree.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, q;
    std::cin >> n >> q;
    std::vector<std::array<int, 3>> p(n);
    for (auto &[x, y, w] : p) std::cin >> x >> y >> w;
    std::ranges::sort(p);
    std::vector<int> ys;
    for (auto &[x, y, w] : p) ys.push_back(y);
    std::ranges::sort(ys);
    ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
    auto id = [&](int y) { return int(std::ranges::lower_bound(ys, y) - ys.begin()); };

    // version[i]: the first i points by x
    SegTree st(persistent_storage, 0, std::max(int(ys.size()), 1), 0LL, std::plus<>());
    std::vector<int> version{st.rt};
    for (auto &[x, y, w] : p) {
        st.modify(id(y), id(y) + 1, [&](long long &v) { v += w; });
        version.push_back(st.rt);
    }
    auto prefix = [&](int x) {
        return int(std::ranges::lower_bound(p, std::array{x, INT_MIN, INT_MIN}) - p.begin());
    };
    while (q--) {
        int l, d, r, u;
        std::cin >> l >> d >> r >> u;
        int dl = id(d), ur = id(u);
        if (dl == ur) {
            std::cout << 0 << "\n";
            continue;
        }
        std::cout << st.query(version[prefix(r)], dl, ur) - st.query(version[prefix(l)], dl, ur) << "\n";
    }
}
