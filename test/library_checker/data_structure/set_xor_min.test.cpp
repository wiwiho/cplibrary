#define PROBLEM "https://judge.yosupo.jp/problem/set_xor_min"

#include <cassert>
#include <bits/stdc++.h>
#include "String/Trie.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    static constexpr int B = 30;
    auto bits = [](int x) {
        return std::views::iota(0, B) | std::views::transform([x](int i) { return x >> (B - 1 - i) & 1; });
    };
    Trie<ArrayNext<2, 0>> trie;
    std::vector<int> cnt(1);
    int q;
    std::cin >> q;
    while (q--) {
        int t, x;
        std::cin >> t >> x;
        if (t == 2) {
            int v = 0, res = 0;
            for (int b : bits(x)) {
                int u = trie.transition(v, b);
                if (u == -1 || cnt[u] == 0) u = trie.transition(v, b ^ 1), res = res << 1 | 1;
                else res <<= 1;
                v = u;
            }
            std::cout << res << "\n";
            continue;
        }
        int v = trie.find(bits(x));
        if ((t == 0) == (v != -1 && cnt[v] > 0)) continue;
        v = trie.insert(bits(x));
        cnt.resize(trie.size());
        for (int d = t == 0 ? 1 : -1; v != -1; v = trie.par[v]) cnt[v] += d;
    }
}
