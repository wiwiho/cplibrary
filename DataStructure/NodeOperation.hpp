#pragma once

struct NoPush {
    void operator()(auto &, auto &, auto &) const {}
};

template<typename V, typename T>
struct LazyNode {
    V val = V();
    std::optional<T> tag;
    LazyNode() = default;
    LazyNode(const V &v): val(v) {}
    operator const V &() const { return val; }
};

template<typename T, typename Apply, typename Compose>
struct LazyTag {
    using tag_type = T;
    template<typename V>
    using node_type = LazyNode<V, T>;
    Apply apply;
    Compose compose;
    template<typename V>
    void give_tag(LazyNode<V, T> &x, const T &t) const {
        x.val = apply(std::as_const(x.val), t);
        x.tag = x.tag ? T(compose(std::as_const(*x.tag), t)) : t;
    }
    template<typename V>
    void operator()(LazyNode<V, T> &p, LazyNode<V, T> &l, LazyNode<V, T> &r) const {
        if (!p.tag) return;
        give_tag(l, *p.tag);
        give_tag(r, *p.tag);
        p.tag.reset();
    }
};
template<typename T, typename Apply, typename Compose>
LazyTag<T, Apply, Compose> lazy_tag(Apply apply, Compose compose) { return {apply, compose}; }
template<typename T, typename Apply>
LazyTag<T, Apply, Apply> lazy_tag(Apply apply) { return {apply, apply}; }

template<typename V, typename Push>
struct NodeOfT { using type = V; };
template<typename V, typename Push> requires requires { typename Push::template node_type<V>; }
struct NodeOfT<V, Push> { using type = typename Push::template node_type<V>; };
template<typename V, typename Push>
using NodeOf = typename NodeOfT<V, Push>::type;

template<typename F, typename Node>
concept NodeMerger = std::invocable<F, const Node &, const Node &> &&
        std::convertible_to<std::invoke_result_t<F, const Node &, const Node &>, Node>;
