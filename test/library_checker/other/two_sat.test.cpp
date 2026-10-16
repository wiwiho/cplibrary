#define PROBLEM "https://judge.yosupo.jp/problem/two_sat"

#include "Basic/DefaultCode.hpp"
#include "Graph/2SAT.hpp"

int main(){
    StarBurstStream;

    string s;
    int n, m;
    cin >> s >> s >> n >> m;
    
    SAT sat(n);
    for (int i = 0; i < m; i++) {
        int a, b, _;
        cin >> a >> b >> _;
        a = a < 0 ? sat.neg(-a - 1) : a - 1;
        b = b < 0 ? sat.neg(-b - 1) : b - 1;
        sat.add_clause(a, b);
    }
    bool ret = sat.solve();
    if (!ret) {
        cout << "s UNSATISFIABLE\n";
        return 0;
    }

    cout << "s SATISFIABLE\n";
    cout << "v ";
    for (int i = 0; i < n; i++) {
        if (sat.istrue[i]) cout << i + 1;
        else cout << -(i + 1);
        cout << " ";
    }
    cout << "0\n";

}
