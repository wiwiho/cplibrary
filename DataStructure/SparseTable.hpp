#pragma once

template<typename T, typename Comp = less<>>
struct SparseTable {
    int n, lg;
    vector<T> arr;
    vector<vector<int>> tab;
    Comp comp;
    SparseTable(int _n, const vector<T> &_arr, Comp _comp = Comp()): 
            n(_n), lg(__lg(n) + 1), arr(_arr), tab(lg, vector<int>(n)), comp(_comp) {
        build();
    }
    void build() {
        iota(iter(tab[0]), 0);
        for (int i = 1; i < lg; i++) {
            for (int j = 0; j + (1 << i) - 1 < n; j++)
                tab[i][j] = ranges::min(tab[i - 1][j], tab[i - 1][j + (1 << (i - 1))], comp,
                        [&](int x){ return arr[x]; });
        }
    }
    pair<int, T> query(int l, int r) {
        assert(l <= r);
        int t = __lg(r - l + 1);
        int idx = ranges::min(tab[t][l], tab[t][r - (1 << t) + 1], comp, 
                [&](int x){ return arr[x]; });
        return make_pair(idx, arr[idx]);
    }
};
