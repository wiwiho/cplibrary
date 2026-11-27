#define PROBLEM "https://judge.yosupo.jp/problem/runenumerate"

#include <cassert>
#include <bits/stdc++.h>
#include "String/MainLorentz.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    std::string s;
    std::cin >> s;
    auto g = main_lorentz(s);
    std::ranges::sort(g, {}, [](auto &x) { return std::pair(x.len, x.l); });
    // for a fixed period p, merging the starting positions gives the maximal intervals of period p;
    // an interval found for several p is a run of the smallest one
    std::map<std::pair<int, int>, int> runs;
    for (int i = 0; i < std::ssize(g);) {
        int p = g[i].len, l = g[i].l, r = g[i].r;
        for (i++; i < std::ssize(g) && g[i].len == p && g[i].l <= r + 1; i++) r = std::max(r, g[i].r);
        runs.try_emplace({l, r + 2 * p}, p);
    }
    std::vector<std::array<int, 3>> res;
    for (auto [lr, p] : runs) res.push_back({p, lr.first, lr.second});
    std::ranges::sort(res);
    std::cout << res.size() << "\n";
    for (auto [t, l, r] : res) std::cout << t << " " << l << " " << r << "\n";
}
