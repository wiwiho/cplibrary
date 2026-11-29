#define PROBLEM "https://judge.yosupo.jp/problem/range_affine_point_get"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/SegmentTree.hpp"
#include "Math/ModInt.hpp"

using modint = ModInt<int, 998244353>;

struct Func {
    modint a = 1, b = 0;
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

    std::vector<modint> a(n);
    for (int i = 0; i < n; i++)
        std::cin >> a[i];

    SegTree seg(a,
            std::plus<>(),
            lazy_tag<Func>([&](modint x, Func f){ return f(x); },
                           [&](Func o, Func f){ return f(o); } )
        );

    while (q--) {
        int op;
        std::cin >> op;
        if (op == 0) {
            int l, r;
            modint b, c;
            std::cin >> l >> r >> b >> c;
            seg.apply(l, r, Func{b, c});
        }
        else {
            int i;
            std::cin >> i;
            std::cout << seg.get(i) << "\n";
        }
    }

}
