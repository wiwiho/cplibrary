#define PROBLEM "https://judge.yosupo.jp/problem/rectangle_sum"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/SegmentTree.hpp"
#include "DataStructure/Discretizer.hpp"

struct item {
    int x, y, w;
    auto operator<=>(const item &other) const = default;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, q;
    std::cin >> n >> q;

    std::vector<item> p(n);
    Discretizer<int> discr_x, discr_y;
    for (auto &[x, y, w] : p) {
        std::cin >> x >> y >> w;
        discr_x.add(x);
        discr_y.add(y);
    }
    discr_x.build();
    discr_y.build();

    std::ranges::sort(p);

    SegTree seg(persistent_storage, 0, discr_y.size(), 0LL, std::plus<>());
    std::vector<int> rt(discr_x.size() + 1);
    rt[0] = seg.rt;
    for (auto &[x, y, w] : p) {
        x = discr_x.id(x);
        y = discr_y.id(y);
        seg.modify(y, y + 1, [&](long long &v) { v += w; });
        rt[x + 1] = seg.rt;
    }
    while (q--) {
        int l, d, r, u;
        std::cin >> l >> d >> r >> u;
        l = discr_x.lower(l);
        r = discr_x.lower(r);
        u = discr_y.lower(u);
        d = discr_y.lower(d);
        if (l == r || u == d) {
            std::cout << 0 << "\n";
            continue;
        }
        std::cout << seg.query(rt[r], d, u) - seg.query(rt[l], d, u) << "\n";
    }
}
