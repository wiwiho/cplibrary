#define PROBLEM "https://judge.yosupo.jp/problem/range_set_range_composite"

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
Func fastpow(const Func &f, int b) {
    Func ans;
    Func base = f;
    while (b > 0) {
        if (b & 1) ans = base(ans);
        base = base(base);
        b >>= 1;
    }
    return ans;
}

struct Val {
    Func f;
    int len = 1;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, q;
    std::cin >> n >> q;

    std::vector<Val> f(n);
    for (int i = 0; i < n; i++)
        std::cin >> f[i].f.a >> f[i].f.b;

    SegTree seg(f, [&](const Val &l, const Val &r){ return Val{r.f(l.f), l.len + r.len}; },
                lazy_tag<Func>([&](const Val &v, Func t){ return Val{fastpow(t, v.len), v.len}; },
                    [&](Func, Func t){ return t; }));

    while (q--) {
        int op;
        std::cin >> op;
        if (op == 0) {
            int l, r;
            modint c, d;
            std::cin >> l >> r >> c >> d;
            seg.apply(l, r, Func{c, d});
        }
        else {
            int l, r; modint x;
            std::cin >> l >> r >> x;
            std::cout << seg.query(l, r).f(x) << "\n";
        }
    }

}
