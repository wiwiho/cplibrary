#define PROBLEM "https://judge.yosupo.jp/problem/staticrmq"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/SparseTable.hpp"

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);
    
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int i = 0; i < n; i++) std::cin >> a[i];
    SparseTable<int> tab(n, a);

    while (q--) {
        int l, r;
        std::cin >> l >> r;
        std::cout << tab.query(l, r - 1).second << "\n";
    }


}
