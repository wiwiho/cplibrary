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

template<typename Node>
inline constexpr bool is_lazy_node = false;
template<typename V, typename T>
inline constexpr bool is_lazy_node<LazyNode<V, T>> = true;

// Converts the result of combine to Node. A LazyNode keeps only its value, so that a combine
// returning a child as it is (e.g. std::ranges::min) does not copy the child's pending tag.
template<typename Node>
Node to_node(const auto &x) {
    if constexpr (is_lazy_node<Node>) return static_cast<const decltype(Node::val) &>(x);
    else return x;
}

template<typename V, typename Push>
struct NodeOfT { using type = V; };
template<typename V, typename Push> requires requires { typename Push::template node_type<V>; }
struct NodeOfT<V, Push> { using type = typename Push::template node_type<V>; };
template<typename V, typename Push>
using NodeOf = typename NodeOfT<V, Push>::type;

template<typename F, typename Node>
concept NodeMerger = std::invocable<F, const Node &, const Node &> &&
        std::convertible_to<std::invoke_result_t<F, const Node &, const Node &>, Node>;
