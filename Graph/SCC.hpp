#pragma once

#include "Graph.hpp"

struct SCC { // index should be in reversed topo order
    int n, cnt = 0;
    std::vector<int> scc;
    SCC(int _n = 0): n(_n), scc(n, -1) {}
    int &operator[](int v) {
        return scc[v];
    }
    int operator[](int v) const {
        return scc[v];
    }
    std::vector<std::vector<int>> components() {
        std::vector<std::vector<int>> res(cnt);
        for (int i = 0; i < n; i++)
            res[scc[i]].emplace_back(i);
        return res;
    }
};

template<typename EW, typename VW>
SCC tarjan_SCC(const Graph<true, EW, VW> &g) {
    int n = g.n();
    std::vector<int> in(n, -1), low(n), stk;
    std::vector<bool> instk(n);
    SCC scc(n);
    int ts = 0, cnt = 0;
    auto dfs1 = [&](auto self, int now) -> void {
        stk.emplace_back(now); instk[now] = true;
        in[now] = low[now] = ts++;
        for (auto [i, _] : g[now]) {
            if (in[i] == -1)
                self(self, i), low[now] = std::min(low[now], low[i]);
            else if (instk[i] && in[i] < in[now])
                low[now] = std::min(low[now], in[i]);
        }
        if (low[now] == in[now]) {
            for (; stk.back() != now; stk.pop_back())
                scc[stk.back()] = cnt, instk[stk.back()] = false;
            scc[now] = cnt++, instk[now] = false, stk.pop_back();
        }
    };
    for (int i = 0; i < n; i++)
        if (in[i] == -1) dfs1(dfs1, i);
    scc.cnt = cnt;
    return scc;
}
