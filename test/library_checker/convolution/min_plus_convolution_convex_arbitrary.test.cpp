#define PROBLEM "https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/MonotoneDynamicHull.hpp"

// candidate j of b is valid on k in [j, j + n - 1]; since a is convex, j + 1 dominates j on the right
int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);
    int n, m;
    std::cin >> n >> m;
    std::vector<long long> a(n), b(m);
    for (auto &x : a) std::cin >> x;
    for (auto &x : b) std::cin >> x;
    auto f = [&](int j, long long k) { return b[j] + a[k - j]; };
    MonotoneDynamicHull hull(f, 0, n + m - 2);
    for (int j = 0; j < m; j++) hull.add_right(j, j, j + n - 1);
    for (int k = 0; k <= n + m - 2; k++) std::cout << f(hull.query_left(k), k) << " \n"[k == n + m - 2];
}
