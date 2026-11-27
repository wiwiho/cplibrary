#define PROBLEM "https://www.luogu.com.cn/problem/P3804"
#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "String/SuffixAutomaton.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    std::string s;
    std::cin >> s;
    SuffixAutomaton<Lower> sam;
    std::vector<int> pre = sam.insert(s);
    std::vector<long long> cnt(sam.size());
    for (int v : pre) cnt[v]++;
    long long ans = 0;
    for (int v : sam.order() | std::views::reverse) {
        if (v == 0) continue;
        if (cnt[v] > 1) ans = std::max(ans, cnt[v] * sam.len[v]);
        cnt[sam.link[v]] += cnt[v];
    }
    std::cout << ans << "\n";
}
