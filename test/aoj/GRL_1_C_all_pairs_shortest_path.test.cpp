#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/1/GRL_1_C"

#include <cassert>
#include <bits/stdc++.h>
#include "Graph/FloydWarshall.hpp"
#include "Graph/Johnson.hpp"

int main() {
    int n, m;
    std::cin >> n >> m;
    const long long INF = 1e18;
    std::vector<std::vector<long long>> d(n, std::vector<long long>(n, INF));
    for (int i = 0; i < n; i++) d[i][i] = 0;
    Graph<true, long long> g(n);
    for (int i = 0; i < m; i++) {
        int s, t;
        long long w;
        std::cin >> s >> t >> w;
        d[s][t] = std::min(d[s][t], w);
        g.add_edge(s, t, w);
    }
    bool ok = floyd_warshall(d, n, INF);
    auto jd = johnson_dist<long long>(g, INF);
    assert(ok == jd.has_value());
    if (!ok) {
        std::cout << "NEGATIVE CYCLE\n";
        return 0;
    }
    assert(d == *jd);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            if (d[i][j] == INF) std::cout << "INF";
            else std::cout << d[i][j];
            std::cout << (j + 1 == n ? '\n' : ' ');
        }
}
