#pragma once

#include "Trie.hpp"

// full = false: next is the trie, transition walks up the links
// full = true: next is the complete automaton, a missing transition goes to 0,
//     and u is a trie child of v iff par[u] == v
template<TransitionTable Next, bool full = false>
struct AhoCorasick {
    using Char = typename Next::Char;
    std::vector<Next> next;
    std::vector<int> par, len, link, order; // order is BFS order
    std::vector<int> word; // word[i] is the node of words[i]

    AhoCorasick(Trie<Next> t): next(std::move(t.next)), par(std::move(t.par)), len(std::move(t.len)) {
        build();
    }
    explicit AhoCorasick(const auto &words) {
        Trie<Next> t;
        for (auto &w : words) word.push_back(t.insert(w));
        next = std::move(t.next), par = std::move(t.par), len = std::move(t.len);
        build();
    }

    int size() const { return std::ssize(next); }
    int transition(int v, const Char &c) const {
        if constexpr (full) {
            int u = next[v].get(c);
            return u == -1 ? 0 : u;
        } else {
            for (; v != -1; v = link[v])
                if (int u = next[v].get(c); u != -1) return u;
            return 0;
        }
    }

private:
    void build() {
        link.assign(size(), -1), order = {0};
        for (int i = 0; i < size(); i++) {
            int v = order[i];
            next[v].for_each([&](const Char &c, int u) {
                link[u] = v == 0 ? 0 : transition(link[v], c);
                order.push_back(u);
            });
            if constexpr (full) {
                if (v == 0) continue;
                Next t = next[link[v]];
                next[v].for_each([&](const Char &c, int u) { t.set(c, u); });
                next[v] = std::move(t);
            }
        }
    }
};
static_assert(LinkedAutomaton<AhoCorasick<Lower>> && TableAutomaton<AhoCorasick<Lower, true>>);
