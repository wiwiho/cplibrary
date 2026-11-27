#define PROBLEM "https://judge.yosupo.jp/problem/aho_corasick"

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
    // trie nodes are numbered in insertion order, as the problem requires
    AhoCorasick<Lower> ac(words);
    std::cout << ac.size() << "\n";
    for (int v = 1; v < ac.size(); v++) std::cout << ac.par[v] << " " << ac.link[v] << "\n";
    for (int i = 0; i < n; i++) std::cout << ac.word[i] << " \n"[i + 1 == n];
}
