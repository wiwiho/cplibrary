#pragma once

template<typename T, typename Comp = std::less<>>
struct SparseTable {
    int n, lg;
    std::vector<T> arr;
    std::vector<std::vector<int>> tab;
    Comp comp;
    SparseTable(int _n, const std::vector<T> &_arr, Comp _comp = Comp()): 
            n(_n), lg(std::__lg(n) + 1), arr(_arr), tab(lg, std::vector<int>(n)), comp(_comp) {
        build();
    }
    void build() {
        std::iota(tab[0].begin(), tab[0].end(), 0);
        for (int i = 1; i < lg; i++) {
            for (int j = 0; j + (1 << i) - 1 < n; j++)
                tab[i][j] = std::ranges::min(tab[i - 1][j], tab[i - 1][j + (1 << (i - 1))], comp,
                        [&](int x){ return arr[x]; });
        }
    }
    // [l, r), returns (index, value) of the minimum
    std::pair<int, T> query(int l, int r) const {
        assert(l < r);
        int t = std::__lg(r - l);
        int idx = std::ranges::min(tab[t][l], tab[t][r - (1 << t)], comp, 
                [&](int x){ return arr[x]; });
        return std::make_pair(idx, arr[idx]);
    }
};
