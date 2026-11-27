#pragma once

#include "RootedTree.hpp"
#include "DataStructure/SparseTable.hpp"

// O(n log n) memory, O(1) lca, no jump
struct SparseTableLCA {
    const RootedTree &t;
    // values are in[par[order[k]]]
    SparseTable<int> st;

    SparseTableLCA(const RootedTree &_t): t(_t), st(t.n, [&] {
        std::vector<int> val(t.n);
        for (int k = 0; k < t.n; k++) {
            int p = t.par[t.order[k]];
            val[k] = p == -1 ? k : t.in[p];
        }
        return val;
    }()) {}
    SparseTableLCA(const RootedTree &&) = delete;

    int lca(int u, int v) const {
        if (u == v) return u;
        auto [l, r] = std::minmax(t.in[u], t.in[v]);
        return t.order[st.query(l + 1, r + 1).second];
    }
};
static_assert(LCAImpl<SparseTableLCA>);
