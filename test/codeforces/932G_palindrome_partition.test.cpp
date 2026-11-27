#define PROBLEM "https://codeforces.com/contest/932/problem/G"
#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "String/PalindromicTree.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    constexpr int MOD = 1'000'000'007;
    std::string s;
    std::cin >> s;
    int n = std::ssize(s);
    // p_1 = p_k, p_2 = p_{k-1}, ... iff s[0] s[n-1] s[1] s[n-2] ... splits into even palindromes
    PalindromicTree<Lower> pam;
    std::vector<int> dp{1}, g; // g[u]: sum of dp over the series of u, from the last time u was visited
    for (int i = 1; i <= n; i++) {
        int v = pam.add(i % 2 ? s[i / 2] : s[n - i / 2]);
        g.resize(pam.size());
        int x = 0;
        pam.for_each_series(v, [&](int u, int d, int k) {
            g[u] = dp[i - (pam.len[u] - (k - 1) * d)];
            if (k > 1) g[u] = (g[u] + g[pam.link[u]]) % MOD;
            x = (x + g[u]) % MOD;
        });
        dp.push_back(i % 2 ? 0 : x);
    }
    std::cout << dp[n] << "\n";
}
