#pragma once

#include "RootedTree.hpp"

// O(n log n) memory, O(log n) queries
struct BinaryLifting {
    const RootedTree &t;
    int lg;
    // anc[i][v] is the 2^i-th ancestor of v, roots point to themselves
    std::vector<std::vector<int>> anc;

    BinaryLifting(const RootedTree &_t): t(_t), lg(std::bit_width(unsigned(t.n))), anc(lg, std::vector<int>(t.n)) {
        for (int v = 0; v < t.n; v++) anc[0][v] = t.par[v] == -1 ? v : t.par[v];
        build();
    }
    BinaryLifting(const RootedTree &&) = delete;

    // fills the table from anc[0], which may be modified to jump elsewhere (lca and jump need parents)
    void build() {
        for (int i = 1; i < lg; i++)
            for (int v = 0; v < t.n; v++)
                anc[i][v] = anc[i - 1][anc[i - 1][v]];
    }

    // the farthest u reachable from v by jumps such that pred(u) holds
    // pred(v) must hold, and pred must hold on a prefix of the jump chain v, anc[0][v], ...
    template<std::predicate<int> P>
    int climb(int v, P pred) const {
        for (int i = lg - 1; i >= 0; i--)
            if (pred(anc[i][v])) v = anc[i][v];
        return v;
    }
    int lca(int u, int v) const {
        if (t.is_anc(u, v)) return u;
        return anc[0][climb(u, [&](int x) { return !t.is_anc(x, v); })];
    }
    // the k-th ancestor of v, -1 if k > dpt[v]
    int jump(int v, int k) const {
        if (k > t.dpt[v]) return -1;
        for (int i = 0; k; i++, k >>= 1)
            if (k & 1) v = anc[i][v];
        return v;
    }
};
static_assert(LCAWithJump<BinaryLifting>);
