#define PROBLEM "https://judge.yosupo.jp/problem/staticrmq"

#include "Basic/DefaultCode.hpp"
#include "DataStructure/SparseTable.hpp"

int main(){
    StarBurstStream;
    
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    SparseTable<int> tab(n, a);

    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << tab.query(l, r - 1).second << "\n";
    }


}
