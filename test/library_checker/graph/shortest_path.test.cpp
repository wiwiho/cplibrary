#define PROBLEM "https://judge.yosupo.jp/problem/shortest_path"

#include "Basic/DefaultCode.hpp"
#include "Graph/Dijkstra.hpp"

int main(){
    StarBurstStream;

    int n, m, s, t;
    cin >> n >> m >> s >> t;

    Graph<true, int> graph(n);
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        graph.add_edge(u, v, w);
    }

    auto sssp = dijkstra<long long>(graph, s);
    if (!sssp.reachable[t]) {
        cout << "-1\n";
        return 0;
    }
    vector<int> path = sssp.get_path(t);
    cout << sssp.dis[t] << " " << ssize(path) - 1 << "\n";
    for (int i = 0; i + 1 < ssize(path); i++) {
        cout << path[i] << " " << path[i + 1] << "\n";
    }

}
