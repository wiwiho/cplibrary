#define PROBLEM "https://www.luogu.com.cn/problem/P6139"
#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "String/SuffixAutomaton.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n;
    std::cin >> n;
    Trie<Lower> trie;
    for (int i = 0; i < n; i++) {
        std::string s;
        std::cin >> s;
        trie.insert(s);
    }
    SuffixAutomaton<Lower> sam;
    sam.insert(trie);
    long long ans = 0;
    for (int v = 1; v < sam.size(); v++) ans += sam.len[v] - sam.len[sam.link[v]];
    std::cout << ans << "\n" << sam.size() << "\n";
}
