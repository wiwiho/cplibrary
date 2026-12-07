#pragma once

struct IntersectWithBinarySearch {};

// Best candidate i of f(i, j) for each j. A candidate added by add_right (add_left) dominates every
// candidate already in the hull on the right (left): among the positions where both are valid, the
// right one of the two is strictly better exactly on a suffix. Ties go to the left one.
// intersect(a, b) for a left of b: the first j where b is strictly better than a.
template<typename F, typename Comp = std::less<>, typename Intersect = IntersectWithBinarySearch>
    requires std::invocable<F &, int, long long> &&
            (std::same_as<Intersect, IntersectWithBinarySearch> ||
             std::convertible_to<std::invoke_result_t<Intersect &, int, int>, long long>)
struct MonotoneDynamicHull {
    static constexpr long long INF = std::numeric_limits<long long>::max();
    struct Seg {
        int i;
        long long l, r;
    };
    F f;
    long long lo, hi;
    Comp comp;
    Intersect intersect;
    std::deque<Seg> dq;
    MonotoneDynamicHull(F _f, long long _lo, long long _hi, Comp _comp = Comp(), Intersect _intersect = Intersect())
        : f(_f), lo(_lo), hi(_hi), comp(_comp), intersect(_intersect) {}
    bool right_wins(int a, int b, long long x) {
        return comp(f(b, x), f(a, x));
    }
    // first x in [from, to] where b beats a, given that it does at to
    long long split(int a, int b, long long from, long long to) {
        if constexpr (!std::same_as<Intersect, IntersectWithBinarySearch>) {
            return std::clamp<long long>(intersect(a, b), from, to);
        } else {
            for (long long ng = from - 1; to - ng > 1;) {
                long long mid = ng + (to - ng) / 2;
                (right_wins(a, b, mid) ? to : ng) = mid;
            }
            return to;
        }
    }
    // i is valid on [l, r]; the candidates in the hull become invalid after r
    void add_right(int i, long long l = -INF, long long r = INF) {
        l = std::max(l, lo), r = std::min(r, hi);
        while (!dq.empty() && dq.back().l > r) dq.pop_back();
        if (!dq.empty()) dq.back().r = std::min(dq.back().r, r);
        while (!dq.empty() && dq.back().l >= l && right_wins(dq.back().i, i, dq.back().l)) dq.pop_back();
        long long x = l;
        if (!dq.empty() && dq.back().r >= l) {
            auto &b = dq.back();
            x = split(b.i, i, std::max(b.l, l), b.r + 1);
            b.r = x - 1;
        }
        if (x <= r) dq.emplace_back(i, x, r);
    }
    // i is valid on [l, r]; the candidates in the hull become invalid before l
    void add_left(int i, long long l = -INF, long long r = INF) {
        l = std::max(l, lo), r = std::min(r, hi);
        while (!dq.empty() && dq.front().r < l) dq.pop_front();
        if (!dq.empty()) dq.front().l = std::max(dq.front().l, l);
        while (!dq.empty() && dq.front().r <= r && !right_wins(i, dq.front().i, dq.front().r)) dq.pop_front();
        long long x = r + 1;
        if (!dq.empty() && dq.front().l <= r) {
            auto &b = dq.front();
            x = split(i, b.i, b.l, std::min(b.r, r) + 1);
            b.l = x;
        }
        if (l < x) dq.emplace_front(i, l, x - 1);
    }
    // -1 if no candidate is valid at j
    int query(long long j) const {
        auto it = std::ranges::upper_bound(dq, j, {}, &Seg::l);
        return it == dq.begin() || (--it)->r < j ? -1 : it->i;
    }
    // j is nondecreasing over the calls; positions left of j are discarded
    int query_left(long long j) {
        while (!dq.empty() && dq.front().r < j) dq.pop_front();
        return dq.empty() || dq.front().l > j ? -1 : dq.front().i;
    }
    // j is nonincreasing over the calls; positions right of j are discarded
    int query_right(long long j) {
        while (!dq.empty() && dq.back().l > j) dq.pop_back();
        return dq.empty() || dq.back().r < j ? -1 : dq.back().i;
    }
};
