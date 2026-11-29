#define PROBLEM "https://judge.yosupo.jp/problem/point_set_range_composite"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/SegmentTree.hpp"
#include "Math/ModInt.hpp"

using modint = ModInt<int, 998244353>;

struct Func {
    modint a, b;
    modint operator()(modint x) const {
        return a * x + b;
    }
    Func operator()(const Func &other) const {
        return Func{a * other.a, a * other.b + b};
    }
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, q;
    std::cin >> n >> q;

    std::vector<Func> f(n);
    for (int i = 0; i < n; i++)
        std::cin >> f[i].a >> f[i].b;

    SegTree seg(f, [&](const Func &l, const Func &r){ return r(l); });

    while (q--) {
        int op;
        std::cin >> op;
        if (op == 0) {
            int p;
            modint c, d;
            std::cin >> p >> c >> d;
            seg.set(p, Func{c, d});
        }
        else {
            int l, r; modint x;
            std::cin >> l >> r >> x;
            std::cout << seg.query(l, r)(x) << "\n";
        }
    }

}
