#define PROBLEM "https://judge.yosupo.jp/problem/number_of_substrings"

#include <cassert>
#include <bits/stdc++.h>
#include "String/SuffixAutomaton.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    std::string s;
    std::cin >> s;
    SuffixAutomaton<Lower> sam;
    sam.insert(s);
    long long ans = 0;
    for (int v = 1; v < sam.size(); v++) ans += sam.len[v] - sam.len[sam.link[v]];
    std::cout << ans << "\n";
}
