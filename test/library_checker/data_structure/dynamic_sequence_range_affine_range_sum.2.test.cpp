#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/Treap.hpp"
#include "Math/ModInt.hpp"

using modint = ModInt<int, 998244353>;

struct Func {
    modint a = 1, b = 0;
    Func operator()(const Func &other) const {
        return Func{a * other.a, a * other.b + b};
    }
};

// The aggregate of a subtree, with the pending tag. The elements are plain modint.
struct Sum {
    modint sum = 0;
    Func tag;
    Sum(modint v = 0): sum(v) {}
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, q;
    std::cin >> n >> q;
    std::vector<modint> a(n);
    for (auto &x : a) std::cin >> x;

    // Applies f to the whole subtree of c, including its own element.
    auto give_tag = [](auto &c, const Func &f) {
        c.val = f.a * c.val + f.b;
        c.sub.sum = f.a * c.sub.sum + f.b * c.sz;
        c.sub.tag = f(c.sub.tag);
    };
    auto tr = make_treap<modint, Sum>(
            [](const Sum &x, const Sum &y) { return Sum(x.sum + y.sum); },
            [&](auto &p, auto &l, auto &r) {
                give_tag(l, p.sub.tag);
                give_tag(r, p.sub.tag);
                p.sub.tag = Func();
            });
    int rt = tr.build(a);

    while (q--) {
        int op;
        std::cin >> op;
        if (op == 0) {
            int i;
            modint x;
            std::cin >> i >> x;
            auto [l, r] = tr.split(rt, i);
            rt = tr.merge(l, tr.new_node(x), r);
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
                give_tag(tr.t[y], Func{b, c});
            }
            else std::cout << tr.query(y).sum << "\n";
            rt = tr.merge(x, y, z);
        }
    }
}
