#define PROBLEM "https://judge.yosupo.jp/problem/lca"

#include "Basic/DefaultCode.hpp"
#include "Graph/TreeTools.hpp"

int main(){
    StarBurstStream;
    
    int n, q;
    cin >> n >> q;

    TreeTools tree(n);
    for (int i = 1; i <= n - 1; i++) {
        int p;
        cin >> p;
        tree.add_edge(p, i);
    }
    tree.build_tree(0);
    tree.build_anc();
    while (q--) {
        int u, v;
        cin >> u >> v;
        cout << tree.get_lca(u, v) << "\n";
    }

}
