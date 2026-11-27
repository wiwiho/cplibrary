#define PROBLEM "https://www.luogu.com.cn/problem/P5496"
#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "String/PalindromicTree.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    std::string s;
    std::cin >> s;
    PalindromicTree<Lower> pam;
    std::vector<int> num{0, 0}; // number of nonempty palindromic suffixes of each state
    int ans = 0;
    for (int i = 0; i < std::ssize(s); i++) {
        int v = pam.add(char((s[i] - 'a' + ans) % 26 + 'a'));
        if (std::ssize(num) < pam.size()) num.push_back(num[pam.link[v]] + 1); // v is new
        std::cout << (ans = num[v]) << " \n"[i + 1 == std::ssize(s)];
    }
}
