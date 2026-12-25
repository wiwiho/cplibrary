#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Flow/GomoryHu.hpp"

template<typename Cap>
void check(const Graph<false, Cap> &g) {
    int n = g.n();
    auto t = gomory_hu(g);
    assert(t.n() == n && t.m() == std::max(n - 1, 0));

    std::vector<Cap> cut(1 << n);
    for (int s = 0; s < 1 << n; s++)
        for (auto &e : g.edges)
            if ((s >> e.from & 1) != (s >> e.to & 1)) cut[s] += e.weight;

    // side[k]: the component of edges[k].from after removing edge k
    std::vector<int> side(t.m());
    for (int k = 0; k < t.m(); k++) {
        auto &e = t.edges[k];
        assert(e.from == k + 1);
        auto dfs = [&](auto &&self, int v) -> void {
            side[k] |= 1 << v;
            for (int id = 0; id < t.m(); id++) {
                auto &f = t.edges[id];
                if (id == k || (f.from != v && f.to != v)) continue;
                int u = t.opposite(v, id);
                if (!(side[k] >> u & 1)) self(self, u);
            }
        };
        dfs(dfs, e.from);
        assert(!(side[k] >> e.to & 1));
        assert(!(side[k] & 1)); // e.to is the parent when rooted at 0
        assert(cut[side[k]] == e.weight);
    }

    for (int u = 0; u < n; u++) {
        for (int v = 0; v < u; v++) {
            Cap want = std::numeric_limits<Cap>::max(), got = want;
            for (int s = 0; s < 1 << n; s++)
                if ((s >> u & 1) && !(s >> v & 1)) want = std::min(want, cut[s]);
            for (int k = 0; k < t.m(); k++)
                if ((side[k] >> u & 1) != (side[k] >> v & 1)) got = std::min(got, t.edges[k].weight);
            assert(want == got);
        }
    }
}

int main() {
    // an equivalent flow tree that is not a cut tree has edge (1, 0) here
    Graph<false, int> path(3);
    path.add_edge(0, 2, 1), path.add_edge(2, 1, 2);
    check(path);

    std::mt19937 rng(1);
    for (int n = 1; n <= 8; n++) {
        for (int it = 0; it < 3000; it++) {
            Graph<false, long long> g(n);
            int m = rng() % (2 * n + 1), w = it % 2 ? 3 : 1'000'000'000;
            for (int i = 0; i < m; i++) {
                int u = rng() % n, v = rng() % n;
                if (u != v) g.add_edge(u, v, rng() % w);
            }
            check(g);
        }
    }
}
