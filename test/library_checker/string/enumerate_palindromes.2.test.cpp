#define PROBLEM "https://judge.yosupo.jp/problem/enumerate_palindromes"

#include <cassert>
#include <bits/stdc++.h>
#include "String/RollingHash.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    std::string s;
    std::cin >> s;
    int n = int(s.size());
    std::string t(s.rbegin(), s.rend());
    using H = Hash<10007, 1000000007, 1000000009, 998244353>;
    SequenceHash<H> hs(s), ht(t);
    auto is_pal = [&](int l, int r) { return hs.get(l, r) == ht.get(n - r, n - l); };
    for (int i = 0; i < 2 * n - 1; i++) {
        // centered at i / 2; the palindrome is s[l - k, r + k)
        int l = (i + 1) / 2, r = i / 2 + 1;
        int lo = 0, hi = std::min(l, n - r);
        while (lo < hi) {
            int mid = (lo + hi + 1) / 2;
            if (is_pal(l - mid, r + mid)) lo = mid;
            else hi = mid - 1;
        }
        std::cout << (r - l) + 2 * lo << " \n"[i + 1 == 2 * n - 1];
    }
}
