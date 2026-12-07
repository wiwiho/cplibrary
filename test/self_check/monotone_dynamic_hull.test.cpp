#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/MonotoneDynamicHull.hpp"

// Checks MonotoneDynamicHull against brute force on random Monge matrices, with add_left and add_right
// mixed, valid ranges, all three kinds of queries, and both binary search and intersect.
std::mt19937 rng(880301);
int rnd(int l, int r) { return int(rng() % (r - l + 1)) + l; }

template<typename Comp, bool use_intersect>
void test(int qmode) {
    int n = rnd(1, 30), lo = rnd(-5, 5), hi = lo + rnd(0, 30), m = hi - lo + 1;
    // row t + 1 is right of row t: sum of w over p <= t, q >= j
    std::vector w(n, std::vector<long long>(m)), mat(n, std::vector<long long>(m));
    for (auto &v : w) for (auto &x : v) x = rnd(0, 2) ? 0 : rnd(0, 5);
    std::vector<long long> row(n), col(m);
    for (auto &x : row) x = rnd(-50, 50);
    for (auto &x : col) x = rnd(-50, 50);
    for (int t = 0; t < n; t++)
        for (int j = 0; j < m; j++) {
            long long d = 0;
            for (int p = 0; p <= t; p++)
                for (int q = j; q < m; q++) d += w[p][q];
            mat[t][j] = row[t] + col[j] + d;
            if constexpr (std::same_as<Comp, std::greater<>>) mat[t][j] = -mat[t][j];
        }
    std::vector<int> id(n), pos(n);
    std::iota(id.begin(), id.end(), 100);
    std::ranges::shuffle(id, rng);
    for (int t = 0; t < n; t++) pos[id[t] - 100] = t;
    auto f = [&](int i, long long j) { return mat[pos[i - 100]][j - lo]; };
    Comp comp;
    // first j where b beats a; far out of range when b wins everywhere or nowhere
    auto intersect = [&](int a, int b) {
        long long k = lo;
        while (k <= hi && !comp(f(b, k), f(a, k))) k++;
        if (k > hi) k += rnd(0, 1e9);
        if (k == lo) k -= rnd(0, 1e9);
        return k;
    };
    auto hull = [&] {
        if constexpr (use_intersect) return MonotoneDynamicHull(f, lo, hi, Comp(), intersect);
        else return MonotoneDynamicHull(f, lo, hi, Comp());
    }();

    std::map<int, std::pair<long long, long long>> eff;  // row -> effective valid range
    int L = rnd(0, n - 1), R = L - 1;
    long long last = qmode == 1 ? lo : hi;
    while (R - L + 1 < n || rnd(0, 3)) {
        if (R - L + 1 < n && rnd(0, 1)) {
            bool right = L == 0 || (R < n - 1 && rnd(0, 1));
            int t = right ? ++R : (L == R + 1 ? R = L : --L);
            long long a = rnd(lo - 3, hi + 3), b = rnd(lo - 3, hi + 3);
            // the far side bound must not reach past the ones in the hull
            for (auto [el, er] : eff | std::views::values)
                if (el <= er) a = right ? std::max(a, el) : std::min(a, er);
            long long l = right ? a : b, r = right ? b : a;
            for (auto &[el, er] : eff | std::views::values)
                right ? er = std::min(er, r) : el = std::max(el, l);
            eff[t] = {std::max<long long>(l, lo), std::min<long long>(r, hi)};
            bool full = l <= lo && r >= hi && rnd(0, 1);
            if (right) full ? hull.add_right(id[t]) : hull.add_right(id[t], l, r);
            else full ? hull.add_left(id[t]) : hull.add_left(id[t], l, r);
            continue;
        }
        long long j = qmode == 0 ? rnd(lo, hi) : qmode == 1 ? std::min<long long>(hi, last + rnd(0, 2))
                                                             : std::max<long long>(lo, last - rnd(0, 2));
        last = j;
        int got = qmode == 0 ? hull.query(j) : qmode == 1 ? hull.query_left(j) : hull.query_right(j);
        int best = -1;
        for (auto [t, e] : eff)
            if (e.first <= j && j <= e.second && (best == -1 || comp(mat[t][j - lo], mat[best][j - lo]))) best = t;
        if (best == -1) {
            assert(got == -1);
        } else {
            assert(got != -1);
            int g = pos[got - 100];
            assert(eff.contains(g) && eff[g].first <= j && j <= eff[g].second);
            assert(mat[g][j - lo] == mat[best][j - lo]);
        }
    }
}

int main() {
    for (int it = 0; it < 3000; it++)
        for (int qmode = 0; qmode < 3; qmode++) {
            test<std::less<>, false>(qmode);
            test<std::greater<>, false>(qmode);
            test<std::less<>, true>(qmode);
            test<std::greater<>, true>(qmode);
        }
}
