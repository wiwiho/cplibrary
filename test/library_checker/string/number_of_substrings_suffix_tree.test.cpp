#define PROBLEM "https://judge.yosupo.jp/problem/number_of_substrings"

#include <cassert>
#include <bits/stdc++.h>
#include "String/SuffixTree.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    std::string s;
    std::cin >> s;
    SuffixTree st{SuffixArray(s)};
    // every distinct substring is on exactly one edge
    long long ans = 0;
    for (int v = 1; v < st.size(); v++) ans += st.len[v] - st.len[st.par[v]];
    std::cout << ans << "\n";
}
