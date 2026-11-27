#pragma once

#include "BipartiteMatching.hpp"

template<typename W>
struct WeightedMatching {
    W weight;
    // partners, -1 if unmatched; mle[l] is the id of the matched edge of l
    std::vector<int> ml, mr, mle;
};

// maximum weight matching, O(n^3) with n = max(nl, nr); negate the weights to minimize
// with perfect, every vertex of the smaller side is matched (nullopt if impossible);
// otherwise the matching may have any size, so negative edges are never used
template<typename W>
std::optional<WeightedMatching<W>> kuhn_munkres(const BipartiteGraph<W> &g, bool perfect = false) {
    int n = std::max(g.nl, g.nr);
    // the heaviest edge of each pair
    std::vector<std::vector<int>> id(n, std::vector<int>(n, -1));
    W mx = 0;
    for (int eid = 0; eid < g.m(); eid++) {
        auto &e = g.edges[eid];
        if (id[e.from][e.to] == -1 || g.edges[id[e.from][e.to]].weight < e.weight) id[e.from][e.to] = eid;
        mx = std::max(mx, e.weight < 0 ? -e.weight : e.weight);
    }
    // a missing edge costs more than any perfect matching without it can gain
    W missing = 0;
    if (perfect) {
        BipartiteMatching bm(g);
        if (bm.hopcroft_karp() < std::min(g.nl, g.nr)) return std::nullopt;
        missing = -(W(2 * n) * mx + 1);
    }
    // padded to n x n, the padding is free
    std::vector<std::vector<W>> w(n, std::vector<W>(n, 0));
    for (int x = 0; x < g.nl; x++)
        for (int y = 0; y < g.nr; y++) {
            if (id[x][y] == -1) w[x][y] = missing;
            else w[x][y] = perfect ? g.edges[id[x][y]].weight : std::max(W(0), g.edges[id[x][y]].weight);
        }

    const W INF = std::numeric_limits<W>::max();
    std::vector<W> hl(n), hr(n), slk(n);
    std::vector<int> fl(n, -1), fr(n, -1), pre(n), qu(n), vl(n), vr(n);
    for (int x = 0; x < n; x++) hl[x] = *std::ranges::max_element(w[x]);
    int ql, qr;
    // x is reached; returns false if an augmenting path ends at x (and applies it)
    auto check = [&](int x) {
        vl[x] = 1;
        if (fl[x] != -1) {
            vr[fl[x]] = 1, qu[qr++] = fl[x];
            return true;
        }
        while (x != -1) std::swap(x, fr[fl[x] = pre[x]]);
        return false;
    };
    auto bfs = [&](int s) {
        std::ranges::fill(slk, INF), std::ranges::fill(vl, 0), std::ranges::fill(vr, 0);
        ql = qr = 0, qu[qr++] = s, vr[s] = 1;
        while (true) {
            while (ql < qr)
                for (int x = 0, y = qu[ql++]; x < n; x++) {
                    W d = hl[x] + hr[y] - w[x][y];
                    if (vl[x] || slk[x] < d) continue;
                    pre[x] = y;
                    if (d != 0) slk[x] = d;
                    else if (!check(x)) return;
                }
            W d = INF;
            for (int x = 0; x < n; x++)
                if (!vl[x]) d = std::min(d, slk[x]);
            for (int x = 0; x < n; x++) {
                if (vl[x]) hl[x] += d;
                else slk[x] -= d;
                if (vr[x]) hr[x] -= d;
            }
            for (int x = 0; x < n; x++)
                if (!vl[x] && slk[x] == 0 && !check(x)) return;
        }
    };
    for (int y = 0; y < n; y++) bfs(y);

    WeightedMatching<W> res{0, std::vector<int>(g.nl, -1), std::vector<int>(g.nr, -1), std::vector<int>(g.nl, -1)};
    for (int x = 0; x < g.nl; x++) {
        int y = fl[x];
        if (y >= g.nr || id[x][y] == -1 || (!perfect && g.edges[id[x][y]].weight < 0)) continue;
        res.ml[x] = y, res.mr[y] = x, res.mle[x] = id[x][y], res.weight += g.edges[id[x][y]].weight;
    }
    return res;
}
