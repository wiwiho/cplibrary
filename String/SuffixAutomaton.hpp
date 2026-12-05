#pragma once

#include "Trie.hpp"

template<TransitionTable Next>
struct SuffixAutomaton {
    using Char = typename Next::Char;
    std::vector<Next> next;
    std::vector<int> link, len;
    bool built = false;
    SuffixAutomaton(): next(1) {}

    int size() const { return std::ssize(next); }
    int transition(int v, const Char &c) const {
        assert(built);
        return next[v].get(c);
    }

    std::vector<int> insert(const auto &s) {
        assert(!built);
        std::vector<int> res;
        for (int v = 0; auto c : s) {
            int u = next[v].get(c);
            if (u == -1) u = size(), next[v].set(c, u), next.emplace_back();
            res.push_back(v = u);
        }
        return res;
    }
    void build() {
        assert(!built);
        built = true;
        link.assign(size(), -1), len.assign(size(), 0);
        std::vector<int> q{0};
        for (int i = 0; i < std::ssize(q); i++) {
            std::vector<std::pair<Char, int>> ch;
            next[q[i]].for_each([&](const Char &c, int u) { if (len[u] == 0) ch.emplace_back(c, u); });
            for (auto &[c, u] : ch) extend(q[i], c, u), q.push_back(u);
        }
    }
    void build(const Trie<Next> &t) {
        assert(size() == 1 && !built);
        next = t.next;
        build();
    }
    std::vector<int> build(const auto &s) {
        std::vector<int> res = insert(s);
        build();
        return res;
    }

    // states in increasing order of len, a topological order of both link and next
    std::vector<int> order() const {
        assert(built);
        std::vector<int> cnt(std::ranges::max(len) + 2), res(size());
        for (int l : len) cnt[l + 1]++;
        std::partial_sum(cnt.begin(), cnt.end(), cnt.begin());
        for (int v = 0; v < size(); v++) res[cnt[len[v]]++] = v;
        return res;
    }

private:
    void extend(int last, const Char &c, int cur) {
        len[cur] = len[last] + 1;
        int p = link[last];
        for (; p != -1 && next[p].get(c) == -1; p = link[p]) next[p].set(c, cur);
        if (p == -1) { link[cur] = 0; return; }
        int q = next[p].get(c);
        if (len[q] == len[p] + 1) { link[cur] = q; return; }
        Next t; // the clone of q, without the trie edges to nodes not built yet
        next[q].for_each([&](const Char &d, int u) { if (len[u] > 0) t.set(d, u); });
        int cl = size();
        next.emplace_back(std::move(t)), link.emplace_back(link[q]), len.emplace_back(len[p] + 1);
        link[q] = link[cur] = cl;
        for (; p != -1 && next[p].get(c) == q; p = link[p]) next[p].set(c, cl);
    }
};
static_assert(LinkedAutomaton<SuffixAutomaton<Lower>> && TableAutomaton<SuffixAutomaton<Lower>>);
