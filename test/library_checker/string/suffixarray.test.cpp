#define PROBLEM "https://judge.yosupo.jp/problem/suffixarray"

#include <cassert>
#include <bits/stdc++.h>
#include "String/SuffixArray.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    std::string s;
    std::cin >> s;
    SuffixArray sa(s);
    for (int i = 0; i < sa.n; i++) std::cout << sa.sa[i] << " \n"[i + 1 == sa.n];
}
