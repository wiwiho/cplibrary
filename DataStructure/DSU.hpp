#pragma once

struct NoInfo {};
struct NoMerge {
    void operator()(auto &, auto &) const {}
};

namespace dsu_helper {

template<typename Init>
struct InfoOfT { using type = Init; };
template<typename Init> requires std::invocable<const Init &, int>
struct InfoOfT<Init> { using type = std::remove_cvref_t<std::invoke_result_t<const Init &, int>>; };
template<typename Init>
using InfoOf = typename InfoOfT<Init>::type;

// init is either the info of every element or a function i -> info of element i.
template<typename T>
std::vector<T> make_info(int n, const auto &init) {
    std::vector<T> val;
    val.reserve(n);
    for (int i = 0; i < n; i++) {
        if constexpr (std::invocable<decltype(init), int>) val.emplace_back(init(i));
        else val.emplace_back(init);
    }
    return val;
}

// Merges y into x, by either void merge(T &x, T &y) or T merge(const T &x, const T &y).
template<typename T, typename Merge>
void merge_info(Merge &merge, T &x, T &y) {
    if constexpr (std::is_void_v<std::invoke_result_t<Merge &, T &, T &>>) merge(x, y);
    else x = merge(std::as_const(x), std::as_const(y));
}

} // namespace dsu_helper

template<typename T = NoInfo, typename Merge = NoMerge>
struct DSU {
    int n, comps;
    std::vector<int> dsu, sz;
    std::vector<T> val;
    Merge merge;
    explicit DSU(int _n): DSU(_n, T()) {}
    DSU(int _n, const auto &init, Merge _merge = Merge()):
            n(_n), comps(n), dsu(n), sz(n, 1), val(dsu_helper::make_info<T>(n, init)), merge(_merge) {
        std::ranges::iota(dsu, 0);
    }
    int findDSU(int a) {
        while (dsu[a] != a) a = dsu[a] = dsu[dsu[a]];
        return a;
    }
    bool same(int a, int b) { return findDSU(a) == findDSU(b); }
    int size(int a) { return sz[findDSU(a)]; }
    T &get(int a) { return val[findDSU(a)]; }
    // merge gets the info of the sets of a and b, in this order, whichever root is kept.
    bool unionDSU(int a, int b) {
        a = findDSU(a);
        b = findDSU(b);
        if (a == b) return false;
        dsu_helper::merge_info(merge, val[a], val[b]);
        if (sz[a] < sz[b]) {
            std::swap(a, b);
            val[a] = std::move(val[b]);
        }
        dsu[b] = a;
        sz[a] += sz[b];
        comps--;
        return true;
    }
};
template<typename Init, typename Merge>
DSU(int, Init, Merge) -> DSU<dsu_helper::InfoOf<Init>, Merge>;

template<typename T = NoInfo, typename Merge = NoMerge>
struct RollbackDSU {
    struct Record { int child, root; T old; };
    int n, comps;
    std::vector<int> dsu, sz;
    std::vector<T> val;
    std::vector<Record> hist;
    Merge merge;
    explicit RollbackDSU(int _n): RollbackDSU(_n, T()) {}
    RollbackDSU(int _n, const auto &init, Merge _merge = Merge()):
            n(_n), comps(n), dsu(n), sz(n, 1), val(dsu_helper::make_info<T>(n, init)), merge(_merge) {
        std::ranges::iota(dsu, 0);
    }
    int findDSU(int a) {
        while (dsu[a] != a) a = dsu[a];
        return a;
    }
    bool same(int a, int b) { return findDSU(a) == findDSU(b); }
    int size(int a) { return sz[findDSU(a)]; }
    const T &get(int a) { return val[findDSU(a)]; }
    // Recorded even if a and b are already in the same set.
    bool unionDSU(int a, int b) {
        a = findDSU(a);
        b = findDSU(b);
        if (a == b) {
            hist.emplace_back(-1, a, val[a]);
            return false;
        }
        T x = val[a], y = val[b];
        dsu_helper::merge_info(merge, x, y);
        if (sz[a] < sz[b]) std::swap(a, b);
        hist.emplace_back(b, a, std::exchange(val[a], std::move(x)));
        dsu[b] = a;
        sz[a] += sz[b];
        comps--;
        return true;
    }
    void set(int a, T x) {
        a = findDSU(a);
        hist.emplace_back(-1, a, std::exchange(val[a], std::move(x)));
    }
    void undo() {
        auto &[b, a, old] = hist.back();
        val[a] = std::move(old);
        if (b != -1) {
            dsu[b] = b;
            sz[a] -= sz[b];
            comps++;
        }
        hist.pop_back();
    }
    int time() const { return int(hist.size()); }
    void rollback(int t) {
        while (time() > t) undo();
    }
};
template<typename Init, typename Merge>
RollbackDSU(int, Init, Merge) -> RollbackDSU<dsu_helper::InfoOf<Init>, Merge>;
