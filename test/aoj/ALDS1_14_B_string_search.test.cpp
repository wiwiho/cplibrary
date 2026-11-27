#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/lesson/1/ALDS1/14/ALDS1_14_B"

#include <cassert>
#include <bits/stdc++.h>
#include "String/KMP.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    std::string t, p;
    std::cin >> t >> p;
    for (int i : KMP(p).match(t)) std::cout << i << "\n";
}
