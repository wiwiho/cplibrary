#define PROBLEM "https://judge.yosupo.jp/problem/number_of_substrings"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/Discretizer.hpp"
#include "String/SuffixArray.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    std::string s;
    std::cin >> s;
    // as large integers compressed by Discretizer, to test the integer path
    auto a = s | std::views::transform([](char c) { return (long long)c * 1'000'000'007; }) | std::ranges::to<std::vector>();
    SuffixArray sa(Discretizer<long long>(a).compress(a));
    long long n = sa.n, ans = n * (n + 1) / 2;
    for (int x : sa.lcp) ans -= x;
    std::cout << ans << "\n";
}
