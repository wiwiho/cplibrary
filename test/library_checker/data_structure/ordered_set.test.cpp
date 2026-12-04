#define PROBLEM "https://judge.yosupo.jp/problem/ordered_set"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/Treap.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int &x : a) std::cin >> x;

    auto tr = make_treap<int>();
    int rt = tr.build(a);
    auto less_than = [&](int x) { return [x](int y) { return y < x; }; };
    auto at_most = [&](int x) { return [x](int y) { return y <= x; }; };

    while (q--) {
        int op, x;
        std::cin >> op >> x;
        if (op == 0 || op == 1) {
            auto [l, mr] = tr.split_by(rt, less_than(x));
            auto [m, r] = tr.split_by(mr, at_most(x));
            if (op == 0 && !m) m = tr.new_node(x);
            if (op == 1) m = 0;
            rt = tr.merge(l, m, r);
        }
        else if (op == 2) {
            std::cout << (x <= tr.size(rt) ? tr.t[tr.kth(rt, x - 1)].val : -1) << "\n";
        }
        else if (op == 3) {
            std::cout << tr.count(rt, at_most(x)) << "\n";
        }
        else if (op == 4) {
            int k = tr.count(rt, at_most(x));
            std::cout << (k ? tr.t[tr.kth(rt, k - 1)].val : -1) << "\n";
        }
        else {
            int k = tr.count(rt, less_than(x));
            std::cout << (k < tr.size(rt) ? tr.t[tr.kth(rt, k)].val : -1) << "\n";
        }
    }
}
