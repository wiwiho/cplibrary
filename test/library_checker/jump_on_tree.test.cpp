#define PROBLEM "https://judge.yosupo.jp/problem/jump_on_tree"

#include "Basic/DefaultCode.hpp"
#include "Graph/TreeTools.hpp"

int main(){
    StarBurstStream;
    
    int n, q;
    cin >> n >> q;

    TreeTools tree(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        tree.add_edge(u, v);
    }
    tree.build_tree();
    tree.build_anc();
    auto query = [&](int s, int t, int i) {
        int lca = tree.get_lca(s, t);
        int d = tree.get_dis(s, t);
        if (i > d) return -1;
        if (i <= tree.dpt[s] - tree.dpt[lca]) return tree.jump(s, i);
        return tree.jump(t, d - i);
        
    };
    while (q--) {
        int u, v, i;
        cin >> u >> v >> i;
        cout << query(u, v, i) << "\n";
    }

}
