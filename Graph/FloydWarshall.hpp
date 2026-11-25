#pragma once

// element type of a matrix such as vector<vector<T>>, std::array or T[N][N]
template<typename M>
using MatrixValue = std::remove_cvref_t<decltype(std::declval<M &>()[0][0])>;

// di[j] = min(di[j], dik + dk[j]) where dk[j] != inf; a separate function so that __restrict lets it vectorize
template<typename T>
void _floyd_warshall_row(T *__restrict di, const T *__restrict dk, T dik, int n, T inf) {
    for (int j = 0; j < n; j++) di[j] = std::min(di[j], dk[j] == inf ? inf : dik + dk[j]);
}

// d[i][j] is the edge weight (inf if none) and d[i][i] = 0 initially, distances afterwards
// returns false if there is a negative cycle, d is then unspecified
// stops at the first negative cycle, so values stay within 2(n - 1)W where W is the max |weight|;
// inf must be larger than that
template<typename M>
bool floyd_warshall(M &d, int n, MatrixValue<M> inf) {
    using T = MatrixValue<M>;
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            // row k doesn't change when d[k][k] >= 0
            if (i == k || d[i][k] == inf) continue;
            _floyd_warshall_row<T>(&d[i][0], &d[k][0], d[i][k], n, inf);
        }
        for (int i = 0; i < n; i++)
            if (d[i][i] < 0) return false;
    }
    return true;
}

// also fills nxt[i][j]: the vertex after i on a shortest path i -> j, -1 if unreachable
template<typename M, typename N>
bool floyd_warshall(M &d, int n, MatrixValue<M> inf, N &nxt) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) nxt[i][j] = d[i][j] == inf ? -1 : j;
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            if (i == k || d[i][k] == inf) continue;
            auto dik = d[i][k];
            for (int j = 0; j < n; j++)
                if (d[k][j] != inf && dik + d[k][j] < d[i][j]) d[i][j] = dik + d[k][j], nxt[i][j] = nxt[i][k];
        }
        for (int i = 0; i < n; i++)
            if (d[i][i] < 0) return false;
    }
    return true;
}
// vertices from u to v, empty if unreachable
template<typename N>
std::vector<int> floyd_warshall_path(const N &nxt, int u, int v) {
    if (nxt[u][v] == -1) return {};
    std::vector<int> res{u};
    while (u != v) res.push_back(u = nxt[u][v]);
    return res;
}
