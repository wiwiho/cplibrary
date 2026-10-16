#pragma once

template<typename T>
struct ShortestPathTree {
    std::vector<int> parent;
    std::vector<int> parent_edge;
    std::vector<int> reachable;
    std::vector<T> dis;
    ShortestPathTree(int n = 0):
        parent(n, -1), parent_edge(n, -1), reachable(n, 0), dis(n, std::numeric_limits<T>::max()) {}
    bool relax(int target, T w, int from, int from_edge) {
        if (dis[target] > w) {
            dis[target] = w;
            parent[target] = from;
            parent_edge[target] = from_edge;
            return true;
        }
        return false;
    }
    std::vector<int> get_path(int target, bool vertex = true, bool edge = false) {
        if (!reachable[target]) return {};
        std::vector<int> res;
        int cur = target;
        if (vertex) res.emplace_back(cur);
        while (cur != parent[cur]) {
            if (edge) res.emplace_back(parent_edge[cur]);
            cur = parent[cur];
            if (vertex) res.emplace_back(cur);
        }
        std::ranges::reverse(res);
        return res;
    }
};
