#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/lesson/1/ALDS1/14/ALDS1_14_B"

#include <cassert>
#include <bits/stdc++.h>
#include "String/AhoCorasick.hpp"
#include "String/KMP.hpp"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    std::string t, p;
    std::cin >> t >> p;
    using Alnum = ArrayNext<'z' - '0' + 1, '0'>;
    AhoCorasick<Alnum, true> full(std::vector{p});
    AhoCorasick<Alnum> lazy(std::vector{p});
    KMP kmp(p);
    // with one word, both are the KMP automaton
    assert(full.link == kmp.link && lazy.link == kmp.link);
    int n = kmp.n;
    for (int i = 0, a = 0, b = 0, c = 0; i < std::ssize(t); i++) {
        a = full.transition(a, t[i]), b = lazy.transition(b, t[i]), c = kmp.transition(c, t[i]);
        assert(a == b && a == c);
        if (a == n) std::cout << i - n + 1 << "\n";
    }
}
