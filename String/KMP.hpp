#pragma once

#include "Automaton.hpp"

// states are matched lengths 0..n
// link[i] is the longest proper border of s[0, i), link[0] = -1
template<typename S = std::string>
struct KMP {
    using Char = std::ranges::range_value_t<S>;
    S s;
    int n;
    std::vector<int> link;
    KMP(const S &_s): s(_s), n(std::ssize(s)), link(n + 1, -1) {
        for (int i = 0; i < n; i++) {
            int k = link[i];
            while (k != -1 && s[k] != s[i]) k = link[k];
            link[i + 1] = k + 1;
        }
    }

    int size() const { return n + 1; }
    // the state after reading c in state st, n means a full match
    int transition(int st, const Char &c) const {
        if (st == n) st = link[n];
        while (st != -1 && s[st] != c) st = link[st];
        return st + 1;
    }
    // starting positions of the occurrences of s in t
    std::vector<int> match(const auto &t) const {
        assert(n > 0);
        std::vector<int> res;
        for (int i = 0, st = 0; i < std::ssize(t); i++)
            if ((st = transition(st, t[i])) == n) res.push_back(i - n + 1);
        return res;
    }
};
static_assert(LinkedAutomaton<KMP<>>);
