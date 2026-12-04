#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/3/DSL/2/DSL_2_H"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/Treap.hpp"

// std::ranges::min returns a whole LazyNode, with the pending tag of a child.
int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, q;
    std::cin >> n >> q;
    auto tr = make_treap<long long>(std::ranges::min, lazy_tag<long long>(std::plus<>()));
    int rt = tr.build(std::vector<long long>(n));
    while (q--) {
        int type, s, t;
        std::cin >> type >> s >> t;
        auto [a, b, c] = tr.split3(rt, s, t + 1);
        if (type == 0) {
            long long x;
            std::cin >> x;
            tr.apply(b, x);
        } else {
            std::cout << tr.query(b) << "\n";
        }
        rt = tr.merge(a, b, c);
    }
}
