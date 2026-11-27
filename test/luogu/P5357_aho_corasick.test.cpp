#define PROBLEM "https://www.luogu.com.cn/problem/P5357"
#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "String/AhoCorasick.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n;
    std::cin >> n;
    std::vector<std::string> words(n);
    for (auto &w : words) std::cin >> w;
    std::string t;
    std::cin >> t;

    AhoCorasick<Lower> ac(words);
    std::vector<int> cnt(ac.size());
    for (int v = 0; char c : t) cnt[v = ac.go(v, c)]++;
    for (int v : ac.order | std::views::reverse)
        if (v != 0) cnt[ac.link[v]] += cnt[v];
    for (int i = 0; i < n; i++) std::cout << cnt[ac.word[i]] << "\n";
}
