#pragma once

#include "Automaton.hpp"

// state 0 has len -1 (the root), state 1 is the empty string with link 0
// transition(v, c) is c + (palindrome of v) + c, and link[v] < v for v > 0
// for v > 1: dif[v] = len[v] - len[link[v]], slink[v] is the first of link[v], link[link[v]], ... with another dif
template<TransitionTable Next>
struct PalindromicTree {
    using Char = typename Next::Char;
    std::vector<Next> next;
    std::vector<int> link, len, dif, slink;
    std::vector<Char> s;
    int last = 1; // the longest palindromic suffix of s
    PalindromicTree(): next(2), link{-1, 0}, len{-1, 0}, dif{0, 0}, slink{0, 0} {}

    int size() const { return std::ssize(next); }
    int transition(int v, const Char &c) const { return next[v].get(c); }

    // appends c, returns the longest palindromic suffix
    int add(const Char &c) {
        s.push_back(c);
        int i = std::ssize(s) - 1;
        auto fit = [&](int v) { return i - len[v] - 1 >= 0 && s[i - len[v] - 1] == c; };
        int v = last;
        while (!fit(v)) v = link[v];
        if (int u = transition(v, c); u != -1) return last = u;
        int w = 1;
        if (v != 0) {
            w = link[v];
            while (!fit(w)) w = link[w];
            w = transition(w, c);
        }
        next.emplace_back(), link.push_back(w), len.push_back(len[v] + 2);
        dif.push_back(len.back() - len[w]), slink.push_back(dif.back() == dif[w] ? slink[w] : w);
        next[v].set(c, size() - 1);
        return last = size() - 1;
    }
    // the nonempty palindromic suffixes of v form O(log n) series, longest first
    // f(u, d, k): the series is u, link[u], ... (k states) with lengths len[u], len[u] - d, ..., and then slink[u]
    void for_each_series(int v, auto f) const {
        for (; v > 1; v = slink[v]) f(v, dif[v], (len[v] - len[slink[v]]) / dif[v]);
    }
    // appends s, returns the longest palindromic suffix of each prefix
    std::vector<int> insert(const auto &t) {
        std::vector<int> res;
        for (auto c : t) res.push_back(add(c));
        return res;
    }
};
static_assert(LinkedAutomaton<PalindromicTree<Lower>> && TableAutomaton<PalindromicTree<Lower>>);
