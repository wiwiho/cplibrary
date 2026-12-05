#pragma once

#include "SuffixArray.hpp"

struct SuffixTree {
    std::vector<int> par, len, lo, hi, suf;
    SuffixTree(const SuffixArray &sa): par{-1}, len{0}, lo{0}, hi{sa.n}, suf(sa.n) {
        auto add = [&](int p, int l, int from) {
            par.push_back(p), len.push_back(l), lo.push_back(from), hi.push_back(sa.n);
            return size() - 1;
        };
        std::vector<int> stk{0};
        for (int i = 0; i < sa.n; i++) {
            if (i > 0) {
                int h = sa.lcp[i - 1], x = -1;
                while (len[stk.back()] > h) x = stk.back(), stk.pop_back(), hi[x] = i;
                if (len[stk.back()] < h) {
                    int w = add(stk.back(), h, lo[x]);
                    par[x] = w, stk.push_back(w);
                }
            }
            stk.push_back(suf[sa.sa[i]] = add(stk.back(), sa.n - sa.sa[i], i));
        }
    }
    int size() const { return std::ssize(par); }
};
