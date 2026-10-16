#pragma once
#include "SCC.hpp"

struct SAT {
    int n;
    std::vector<bool> istrue;
    Graph<true> g;
    SAT(int _n): n(_n), istrue(n + n), g(n + n) {}
    int neg(int a) {
        return a >= n ? a - n : a + n;
    }
    void add_clause(int a, int b) {
        g.add_edge(neg(a), b), g.add_edge(neg(b), a);
    }
    void add_imply(int a, int b) {
        g.add_edge(a, b), g.add_edge(neg(b), neg(a));
    }
    void ensure_true(int a) {
        g.add_edge(neg(a), a);
    }
    bool solve() {
        SCC scc = tarjan_SCC(g);
        for (int i = 0; i < n; ++i) {
            if (scc[i] == scc[i + n]) return false;
            istrue[i] = scc[i] < scc[i + n];
            istrue[i + n] = !istrue[i];
        }
        return true;
    }
};
