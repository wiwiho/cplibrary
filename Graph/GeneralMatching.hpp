#pragma once

#include "Graph.hpp"

// maximum matching on a general graph by Edmonds' blossom algorithm, O(V^3)
// augment and solve continue from the current matching, so edges can be added to g in between
template<typename W>
struct GeneralMatching {
    const Graph<false, W> &g;
    int n;
    // partner, -1 if unmatched; mate_edge[v] is the id of the matched edge of v
    std::vector<int> mate, mate_edge;
    int size = 0;

    GeneralMatching(const Graph<false, W> &_g): g(_g), n(g.n()), mate(n, -1), mate_edge(n, -1),
            fa(n), label(n), vis(n), pre(n), pre_edge(n) {}
    GeneralMatching(const Graph<false, W> &&) = delete;

    bool is_matched(int eid) const { return mate_edge[g.edges[eid].from] == eid; }
    // adds edge eid to the matching, its endpoints must be distinct and unmatched
    void match(int eid) {
        int u = g.edges[eid].from, v = g.edges[eid].to;
        assert(u != v && mate[u] == -1 && mate[v] == -1);
        mate[u] = v, mate[v] = u, mate_edge[u] = mate_edge[v] = eid, size++;
    }
    // removes edge eid from the matching, it must be matched
    void unmatch(int eid) {
        int u = g.edges[eid].from, v = g.edges[eid].to;
        assert(mate_edge[u] == eid);
        mate[u] = mate[v] = mate_edge[u] = mate_edge[v] = -1, size--;
    }
    // one search from an unmatched r, O(V + E) up to blossom contraction; whether the matching grew
    bool augment(int r) {
        if (mate[r] != -1 || !search(r, true)) return false;
        size++;
        return true;
    }
    // a single pass suffices: a vertex without an augmenting path never gets one later
    int solve() {
        for (int v = 0; v < n; v++) augment(v);
        return size;
    }

    // alternating paths start at s, which must be unmatched, with an unmatched edge;
    // even[v]: there is one of even length (ending with a matched edge, or v = s)
    // odd[v]: there is one of odd length (ending with an unmatched edge);
    // an augmenting path from s to t exists iff t is unmatched and odd[t]
    struct Reach { std::vector<bool> even, odd; };
    Reach alternating_reach(int s) {
        assert(mate[s] == -1);
        search(s, false);
        Reach res{std::vector<bool>(n), std::vector<bool>(n)};
        for (int v = 0; v < n; v++) {
            res.even[v] = label[v] == 0;
            // inside a blossom both parities are possible, except at its base
            res.odd[v] = label[v] == 1 || (label[v] == 0 && find(v) != v);
        }
        return res;
    }

private:
    // fa: union-find to the base of the blossom; label: -1 unreached, 0 outer (even), 1 inner (odd)
    std::vector<int> fa, label, vis, pre, pre_edge, q;
    int stamp = 0;

    int find(int v) { return fa[v] == v ? v : fa[v] = find(fa[v]); }
    int lca(int x, int y) {
        stamp++, x = find(x), y = find(y);
        for (;; std::swap(x, y))
            if (x != -1) {
                if (vis[x] == stamp) return x;
                vis[x] = stamp;
                x = mate[x] == -1 ? -1 : find(pre[mate[x]]);
            }
    }
    // contracts the path from x up to the base l, entering it through edge eid from y
    void blossom(int x, int y, int eid, int l) {
        while (find(x) != l) {
            pre[x] = y, pre_edge[x] = eid, y = mate[x];
            if (label[y] == 1) label[y] = 0, q.push_back(y);
            for (int z : {x, y})
                if (fa[z] == z) fa[z] = l;
            eid = pre_edge[y], x = pre[y];
        }
    }
    // with apply, stops at the first augmenting path and applies it;
    // otherwise unmatched vertices are only labeled and the search runs to the end
    bool search(int r, bool apply) {
        std::iota(fa.begin(), fa.end(), 0);
        std::ranges::fill(label, -1);
        q.assign(1, r), label[r] = 0;
        for (int i = 0; i < std::ssize(q); i++) {
            int x = q[i];
            for (auto [u, eid] : g[x]) {
                if (u == x) continue;
                if (label[u] == -1) {
                    pre[u] = x, pre_edge[u] = eid, label[u] = 1;
                    if (mate[u] == -1) {
                        if (!apply) continue;
                        for (int a = u, b = x;;) {
                            int last = mate[b];
                            mate[a] = b, mate[b] = a, mate_edge[a] = mate_edge[b] = pre_edge[a];
                            if (last == -1) break;
                            a = last, b = pre[a];
                        }
                        return true;
                    }
                    label[mate[u]] = 0, q.push_back(mate[u]);
                } else if (label[u] == 0 && find(u) != find(x)) {
                    int l = lca(u, x);
                    blossom(x, u, eid, l), blossom(u, x, eid, l);
                }
            }
        }
        return false;
    }
};
