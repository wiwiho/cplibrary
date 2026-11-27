#define PROBLEM "https://judge.yosupo.jp/problem/min_cost_b_flow"

#include <cassert>
#include <bits/stdc++.h>
#include "Flow/MinCostCirculation.hpp"
#include "Numeric/i128.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<long long> b(n);
    for (auto &x : b) std::cin >> x;
    std::vector<int> s(m), t(m);
    std::vector<long long> lo(m), hi(m), c(m);
    __int128 big = 1;
    for (int e = 0; e < m; e++) {
        std::cin >> s[e] >> t[e] >> lo[e] >> hi[e] >> c[e];
        // flow = lo + x with 0 <= x <= hi - lo
        b[s[e]] -= lo[e], b[t[e]] += lo[e];
        big += c[e] < 0 ? -c[e] : c[e];
    }
    if (std::accumulate(b.begin(), b.end(), 0LL) != 0) {
        std::cout << "infeasible\n";
        return 0;
    }
    // supplies and demands as edges forced by a cost of -big, closed by T -> S
    int S = n, T = n + 1;
    MinCostCirculation<long long, __int128> mc(n + 2);
    for (int e = 0; e < m; e++) mc.add_edge(s[e], t[e], hi[e] - lo[e], c[e]);
    long long sum = 0;
    std::vector<int> forced;
    for (int v = 0; v < n; v++) {
        if (b[v] > 0) forced.push_back(mc.add_edge(S, v, b[v], -big)), sum += b[v];
        else if (b[v] < 0) forced.push_back(mc.add_edge(v, T, -b[v], -big));
    }
    mc.add_edge(T, S, sum, 0);
    mc.solve();
    for (int id : forced)
        if (mc.flow(id) != mc.full[id]) {
            std::cout << "infeasible\n";
            return 0;
        }
    __int128 z = 0;
    for (int e = 0; e < m; e++) z += __int128(c[e]) * (lo[e] + mc.flow(e));
    auto p = mc.potential();
    std::cout << z << "\n";
    for (int v = 0; v < n; v++) std::cout << p[v] << "\n";
    for (int e = 0; e < m; e++) std::cout << lo[e] + mc.flow(e) << "\n";
}
