#define PROBLEM "https://judge.yosupo.jp/problem/eertree"

#include <cassert>
#include <bits/stdc++.h>
#include "String/PalindromicTree.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    std::string s;
    std::cin >> s;
    PalindromicTree<Lower> pam;
    std::vector<int> lst = pam.insert(s);
    // the problem numbers ODD = -1, EVEN = 0, the others by first occurrence: ours minus one
    std::vector<int> par(pam.size());
    for (int v = 0; v < pam.size(); v++) pam.next[v].for_each([&](char, int u) { par[u] = v; });
    std::cout << pam.size() - 2 << "\n";
    for (int v = 2; v < pam.size(); v++) std::cout << par[v] - 1 << " " << pam.link[v] - 1 << "\n";
    for (int i = 0; i < std::ssize(s); i++) std::cout << lst[i] - 1 << " \n"[i + 1 == std::ssize(s)];
}
