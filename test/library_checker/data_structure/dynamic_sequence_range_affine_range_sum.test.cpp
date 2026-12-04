#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/Treap.hpp"
#include "Math/ModInt.hpp"

using modint = ModInt<int, 998244353>;

struct Val {
    modint sum = 0;
    int len = 1;
};

struct Func {
    modint a = 1, b = 0;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, q;
    std::cin >> n >> q;
    std::vector<Val> a(n);
    for (auto &x : a) std::cin >> x.sum;

    auto tr = make_treap<Val>(
            [](const Val &x, const Val &y) { return Val{x.sum + y.sum, x.len + y.len}; },
            lazy_tag<Func>([](const Val &x, const Func &f) { return Val{f.a * x.sum + f.b * x.len, x.len}; },
                           [](const Func &o, const Func &f) { return Func{f.a * o.a, f.a * o.b + f.b}; }));
    int rt = tr.build(a);

    while (q--) {
        int op;
        std::cin >> op;
        if (op == 0) {
            int i;
            modint x;
            std::cin >> i >> x;
            auto [l, r] = tr.split(rt, i);
            rt = tr.merge(l, tr.new_node(Val{x, 1}), r);
        }
        else if (op == 1) {
            int i;
            std::cin >> i;
            auto [l, m, r] = tr.split3(rt, i, i + 1);
            rt = tr.merge(l, r);
        }
        else {
            int l, r;
            std::cin >> l >> r;
            auto [x, y, z] = tr.split3(rt, l, r);
            if (op == 2) tr.reverse(y);
            else if (op == 3) {
                modint b, c;
                std::cin >> b >> c;
                tr.apply(y, Func{b, c});
            }
            else std::cout << tr.query(y).sum << "\n";
            rt = tr.merge(x, y, z);
        }
    }
}
