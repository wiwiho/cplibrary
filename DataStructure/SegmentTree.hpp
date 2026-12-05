#pragma once

#include "NodeOperation.hpp"

template<typename AddTag>
struct LazyPush {
    AddTag add_tag;
    template<typename Node>
    void operator()(Node &p, Node &l, Node &r) const {
        add_tag(l, p.tag);
        add_tag(r, p.tag);
        p.tag = Node().tag;
    }
};

template<typename Init>
struct InitNodeT { using type = Init; };
template<typename Init> requires std::invocable<const Init &, int, int>
struct InitNodeT<Init> { using type = std::invoke_result_t<const Init &, int, int>; };
template<typename Init>
using InitNode = typename InitNodeT<Init>::type;

template<typename Node, typename Init>
Node make_init(const Init &init, int L, int R) {
    if constexpr (std::invocable<const Init &, int, int>) return init(L, R);
    else return init;
}

template<typename Node, typename Init>
struct HeapStorage {
    static constexpr bool eager = true, has_null = false, persistent = false;
    std::vector<Node> t;
    Init init;
    HeapStorage(int lo, int hi, const Init &_init): t(4 * std::max(hi - lo, 1)), init(_init) {}
    Node &operator[](int id) { return t[id]; }
    int new_root(int, int) { return 1; }
    int child(int id, int k, int, int) { return 2 * id + k; }
    void set_child(int, int, int) {}
    int touch(int id, int, int) { return id; }
    void new_version() {}
};

// Index 0 is the null node. touch() copies the null node, and, if persistent, nodes not created in the current modification.
template<typename Node, typename Init, bool persist = false>
struct DynamicStorage {
    static constexpr bool ranged = std::invocable<const Init &, int, int>;
    static constexpr bool eager = false, has_null = !ranged, persistent = persist;
    std::vector<Node> t;
    std::vector<std::array<int, 2>> ch;
    Init init;
    int fresh = 1;
    DynamicStorage(int, int, const Init &_init): t(1), ch(1), init(_init) {
        if constexpr (!ranged) t[0] = init;
    }
    Node &operator[](int id) { return t[id]; }
    int new_node(Node x, std::array<int, 2> c) {
        t.push_back(x);
        ch.push_back(c);
        return int(t.size()) - 1;
    }
    int new_root(int L, int R) { return new_node(make_init<Node>(init, L, R), {}); }
    int child(int id, int k, int L, int R) {
        if (ranged && !ch[id][k]) {
            int c = new_node(make_init<Node>(init, L, R), {});
            ch[id][k] = c;
        }
        return ch[id][k];
    }
    void set_child(int id, int k, int c) { ch[id][k] = c; }
    int touch(int id, int L, int R) {
        if (id == 0) return new_node(make_init<Node>(init, L, R), {});
        if (persistent && id < fresh) return new_node(t[id], ch[id]);
        return id;
    }
    void new_version() { fresh = int(t.size()); }
};
template<typename Node, typename Init>
using PersistentStorage = DynamicStorage<Node, Init, true>;

template<template<typename, typename> typename Storage>
struct UseStorage {};
inline constexpr UseStorage<DynamicStorage> dynamic_storage{};
inline constexpr UseStorage<PersistentStorage> persistent_storage{};

template<std::size_t, typename T>
using Repeat = T;
template<typename F, typename Node, std::size_t K>
concept NodesInvocable = []<std::size_t... I>(std::index_sequence<I...>) {
    return std::invocable<F, Repeat<I, const Node &>...>;
}(std::make_index_sequence<K>());
template<typename F, typename Node, std::size_t K>
concept NodesPredicate = []<std::size_t... I>(std::index_sequence<I...>) {
    return std::predicate<F, Repeat<I, const Node &>...>;
}(std::make_index_sequence<K>());
template<typename F, typename Node>
concept NodeModifier = std::invocable<F, Node &> &&
        (std::is_void_v<std::invoke_result_t<F, Node &>> || std::same_as<std::invoke_result_t<F, Node &>, bool>);
template<typename F, typename Node>
using FoldResult = std::decay_t<std::invoke_result_t<F, const Node &, const Node &>>;
template<typename F, typename Node>
concept NodeFolder = std::invocable<F, const Node &, const Node &> &&
        std::convertible_to<const Node &, FoldResult<F, Node>> &&
        std::convertible_to<std::invoke_result_t<F, const FoldResult<F, Node> &, const Node &>, FoldResult<F, Node>>;

template<typename Node, NodeMerger<Node> Combine, std::invocable<Node &, Node &, Node &> Push = NoPush,
        template<typename, typename> typename StorageT = HeapStorage, typename Init = Node>
struct SegTree {
    using Storage = StorageT<Node, Init>;
    int lo, hi;
    Storage s;
    [[no_unique_address]] Combine combine;
    [[no_unique_address]] Push push;
    int rt;

    SegTree(UseStorage<StorageT>, int _lo, int _hi, const Init &init, Combine _combine = Combine(), Push _push = Push()):
            lo(_lo), hi(_hi), s(lo, hi, init), combine(_combine), push(_push), rt(s.new_root(lo, hi)) {
        if constexpr (Storage::eager) {
            if (lo < hi) rt = build(rt, lo, hi, [&](int i) { return make_init<Node>(init, i, i + 1); });
        }
    }
    template<std::convertible_to<Node> U>
    SegTree(UseStorage<StorageT>, const std::vector<U> &data, Combine _combine = Combine(), Push _push = Push()):
            lo(0), hi(int(data.size())), s(lo, hi, Init()), combine(_combine), push(_push), rt(s.new_root(lo, hi)) {
        if (lo < hi) rt = build(rt, lo, hi, [&](int i) { return Node(data[i]); });
    }
    SegTree(int _lo, int _hi, const Init &init, Combine _combine = Combine(), Push _push = Push()):
            SegTree(UseStorage<StorageT>(), _lo, _hi, init, _combine, _push) {}
    template<std::convertible_to<Node> U>
    SegTree(const std::vector<U> &data, Combine _combine = Combine(), Push _push = Push()):
            SegTree(UseStorage<StorageT>(), data, _combine, _push) {}

private:
    static int mid(int L, int R) { return L + (R - L) / 2; }
    void pull(int id, int L, int R) {
        int M = mid(L, R), a = s.child(id, 0, L, M), b = s.child(id, 1, M, R);
        s[id] = to_node<Node>(combine(s[a], s[b]));
    }
    std::array<int, 2> down(int id, int L, int R) {
        int M = mid(L, R), a = s.child(id, 0, L, M), b = s.child(id, 1, M, R);
        if constexpr (!std::is_same_v<Push, NoPush>) {
            a = s.touch(a, L, M), b = s.touch(b, M, R);
            s.set_child(id, 0, a);
            s.set_child(id, 1, b);
            push(s[id], s[a], s[b]);
        }
        return {a, b};
    }
    template<std::size_t K>
    std::array<std::array<int, K>, 2> down(const std::array<int, K> &ids, int L, int R) {
        std::array<std::array<int, K>, 2> res;
        for (std::size_t i = 0; i < K; i++) {
            auto [a, b] = down(ids[i], L, R);
            res[0][i] = a, res[1][i] = b;
        }
        return res;
    }
    template<std::size_t K>
    decltype(auto) call(auto &f, const std::array<int, K> &ids) {
        return [&]<std::size_t... I>(std::index_sequence<I...>) {
            return f(std::as_const(s[ids[I]])...);
        }(std::make_index_sequence<K>());
    }
    int build(int id, int L, int R, const auto &leaf) {
        id = s.touch(id, L, R);
        if (R - L == 1) return s[id] = leaf(L), id;
        int M = mid(L, R);
        s.set_child(id, 0, build(s.child(id, 0, L, M), L, M, leaf));
        s.set_child(id, 1, build(s.child(id, 1, M, R), M, R, leaf));
        pull(id, L, R);
        return id;
    }
    // With leaves, goes down to the leaves instead of stopping at the covering nodes.
    template<std::size_t K>
    void visit(const std::array<int, K> &ids, int L, int R, int ql, int qr, auto &f, bool leaves) {
        if (ql <= L && R <= qr && (!leaves || R - L == 1)) return call(f, ids), void();
        auto [a, b] = down(ids, L, R);
        int M = mid(L, R);
        if (ql < M) visit(a, L, M, ql, qr, f, leaves);
        if (M < qr) visit(b, M, R, ql, qr, f, leaves);
    }
    int update(int id, int L, int R, int ql, int qr, auto &add_tag) {
        id = s.touch(id, L, R);
        if (ql <= L && R <= qr) {
            if constexpr (std::is_void_v<decltype(add_tag(s[id]))>) return add_tag(s[id]), id;
            else if (add_tag(s[id])) return id;
            assert(R - L > 1);
        }
        auto [a, b] = down(id, L, R);
        int M = mid(L, R);
        if (ql < M) s.set_child(id, 0, update(a, L, M, ql, qr, add_tag));
        if (M < qr) s.set_child(id, 1, update(b, M, R, ql, qr, add_tag));
        pull(id, L, R);
        return id;
    }
    // The first leaf in [ql, qr) on which pred fails, or qr.
    template<std::size_t K>
    int search_from_left(const std::array<int, K> &ids, int L, int R, int ql, int qr, auto &pred) {
        if (ql <= L && R <= qr) {
            if (call(pred, ids)) return qr;
            if (R - L == 1) return L;
        }
        auto [a, b] = down(ids, L, R);
        int M = mid(L, R);
        if (ql < M) {
            int p = search_from_left(a, L, M, ql, qr, pred);
            if (p != qr) return p;
        }
        return M < qr ? search_from_left(b, M, R, ql, qr, pred) : qr;
    }
    // The last leaf in [ql, qr) on which pred fails, or ql - 1.
    template<std::size_t K>
    int search_from_right(const std::array<int, K> &ids, int L, int R, int ql, int qr, auto &pred) {
        if (ql <= L && R <= qr) {
            if (call(pred, ids)) return ql - 1;
            if (R - L == 1) return L;
        }
        auto [a, b] = down(ids, L, R);
        int M = mid(L, R);
        if (M < qr) {
            int p = search_from_right(b, M, R, ql, qr, pred);
            if (p != ql - 1) return p;
        }
        return ql < M ? search_from_right(a, L, M, ql, qr, pred) : ql - 1;
    }
    int merge(int a, int b, int L, int R, auto &f) {
        if (!a || !b) return a ? a : b;
        a = s.touch(a, L, R);
        if (R - L == 1) return s[a] = to_node<Node>(f(std::as_const(s[a]), std::as_const(s[b]))), a;
        auto [a0, a1] = down(a, L, R);
        auto [b0, b1] = down(b, L, R);
        int M = mid(L, R);
        s.set_child(a, 0, merge(a0, b0, L, M, f));
        s.set_child(a, 1, merge(a1, b1, M, R, f));
        pull(a, L, R);
        return a;
    }
    int copy_range(int dst, int src, int L, int R, int ql, int qr) {
        if (ql <= L && R <= qr) return src;
        dst = s.touch(dst, L, R);
        auto [d0, d1] = down(dst, L, R);
        auto [s0, s1] = down(src, L, R);
        int M = mid(L, R);
        if (ql < M) s.set_child(dst, 0, copy_range(d0, s0, L, M, ql, qr));
        if (M < qr) s.set_child(dst, 1, copy_range(d1, s1, M, R, ql, qr));
        pull(dst, L, R);
        return dst;
    }
    void check_range(int ql, int qr) const { assert(lo <= ql && ql <= qr && qr <= hi); }
    // Reads must not start at the null node: with init(L, R) it has no value, and a push would give it children.
    template<std::size_t K>
    void check_roots(const std::array<int, K> &roots) const {
        assert(!std::ranges::contains(roots, 0));
    }

public:
    template<std::size_t K, NodesInvocable<Node, K> F>
    void visit(const std::array<int, K> &roots, int ql, int qr, F &&f) {
        check_range(ql, qr);
        check_roots(roots);
        if (ql < qr) visit(roots, lo, hi, ql, qr, f, false);
    }
    template<std::invocable<const Node &> F>
    void visit(int root, int ql, int qr, F &&f) { visit(std::array{root}, ql, qr, f); }
    template<std::invocable<const Node &> F>
    void visit(int ql, int qr, F &&f) { visit(rt, ql, qr, f); }

    template<std::size_t K, NodesInvocable<Node, K> F>
    void traverse(const std::array<int, K> &roots, int ql, int qr, F &&f) {
        check_range(ql, qr);
        check_roots(roots);
        if (ql < qr) visit(roots, lo, hi, ql, qr, f, true);
    }
    template<std::invocable<const Node &> F>
    void traverse(int root, int ql, int qr, F &&f) { traverse(std::array{root}, ql, qr, f); }
    template<std::invocable<const Node &> F>
    void traverse(int ql, int qr, F &&f) { traverse(rt, ql, qr, f); }

    // The leaves in [ql, qr), separated by spaces. With lazy_tag only the values are printed.
    std::string to_string(int root, int ql, int qr) {
        std::ostringstream os;
        traverse(root, ql, qr, [&](const Node &x) {
            if (os.tellp()) os << ' ';
            if constexpr (is_lazy_node<Node>) os << x.val;
            else os << x;
        });
        return os.str();
    }
    std::string to_string(int ql, int qr) { return to_string(rt, ql, qr); }

    template<NodeModifier<Node> F>
    int modify(int root, int ql, int qr, F &&add_tag) {
        check_range(ql, qr);
        s.new_version();
        return ql < qr ? update(root, lo, hi, ql, qr, add_tag) : root;
    }
    template<NodeModifier<Node> F>
    void modify(int ql, int qr, F &&add_tag) { rt = modify(rt, ql, qr, add_tag); }

    template<typename P = Push> requires requires { typename P::tag_type; }
    int apply(int root, int ql, int qr, const typename P::tag_type &t) {
        return modify(root, ql, qr, [&](Node &x) { push.give_tag(x, t); });
    }
    template<typename P = Push> requires requires { typename P::tag_type; }
    void apply(int ql, int qr, const typename P::tag_type &t) { rt = apply(rt, ql, qr, t); }

    template<NodeFolder<Node> G>
    FoldResult<G, Node> query(int root, int ql, int qr, G &&fold) {
        assert(ql < qr);
        using R = FoldResult<G, Node>;
        std::optional<R> res;
        // Bind a reference so that Node's conversion operator is used, not a greedy constructor of R.
        visit(root, ql, qr, [&](const Node &x) { res = res ? R(fold(*res, x)) : R(static_cast<const R &>(x)); });
        return *res;
    }
    auto query(int root, int ql, int qr) { return query(root, ql, qr, combine); }
    template<NodeFolder<Node> G>
    FoldResult<G, Node> query(int ql, int qr, G &&fold) { return query(rt, ql, qr, fold); }
    auto query(int ql, int qr) { return query(rt, ql, qr); }

    auto get(int root, int x) { return query(root, x, x + 1); }
    auto get(int x) { return get(rt, x); }
    int set(int root, int x, const Node &v) { return modify(root, x, x + 1, [&](Node &y) { y = v; }); }
    void set(int x, const Node &v) { rt = set(rt, x, v); }
    Node root_node(int root) {
        check_roots(std::array{root});
        return s[root];
    }
    Node root_node() { return s[rt]; }

    // The largest k in [ql, qr] such that pred holds on a[ql, k).
    template<std::size_t K, NodesPredicate<Node, K> F>
    int binary_search_from_left(const std::array<int, K> &roots, int ql, int qr, F &&pred) {
        check_range(ql, qr);
        check_roots(roots);
        return ql < qr ? search_from_left(roots, lo, hi, ql, qr, pred) : qr;
    }
    template<std::predicate<const Node &> F>
    int binary_search_from_left(int root, int ql, int qr, F &&pred) {
        return binary_search_from_left(std::array{root}, ql, qr, pred);
    }
    template<std::predicate<const Node &> F>
    int binary_search_from_left(int ql, int qr, F &&pred) { return binary_search_from_left(rt, ql, qr, pred); }

    // The smallest k in [ql, qr] such that pred holds on a(k, qr]. Note the range is (ql, qr].
    template<std::size_t K, NodesPredicate<Node, K> F>
    int binary_search_from_right(const std::array<int, K> &roots, int ql, int qr, F &&pred) {
        check_range(ql + 1, qr + 1);
        check_roots(roots);
        return ql < qr ? search_from_right(roots, lo, hi, ql + 1, qr + 1, pred) : qr;
    }
    template<std::predicate<const Node &> F>
    int binary_search_from_right(int root, int ql, int qr, F &&pred) {
        return binary_search_from_right(std::array{root}, ql, qr, pred);
    }
    template<std::predicate<const Node &> F>
    int binary_search_from_right(int ql, int qr, F &&pred) { return binary_search_from_right(rt, ql, qr, pred); }

    template<NodeMerger<Node> F> requires (Storage::has_null)
    int merge(int a, int b, F &&f) {
        s.new_version();
        return merge(a, b, lo, hi, f);
    }
    int copy_range(int dst, int src, int ql, int qr) requires (Storage::persistent) {
        check_range(ql, qr);
        check_roots(std::array{src});
        s.new_version();
        return ql < qr ? copy_range(dst, src, lo, hi, ql, qr) : dst;
    }
};

// Node is computed from the type of the initial values and Push, so these cannot be deduced from the constructors.
template<template<typename, typename> typename S, typename Init, typename Combine, typename Push = NoPush>
SegTree(UseStorage<S>, int, int, Init, Combine, Push = Push()) -> SegTree<NodeOf<InitNode<Init>, Push>, Combine, Push, S, Init>;
template<typename Init, typename Combine, typename Push = NoPush>
SegTree(int, int, Init, Combine, Push = Push()) -> SegTree<NodeOf<InitNode<Init>, Push>, Combine, Push, HeapStorage, Init>;
template<template<typename, typename> typename S, typename V, typename Combine, typename Push = NoPush>
SegTree(UseStorage<S>, std::vector<V>, Combine, Push = Push()) -> SegTree<NodeOf<V, Push>, Combine, Push, S>;
template<typename V, typename Combine, typename Push = NoPush>
SegTree(std::vector<V>, Combine, Push = Push()) -> SegTree<NodeOf<V, Push>, Combine, Push>;
