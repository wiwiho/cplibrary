#pragma once

#include "Trie.hpp"

// generalized suffix automaton, state 0 is the empty string
template<TransitionTable Next>
struct SuffixAutomaton {
    using Char = typename Next::Char;
    std::vector<Next> next;
    std::vector<int> link, len;
    SuffixAutomaton(): next(1), link{-1}, len{0} {}

    int size() const { return std::ssize(next); }
    int transition(int v, const Char &c) const { return next[v].get(c); }

    // the state of (the longest string of last) + c
    int extend(int last, const Char &c) {
        auto split = [&](int p, int q) { // a clone of q with len[p] + 1, redirecting p and its links
            int cl = size();
            Next t = next[q];
            next.push_back(std::move(t)), link.push_back(link[q]), len.push_back(len[p] + 1);
            link[q] = cl;
            for (; p != -1 && transition(p, c) == q; p = link[p]) next[p].set(c, cl);
            return cl;
        };
        if (int q = transition(last, c); q != -1) return len[q] == len[last] + 1 ? q : split(last, q);
        int cur = size(), p = last;
        next.emplace_back(), link.push_back(0), len.push_back(len[last] + 1);
        for (; p != -1 && transition(p, c) == -1; p = link[p]) next[p].set(c, cur);
        if (p != -1) {
            int q = transition(p, c);
            link[cur] = len[q] == len[p] + 1 ? q : split(p, q);
        }
        return cur;
    }
    // adds s, returns the state of each prefix
    std::vector<int> insert(const auto &s) {
        std::vector<int> res;
        for (int v = 0; auto c : s) res.push_back(v = extend(v, c));
        return res;
    }
    // adds the strings of t, returns the state of each trie node
    std::vector<int> insert(const Trie<Next> &t) {
        std::vector<int> res(t.size()), q{0};
        for (int i = 0; i < std::ssize(q); i++)
            t.next[q[i]].for_each([&](const Char &c, int u) { res[u] = extend(res[q[i]], c), q.push_back(u); });
        return res;
    }

    // states in increasing order of len, a topological order of both link and next
    std::vector<int> order() const {
        std::vector<int> cnt(std::ranges::max(len) + 2), res(size());
        for (int l : len) cnt[l + 1]++;
        std::partial_sum(cnt.begin(), cnt.end(), cnt.begin());
        for (int v = 0; v < size(); v++) res[cnt[len[v]]++] = v;
        return res;
    }
};
static_assert(LinkedAutomaton<SuffixAutomaton<Lower>> && TableAutomaton<SuffixAutomaton<Lower>>);
