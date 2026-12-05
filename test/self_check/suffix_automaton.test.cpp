#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "String/SuffixAutomaton.hpp"

// Checks the generalized SuffixAutomaton against the endpos classes of all substrings.
template<typename Next>
void check(const std::vector<std::string> &ws, const SuffixAutomaton<Next> &sam,
        const std::vector<std::vector<int>> &pre) {
    // endpos of every substring, as (string index, end position)
    std::map<std::string, std::set<std::pair<int, int>>> endpos;
    for (int i = 0; i < std::ssize(ws); i++)
        for (int l = 0; l < std::ssize(ws[i]); l++)
            for (int r = l + 1; r <= std::ssize(ws[i]); r++) endpos[ws[i].substr(l, r - l)].emplace(i, r);
    auto run = [&](const std::string &t) {
        int v = 0;
        for (char c : t)
            if ((v = sam.transition(v, c)) == -1) break;
        return v;
    };
    std::map<std::set<std::pair<int, int>>, int> longest;
    std::map<int, std::set<std::pair<int, int>>> class_of;
    for (auto &[t, e] : endpos) {
        int v = run(t);
        assert(v > 0);
        assert(!class_of.contains(v) || class_of[v] == e); // one state per endpos class
        class_of[v] = e;
        longest[e] = std::max(longest[e], int(t.size()));
        assert(sam.len[sam.link[v]] < std::ssize(t) && std::ssize(t) <= sam.len[v]);
    }
    assert(std::ssize(class_of) == sam.size() - 1); // minimal: no other states
    for (auto &[v, e] : class_of) assert(sam.len[v] == longest[e]);
    for (int i = 0; i < std::ssize(ws); i++)
        for (int j = 0; j < std::ssize(ws[i]); j++) assert(pre[i][j] == run(ws[i].substr(0, j + 1)));
    // rejects strings that are not substrings
    for (int len = 1; len <= 4; len++)
        for (int m = 0; m < 1 << (2 * len); m++) {
            std::string t;
            for (int k = 0; k < len; k++) t += char('a' + (m >> (2 * k) & 3));
            assert((run(t) != -1) == endpos.contains(t));
        }
    // order() is topological for link and next
    std::vector<int> ord = sam.order(), pos(sam.size());
    for (int i = 0; i < sam.size(); i++) pos[ord[i]] = i;
    for (int v = 1; v < sam.size(); v++) {
        assert(pos[sam.link[v]] < pos[v]);
        sam.next[v].for_each([&](char, int u) { assert(pos[v] < pos[u]); });
    }
}

int main() {
    std::mt19937 rng(20261206);
    for (int it = 0; it < 3000; it++) {
        int k = rng() % 4 + 1, sigma = rng() % 3 + 1;
        std::vector<std::string> ws(k);
        for (auto &w : ws) {
            w.resize(rng() % 8);
            for (char &c : w) c = char('a' + rng() % sigma);
        }
        // insert, then build
        SuffixAutomaton<Lower> a;
        std::vector<std::vector<int>> pre;
        for (auto &w : ws) pre.push_back(a.insert(w));
        a.build();
        check(ws, a, pre);
        // build from a trie
        Trie<MapNext<char>> trie;
        for (auto &w : ws) trie.insert(w);
        std::vector<std::vector<int>> tpre(k); // trie node v is state v
        for (int i = 0; i < k; i++)
            for (int j = 1; j <= std::ssize(ws[i]); j++) tpre[i].push_back(trie.find(ws[i].substr(0, j)));
        SuffixAutomaton<MapNext<char>> b;
        b.build(trie);
        check(ws, b, tpre);
        // a single string
        SuffixAutomaton<Lower> c;
        std::vector<std::vector<int>> cpre{c.build(ws[0])};
        check({ws[0]}, c, cpre);
    }
}
