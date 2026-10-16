#define PROBLEM "https://judge.yosupo.jp/problem/two_sat"

#include <cassert>
#include <bits/stdc++.h>
#include "Graph/2SAT.hpp"

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    std::string s;
    int n, m;
    std::cin >> s >> s >> n >> m;
    
    SAT sat(n);
    for (int i = 0; i < m; i++) {
        int a, b, _;
        std::cin >> a >> b >> _;
        a = a < 0 ? sat.neg(-a - 1) : a - 1;
        b = b < 0 ? sat.neg(-b - 1) : b - 1;
        sat.add_clause(a, b);
    }
    bool ret = sat.solve();
    if (!ret) {
        std::cout << "s UNSATISFIABLE\n";
        return 0;
    }

    std::cout << "s SATISFIABLE\n";
    std::cout << "v ";
    for (int i = 0; i < n; i++) {
        if (sat.istrue[i]) std::cout << i + 1;
        else std::cout << -(i + 1);
        std::cout << " ";
    }
    std::cout << "0\n";

}
