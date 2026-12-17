#pragma once

namespace vw {

// maps each index i to r[i], by reference; r must outlive the view
template<std::ranges::random_access_range R>
auto index_into(R &r) {
    return std::views::transform([&r](auto i) -> decltype(auto) { return r[i]; });
}

inline constexpr auto to_vector = std::ranges::to<std::vector>();

constexpr auto slice(std::ptrdiff_t l, std::ptrdiff_t r) { return std::views::drop(l) | std::views::take(r - l); }

inline constexpr auto from1 = std::views::drop(1);

// a pipeable f(views::all(r)), so temporaries are kept in the view
template<typename F>
struct Adaptor : std::ranges::range_adaptor_closure<Adaptor<F>> {
    F f;
    constexpr Adaptor(F _f): f(_f) {}
    template<std::ranges::viewable_range R> requires std::ranges::random_access_range<std::views::all_t<R>>
    auto operator()(R &&r) const { return f(std::views::all(std::forward<R>(r))); }
};

// a[i mod n] for i in [l, r); l <= r, and n > 0 unless l == r
constexpr auto cyclic_slice(std::ptrdiff_t l, std::ptrdiff_t r) {
    return Adaptor([l, r](auto a) {
        std::ptrdiff_t n = std::ranges::ssize(a), s = n ? (l % n + n) % n - l : 0;
        return std::views::iota(l + s, r + s)
            | std::views::transform([a = std::move(a), n](std::ptrdiff_t i) -> decltype(auto) { return a[i % n]; });
    });
}

constexpr auto rotated(std::ptrdiff_t k) {
    return Adaptor([k](auto a) {
        std::ptrdiff_t n = std::ranges::ssize(a);
        return std::move(a) | cyclic_slice(k, k + n);
    });
}

template<std::size_t K>
inline constexpr Adaptor cyclic_adjacent{[](auto a) {
    std::ptrdiff_t n = std::ranges::ssize(a);
    return std::move(a) | cyclic_slice(0, n + std::ptrdiff_t(K) - 1) | std::views::adjacent<K>;
}};

inline constexpr auto cyclic_pairwise = cyclic_adjacent<2>;

} // namespace vw

// r[i mod n] for every integer i; r must outlive it
template<std::ranges::random_access_range R>
struct Cyclic {
    R &r;
    Cyclic(R &_r): r(_r) {}
    decltype(auto) operator[](std::ptrdiff_t i) const {
        std::ptrdiff_t n = std::ranges::ssize(r);
        return r[(i % n + n) % n];
    }
    auto begin() const { return std::ranges::begin(r); }
    auto end() const { return std::ranges::end(r); }
};
