#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/6/NTL/1/NTL_1_B"

#include <cassert>
#include <bits/stdc++.h>
#include "Math/FastPow.hpp"

int main() {
    long long m, n;
    std::cin >> m >> n;
    std::cout << fast_pow_mod(m, n, 1'000'000'007LL) << "\n";
}
