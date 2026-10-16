#define PROBLEM "https://judge.yosupo.jp/problem/scc"

#include "Basic/DefaultCode.hpp"
#include "Graph/SCC.hpp"

int main(){
    StarBurstStream;

    int n, m;
    cin >> n >> m;

    Graph<true> graph(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        graph.add_edge(u, v);
    }
    
    SCC scc = tarjan_SCC(graph);
    cout << scc.cnt << "\n";
    for (auto &v : scc.components() | views::reverse) {
        cout << ssize(v);
        for (int i : v) cout << " " << i;
        cout << "\n";
    }
    

}
