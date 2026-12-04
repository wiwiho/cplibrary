#pragma once

#include "NodeOperation.hpp"

struct NoReverse {
    void operator()(auto &) const {}
};

template<typename V>
struct KeepLast {
    V operator()(const V &, const V &b) const { return b; }
};

// Index 0 is the empty tree. A tree is the index of its root.
template<typename V, typename S = V, typename Combine = KeepLast<V>, typename Push = NoPush, typename Reverse = NoReverse>
    requires NodeMerger<Combine, S> && std::constructible_from<S, const V &>
struct Treap {
    struct Node {
        V val;
        S sub;
        int sz = 0;
        std::array<int, 2> ch{};
        bool rev = false;
    };
    static constexpr bool lazy = requires { typename Push::tag_type; };
    // What query returns: V with lazy_tag, S otherwise.
    using Value = std::conditional_t<lazy, V, S>;
    std::vector<Node> t;
    [[no_unique_address]] Combine combine;
    [[no_unique_address]] Push push;
    [[no_unique_address]] Reverse rev_fn;
    std::mt19937 rng{880301};

    explicit Treap(Combine _combine = Combine(), Push _push = Push(), Reverse _rev_fn = Reverse()):
            t(1), combine(_combine), push(_push), rev_fn(_rev_fn) {}

private:
    static Value &value(S &x) {
        if constexpr (lazy) return x.val;
        else return x;
    }
    static Value lift(const V &v) {
        if constexpr (lazy) return v;
        else return S(v);
    }
    void pull(int x) {
        Node &n = t[x];
        auto [l, r] = n.ch;
        n.sz = t[l].sz + 1 + t[r].sz;
        n.sub = S(n.val);
        if (l) n.sub = to_node<S>(combine(t[l].sub, n.sub));
        if (r) n.sub = to_node<S>(combine(n.sub, t[r].sub));
    }
    void down(int x) {
        Node &n = t[x];
        if (n.rev) {
            n.rev = false;
            for (int c : n.ch) if (c) reverse(c);
        }
        if constexpr (lazy) {
            if (n.sub.tag) {
                for (int c : n.ch) if (c) apply(c, *n.sub.tag);
                n.sub.tag.reset();
            }
        } else {
            // A missing child is passed as the null node t[0], which is never read.
            push(n, t[n.ch[0]], t[n.ch[1]]);
        }
    }

public:
    void seed(unsigned s) { rng.seed(s); }
    int new_node(const V &v) {
        t.emplace_back(v, S(v), 1);
        return int(t.size()) - 1;
    }
    int build(const std::ranges::random_access_range auto &data) {
        auto rec = [&](this auto &&self, int l, int r) -> int {
            if (r - l == 1) return new_node(V(data[l]));
            int m = l + (r - l) / 2, a = self(l, m);
            return merge(a, self(m, r));
        };
        int n = int(std::ranges::size(data));
        return n ? rec(0, n) : 0;
    }
    int size(int rt) const { return t[rt].sz; }
    Value query(int rt) const {
        assert(rt);
        return t[rt].sub;
    }

    void reverse(int rt) {
        Node &n = t[rt];
        std::swap(n.ch[0], n.ch[1]);
        n.rev = !n.rev;
        rev_fn(value(n.sub));
    }
    template<typename P = Push> requires requires { typename P::tag_type; }
    void apply(int rt, const typename P::tag_type &tag) {
        Node &n = t[rt];
        push.give_tag(n.sub, tag);
        n.val = push.apply(std::as_const(n.val), tag);
    }

    int merge(int a, int b) {
        if (!a || !b) return a ? a : b;
        if (int(rng() % unsigned(t[a].sz + t[b].sz)) < t[a].sz) {
            down(a);
            t[a].ch[1] = merge(t[a].ch[1], b);
            return pull(a), a;
        }
        down(b);
        t[b].ch[0] = merge(a, t[b].ch[0]);
        return pull(b), b;
    }
    int merge(int a, int b, int c, std::same_as<int> auto... rest) {
        return merge(merge(a, b), c, rest...);
    }

    // The first k elements, and the rest.
    std::pair<int, int> split(int rt, int k) {
        if (!rt) return {0, 0};
        down(rt);
        auto &[l, r] = t[rt].ch;
        if (k <= t[l].sz) {
            auto [a, b] = split(l, k);
            l = b;
            return pull(rt), std::pair{a, rt};
        }
        auto [a, b] = split(r, k - t[l].sz - 1);
        r = a;
        return pull(rt), std::pair{rt, b};
    }
    // [0, l), [l, r) and [r, n).
    std::array<int, 3> split3(int rt, int l, int r) {
        assert(l <= r);
        auto [a, bc] = split(rt, l);
        auto [b, c] = split(bc, r - l);
        return {a, b, c};
    }
    // The longest prefix whose elements all satisfy pred, and the rest.
    std::pair<int, int> split_by(int rt, std::predicate<const V &> auto &&pred) {
        if (!rt) return {0, 0};
        down(rt);
        auto &[l, r] = t[rt].ch;
        if (pred(std::as_const(t[rt].val))) {
            auto [a, b] = split_by(r, pred);
            r = a;
            return pull(rt), std::pair{rt, b};
        }
        auto [a, b] = split_by(l, pred);
        l = b;
        return pull(rt), std::pair{a, rt};
    }

    // The length of the longest prefix whose elements all satisfy pred.
    int count(int rt, std::predicate<const V &> auto &&pred) {
        int res = 0;
        for (int x = rt; x;) {
            down(x);
            auto [l, r] = t[x].ch;
            if (pred(std::as_const(t[x].val))) res += t[l].sz + 1, x = r;
            else x = l;
        }
        return res;
    }
    // The node of the k-th element (0-indexed). Its val is up to date.
    int kth(int rt, int k) {
        assert(0 <= k && k < t[rt].sz);
        for (int x = rt;;) {
            down(x);
            auto [l, r] = t[x].ch;
            if (k == t[l].sz) return x;
            if (k < t[l].sz) x = l;
            else k -= t[l].sz + 1, x = r;
        }
    }
    void modify(int rt, int k, std::invocable<V &> auto &&f) {
        assert(0 <= k && k < t[rt].sz);
        down(rt);
        auto [l, r] = t[rt].ch;
        if (k < t[l].sz) modify(l, k, f);
        else if (k > t[l].sz) modify(r, k - t[l].sz - 1, f);
        else f(t[rt].val);
        pull(rt);
    }
    // The largest k such that pred holds on the first k elements.
    int binary_search_from_left(int rt, std::predicate<const Value &> auto &&pred) {
        int res = 0;
        for (int x = rt; x;) {
            down(x);
            auto [l, r] = t[x].ch;
            if (l && !pred(std::as_const(value(t[l].sub)))) {
                x = l;
                continue;
            }
            res += t[l].sz;
            if (!pred(lift(t[x].val))) return res;
            res++, x = r;
        }
        return res;
    }
    // The smallest k such that pred holds on the elements after k, i.e. on (k, n - 1].
    int binary_search_from_right(int rt, std::predicate<const Value &> auto &&pred) {
        int res = t[rt].sz - 1;
        for (int x = rt; x;) {
            down(x);
            auto [l, r] = t[x].ch;
            if (r && !pred(std::as_const(value(t[r].sub)))) {
                x = r;
                continue;
            }
            res -= t[r].sz;
            if (!pred(lift(t[x].val))) return res;
            res--, x = l;
        }
        return res;
    }
};

// S is NodeOf<V, Push> if not given.
template<typename V, typename S = void, typename Combine = KeepLast<V>, typename Push = NoPush, typename Reverse = NoReverse>
auto make_treap(Combine combine = Combine(), Push push = Push(), Reverse rev_fn = Reverse()) {
    using Sub = std::conditional_t<std::is_void_v<S>, NodeOf<V, Push>, S>;
    return Treap<V, Sub, Combine, Push, Reverse>(combine, push, rev_fn);
}
