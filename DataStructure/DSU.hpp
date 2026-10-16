#pragma once

struct DSU {
    int n;
    std::vector<int> dsu, sz;
    explicit DSU(int _n): n(_n), dsu(n), sz(n, 1) {
        std::iota(dsu.begin(), dsu.end(), 0);
    }
    int findDSU(int a) {
        if (dsu[a] != a) dsu[a] = findDSU(dsu[a]);
        return dsu[a];
    }
    bool unionDSU(int a, int b) {
        a = findDSU(a);
        b = findDSU(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) std::swap(a, b);
        dsu[b] = a;
        sz[a] += sz[b];
        return true;
    }
};
