#pragma once

#include "BipartiteGraph.hpp"

// both algorithms continue from the current matching, so edges can be added to g in between
// weights of g are ignored
template<typename W>
struct BipartiteMatching {
    const BipartiteGraph<W> &g;
    // partners, -1 if unmatched; mle[l] is the id of the matched edge of l
    std::vector<int> ml, mr, mle;
    int size = 0;

    BipartiteMatching(const BipartiteGraph<W> &_g): g(_g), ml(g.nl, -1), mr(g.nr, -1), mle(g.nl, -1),
            vis(g.nr), dis(g.nl), it(g.nl) {}
    BipartiteMatching(const BipartiteGraph<W> &&) = delete;

    void reset() {
        std::ranges::fill(ml, -1), std::ranges::fill(mr, -1), std::ranges::fill(mle, -1);
        size = 0;
    }
    bool is_matched(int eid) const { return mle[g.edges[eid].from] == eid; }
    // adds edge eid to the matching, its endpoints must be unmatched
    void match(int eid) {
        int l = g.edges[eid].from, r = g.edges[eid].to;
        assert(ml[l] == -1 && mr[r] == -1);
        ml[l] = r, mr[r] = l, mle[l] = eid, size++;
    }
    // removes edge eid from the matching, it must be matched
    void unmatch(int eid) {
        int l = g.edges[eid].from;
        assert(mle[l] == eid);
        mr[ml[l]] = -1, ml[l] = mle[l] = -1, size--;
    }
    // one dfs from an unmatched l, O(V + E); returns whether the matching grew
    bool augment(int l) {
        if (ml[l] != -1) return false;
        stamp++;
        return dfs(l) && ++size;
    }
    // O(VE), returns the size
    int kuhn() {
        // visited marks are shared within a pass; repeat until a pass finds nothing
        for (bool found = true; found;) {
            found = false, stamp++;
            for (int l = 0; l < g.nl; l++)
                if (ml[l] == -1 && dfs(l)) size++, found = true;
        }
        return size;
    }
    // O(E sqrt(V)), returns the size
    int hopcroft_karp() {
        while (bfs()) {
            std::ranges::fill(it, 0);
            for (int l = 0; l < g.nl; l++)
                if (ml[l] == -1 && layered_dfs(l)) size++;
        }
        return size;
    }

    // left l is vertex l and right r is vertex nl + r; edge eid goes l -> r if unmatched and
    // r -> l if matched, so alternating paths from unmatched left vertices are paths here
    Graph<true> alternating_graph() const {
        Graph<true> res(g.nl + g.nr);
        for (int eid = 0; eid < g.m(); eid++) {
            int l = g.edges[eid].from, r = g.edges[eid].to;
            if (is_matched(eid)) res.add_edge(g.nl + r, l);
            else res.add_edge(l, g.nl + r);
        }
        return res;
    }
    // {left, right} vertices reachable by alternating paths from the unmatched left vertices
    // (left ones by even paths, right ones by odd paths); a right vertex reached is unmatched
    // iff there is an augmenting path to it
    std::pair<std::vector<bool>, std::vector<bool>> alternating_reach() const {
        std::vector<int> src;
        for (int l = 0; l < g.nl; l++)
            if (ml[l] == -1) src.push_back(l);
        return reach_from(src);
    }
    // the same from one unmatched left vertex s
    std::pair<std::vector<bool>, std::vector<bool>> alternating_reach(int s) const {
        assert(ml[s] == -1);
        return reach_from({s});
    }
    // for a maximum matching: {left, right} chosen vertices of a minimum vertex cover (Konig)
    std::pair<std::vector<bool>, std::vector<bool>> min_vertex_cover() const {
        auto [zl, zr] = alternating_reach();
        std::vector<bool> cl(g.nl), cr(g.nr);
        for (int l = 0; l < g.nl; l++) cl[l] = !zl[l];
        for (int r = 0; r < g.nr; r++) cr[r] = zr[r];
        return {cl, cr};
    }
    // for a maximum matching: {left, right} chosen vertices of a maximum independent set
    std::pair<std::vector<bool>, std::vector<bool>> max_independent_set() const {
        auto [cl, cr] = min_vertex_cover();
        cl.flip(), cr.flip();
        return {cl, cr};
    }

private:
    std::vector<int> vis, dis, it;
    int stamp = 0;

    bool dfs(int l) {
        for (auto [r, eid] : g.g[l]) {
            if (vis[r] == stamp) continue;
            vis[r] = stamp;
            if (mr[r] == -1 || dfs(mr[r])) {
                ml[l] = r, mr[r] = l, mle[l] = eid;
                return true;
            }
        }
        return false;
    }
    // layers of left vertices from the unmatched ones, whether a free right vertex is reached
    bool bfs() {
        std::vector<int> q;
        for (int l = 0; l < g.nl; l++) {
            dis[l] = ml[l] == -1 ? 0 : -1;
            if (ml[l] == -1) q.push_back(l);
        }
        bool found = false;
        for (int i = 0; i < std::ssize(q); i++)
            for (auto [r, eid] : g.g[q[i]]) {
                if (mr[r] == -1) found = true;
                else if (dis[mr[r]] == -1) dis[mr[r]] = dis[q[i]] + 1, q.push_back(mr[r]);
            }
        return found;
    }
    bool layered_dfs(int l) {
        for (int &i = it[l]; i < std::ssize(g.g[l]); i++) {
            auto [r, eid] = g.g[l][i];
            if (mr[r] == -1 || (dis[mr[r]] == dis[l] + 1 && layered_dfs(mr[r]))) {
                ml[l] = r, mr[r] = l, mle[l] = eid;
                return true;
            }
        }
        dis[l] = -1;
        return false;
    }
    std::pair<std::vector<bool>, std::vector<bool>> reach_from(std::vector<int> q) const {
        std::vector<bool> zl(g.nl), zr(g.nr);
        for (int l : q) zl[l] = true;
        for (int i = 0; i < std::ssize(q); i++)
            for (auto [r, eid] : g.g[q[i]])
                if (eid != mle[q[i]] && !zr[r]) {
                    zr[r] = true;
                    if (mr[r] != -1 && !zl[mr[r]]) zl[mr[r]] = true, q.push_back(mr[r]);
                }
        return {zl, zr};
    }
};
