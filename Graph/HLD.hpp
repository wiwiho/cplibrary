#pragma once

#include "RootedTree.hpp"

// O(n) memory, O(log n) queries
// a heavy path is the contiguous range [in[top[v]], in[tail[top[v]]]] of t.order
struct HLD {
    const RootedTree &t;
    std::vector<int> top, tail;

    HLD(const RootedTree &_t): t(_t), top(t.n), tail(t.n) {
        for (int v : t.order) {
            int p = t.par[v];
            top[v] = p != -1 && t.heavy[p] == v ? top[p] : v;
            tail[top[v]] = v;
        }
    }
    HLD(const RootedTree &&) = delete;

    int lca(int u, int v) const {
        while (top[u] != top[v]) {
            if (t.dpt[top[u]] < t.dpt[top[v]]) std::swap(u, v);
            u = t.par[top[u]];
        }
        return t.dpt[u] < t.dpt[v] ? u : v;
    }
    // the k-th ancestor of v, -1 if k > dpt[v]
    int jump(int v, int k) const {
        if (k > t.dpt[v]) return -1;
        while (t.dpt[v] - t.dpt[top[v]] < k) {
            k -= t.dpt[v] - t.dpt[top[v]] + 1;
            v = t.par[top[v]];
        }
        return t.order[t.in[v] - k];
    }
    // calls f(l, r, up) for non-empty ranges [l, r) of in[] covering the path u -> v in order
    // up means the range is walked from r - 1 down to l, i.e. towards the root
    // with edge = true, the edge (par[x], x) is represented by in[x] and the lca is excluded
    template<std::invocable<int, int, bool> F>
    void path(int u, int v, bool edge, F f) const {
        std::vector<std::pair<int, int>> down;
        while (top[u] != top[v]) {
            if (t.dpt[top[u]] >= t.dpt[top[v]])
                f(t.in[top[u]], t.in[u] + 1, true), u = t.par[top[u]];
            else down.emplace_back(t.in[top[v]], t.in[v] + 1), v = t.par[top[v]];
        }
        if (t.dpt[u] >= t.dpt[v]) {
            if (t.in[v] + edge < t.in[u] + 1) f(t.in[v] + edge, t.in[u] + 1, true);
        } else down.emplace_back(t.in[u] + edge, t.in[v] + 1);
        for (auto [l, r] : down | std::views::reverse) f(l, r, false);
    }
};
static_assert(LCAWithJump<HLD>);
