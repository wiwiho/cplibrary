#pragma once

#include "RootedTree.hpp"

// shared result of single-source shortest path algorithms
// parent and parent_edge are -1 for the source, unreachable vertices and neg_inf vertices
template<typename T>
struct ShortestPaths {
    std::vector<T> dis; // meaningful only if reachable and not neg_inf
    std::vector<int> parent, parent_edge;
    std::vector<bool> reachable;
    std::vector<bool> neg_inf; // reachable from a negative cycle, set only by bellman_ford

    explicit ShortestPaths(int n): dis(n), parent(n, -1), parent_edge(n, -1), reachable(n), neg_inf(n) {}

    // returns true if v is updated
    bool relax(int v, T d, int from, int eid) {
        if (reachable[v] && !(d < dis[v])) return false;
        reachable[v] = true, dis[v] = d, parent[v] = from, parent_edge[v] = eid;
        return true;
    }
    // vertices from the source to v, v must be reachable and not neg_inf
    std::vector<int> path(int v) const {
        std::vector<int> res;
        for (; v != -1; v = parent[v]) res.push_back(v);
        std::ranges::reverse(res);
        return res;
    }
    // the source and the unreachable vertices are roots
    RootedTree to_tree() const { return RootedTree::from_parents(parent, parent_edge); }
};
