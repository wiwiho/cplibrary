#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/DSU.hpp"

// Checks DSU and RollbackDSU against relabeling every element on random operations.
struct Info {
    int mn, mx, label;
    long long sum;
    bool operator==(const Info &) const = default;
};
// Keeps the label of the set of a, so the order of the arguments is checked too.
Info merge_info(const Info &x, const Info &y) {
    return {std::min(x.mn, y.mn), std::max(x.mx, y.mx), x.label, x.sum + y.sum};
}
Info init_info(int i) { return {i, i, i, 10LL * i + 1}; }

struct Naive {
    std::vector<int> comp;
    std::vector<Info> info; // indexed by comp
    explicit Naive(int n): comp(n), info(n) {
        std::ranges::iota(comp, 0);
        for (int i = 0; i < n; i++) info[i] = init_info(i);
    }
    bool unite(int a, int b) {
        int ca = comp[a], cb = comp[b];
        if (ca == cb) return false;
        info[ca] = merge_info(info[ca], info[cb]);
        for (int &c : comp) if (c == cb) c = ca;
        return true;
    }
    int size(int a) const { return int(std::ranges::count(comp, comp[a])); }
    int comps() const {
        auto c = comp;
        std::ranges::sort(c);
        return int(std::ranges::unique(c).begin() - c.begin());
    }
};

template<typename D>
void check(D &d, const Naive &nv, int n) {
    assert(d.comps == nv.comps());
    for (int a = 0; a < n; a++) {
        assert(d.get(a) == nv.info[nv.comp[a]]);
        assert(d.size(a) == nv.size(a));
        for (int b = 0; b < n; b++) assert(d.same(a, b) == (nv.comp[a] == nv.comp[b]));
    }
}

void test_dsu(std::mt19937 &rng, int n) {
    DSU d(n, init_info, merge_info);
    Naive nv(n);
    for (int it = 0; it < 3 * n; it++) {
        int a = int(rng() % n), b = int(rng() % n);
        assert(d.unionDSU(a, b) == nv.unite(a, b));
        check(d, nv, n);
    }
}

void test_rollback(std::mt19937 &rng, int n) {
    RollbackDSU d(n, init_info, merge_info);
    Naive nv(n);
    std::vector<std::pair<int, Naive>> saved;
    std::vector<Naive> past;
    for (int it = 0; it < 20 * n; it++) {
        int op = int(rng() % 10);
        if (op < 5) {
            int a = int(rng() % n), b = int(rng() % n);
            past.emplace_back(nv);
            assert(d.unionDSU(a, b) == nv.unite(a, b));
        } else if (op < 6) {
            int a = int(rng() % n);
            Info x{int(rng() % 100), int(rng() % 100), int(rng() % 100), int(rng() % 100)};
            past.emplace_back(nv);
            d.set(a, x);
            nv.info[nv.comp[a]] = x;
        } else if (op < 8) {
            if (past.empty()) continue;
            d.undo();
            nv = past.back();
            past.pop_back();
            while (!saved.empty() && saved.back().first > d.time()) saved.pop_back();
        } else if (op < 9) {
            saved.emplace_back(d.time(), nv);
        } else {
            if (saved.empty()) continue;
            int k = int(rng() % saved.size());
            auto [t, s] = saved[k];
            saved.erase(saved.begin() + k, saved.end());
            d.rollback(t);
            nv = s;
            past.erase(past.begin() + t, past.end());
        }
        assert(d.time() == int(past.size()));
        check(d, nv, n);
    }
}

// Small-to-large merging of heaps by an in-place merge.
void test_heap(std::mt19937 &rng, int n) {
    using PQ = std::priority_queue<int, std::vector<int>, std::greater<>>;
    DSU d(n, [](int i) { return PQ(std::greater<>(), {i}); }, [](PQ &x, PQ &y) {
        if (x.size() < y.size()) std::swap(x, y);
        for (; !y.empty(); y.pop()) x.emplace(y.top());
    });
    Naive nv(n);
    for (int it = 0; it < 3 * n; it++) {
        int a = int(rng() % n), b = int(rng() % n);
        assert(d.unionDSU(a, b) == nv.unite(a, b));
        for (int x = 0; x < n; x++) {
            assert(int(d.get(x).size()) == nv.size(x));
            assert(d.get(x).top() == nv.info[nv.comp[x]].mn);
        }
    }
}

// Kruskal reconstruction tree: the info is the top node of the set.
void test_kruskal_tree(int n) {
    int cnt = n;
    std::vector<std::array<int, 2>> ch(2 * n);
    DSU d(n, [](int i) { return i; }, [&](int x, int y) {
        ch[cnt] = {x, y};
        return cnt++;
    });
    for (int i = 0; i + 1 < n; i++) d.unionDSU(i, i + 1);
    assert(cnt == 2 * n - 1);
    for (int v = n; v < cnt; v++) assert(ch[v] == (std::array{v == n ? 0 : v - 1, v - n + 1}));
    assert(d.get(0) == 2 * n - 2);
}

int main() {
    std::mt19937 rng(20261207);
    for (int n : {1, 2, 3, 5, 10, 30}) {
        for (int rep = 0; rep < 30; rep++) {
            test_dsu(rng, n);
            test_rollback(rng, n);
            test_heap(rng, n);
        }
        test_kruskal_tree(n);
    }

    // The next element not removed, as a label that keeps the side of b.
    int n = 1000;
    DSU nxt(n + 1, [](int i) { return i; }, [](int, int y) { return y; });
    std::set<int> alive;
    for (int i = 0; i <= n; i++) alive.emplace(i);
    for (int it = 0; it < n; it++) {
        int i = int(rng() % n);
        if (alive.erase(i)) nxt.unionDSU(i, i + 1);
        int j = int(rng() % n);
        assert(nxt.get(j) == *alive.lower_bound(j));
    }
    DSU plain(5);
    assert(plain.unionDSU(0, 1) && !plain.unionDSU(1, 0) && plain.comps == 4);
    // An info given as a value instead of a function.
    DSU cnt(4, 1, std::plus<>());
    cnt.unionDSU(0, 1), cnt.unionDSU(2, 1);
    assert(cnt.get(0) == 3 && cnt.get(3) == 1);
    std::cout << "OK\n";
}
