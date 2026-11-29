#define PROBLEM "https://judge.yosupo.jp/problem/range_affine_range_sum"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/SegmentTree.hpp"
#include "Math/ModInt.hpp"

using modint = ModInt<int, 998244353>;

struct Val {
    modint sum = 0;
    int len = 1;
};

struct Func {
    modint a = 1, b = 0;
    Val operator()(Val x) const {
        return Val{a * x.sum + b * x.len, x.len};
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

    std::vector<Val> a(n);
    for (int i = 0; i < n; i++)
        std::cin >> a[i].sum;

    SegTree seg(a,
            [](Val x, Val y) { return Val{x.sum + y.sum, x.len + y.len}; },
            lazy_tag<Func>([&](Val x, Func f){ return f(x); },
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
            int l, r;
            std::cin >> l >> r;
            std::cout << seg.query(l, r).sum << "\n";
        }
    }

}
