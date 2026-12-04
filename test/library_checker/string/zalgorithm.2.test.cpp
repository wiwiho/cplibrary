#define PROBLEM "https://judge.yosupo.jp/problem/zalgorithm"

#include <cassert>
#include <bits/stdc++.h>
#include "String/RollingHash.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    std::string s;
    std::cin >> s;
    int n = int(s.size());
    SequenceHash<Hash<131, 1000000007, 998244353>> h(s);
    for (int i = 0; i < n; i++) {
        int lo = 0, hi = n - i;
        while (lo < hi) {
            int mid = (lo + hi + 1) / 2;
            if (h.get(0, mid) == h.get(i, i + mid)) lo = mid;
            else hi = mid - 1;
        }
        std::cout << lo << " \n"[i + 1 == n];
    }
}
