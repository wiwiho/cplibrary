#pragma once

#include "SuffixArray.hpp"

// the compressed trie of the suffixes of s, where every suffix ends at a node
// the same tree as the link tree of the suffix automaton of reversed s
struct SuffixTree {
    // node 0 is the root, par[0] = -1, len[v] is the length of the string of v
    // the suffixes in the subtree of v are sa[lo[v], hi[v]), so the string of v is s[sa[lo[v]], sa[lo[v]] + len[v])
    // suf[i] is the node of suffix i
    std::vector<int> par, len, lo, hi, suf;
    SuffixTree(const SuffixArray &sa): par{-1}, len{0}, lo{0}, hi{sa.n}, suf(sa.n) {
        auto add = [&](int p, int l, int from) {
            par.push_back(p), len.push_back(l), lo.push_back(from), hi.push_back(sa.n);
            return size() - 1;
        };
        std::vector<int> stk{0}; // the path to the last suffix
        for (int i = 0; i < sa.n; i++) {
            if (i > 0) {
                int h = sa.lcp[i - 1], x = -1;
                while (len[stk.back()] > h) x = stk.back(), stk.pop_back(), hi[x] = i;
                if (len[stk.back()] < h) { // split the edge to x
                    int w = add(stk.back(), h, lo[x]);
                    par[x] = w, stk.push_back(w);
                }
            }
            stk.push_back(suf[sa.sa[i]] = add(stk.back(), sa.n - sa.sa[i], i));
        }
    }
    int size() const { return std::ssize(par); }
};
