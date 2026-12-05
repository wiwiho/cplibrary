#pragma once

#include "Automaton.hpp"

// node 0 is the root, and par[v] < v for every other node
template<TransitionTable Next>
struct Trie {
    using Char = typename Next::Char;
    std::vector<Next> next;
    std::vector<int> par, len;
    Trie(): next(1), par{-1}, len{0} {}

    int size() const { return std::ssize(next); }
    int transition(int v, Char c) const { return next[v].get(c); }
    // the child of v by c, created if absent
    int add(int v, Char c) {
        if (int u = transition(v, c); u != -1) return u;
        int u = size();
        next[v].set(c, u);
        next.emplace_back(), par.push_back(v), len.push_back(len[v] + 1);
        return u;
    }
    // returns the node of s
    int insert(const auto &s) {
        int v = 0;
        for (auto c : s) v = add(v, c);
        return v;
    }
    // the node of s, -1 if absent
    int find(const auto &s) const {
        int v = 0;
        for (auto c : s)
            if ((v = transition(v, c)) == -1) break;
        return v;
    }
};
static_assert(TableAutomaton<Trie<Lower>>);
