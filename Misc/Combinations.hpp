#pragma once
#include "Views.hpp"

namespace vw {

// index arrays in [0, n)^K in lexicographic order; Sorted: nondecreasing, Distinct: no repeats
template<int K, bool Sorted, bool Distinct>
struct IndexTuples : std::ranges::view_interface<IndexTuples<K, Sorted, Distinct>> {
    static_assert(K >= 1 && (Sorted || !Distinct));
    int n;
    IndexTuples(int _n = 0): n(_n) {}
    struct Iter {
        using value_type = std::array<int, K>;
        using difference_type = std::ptrdiff_t;
        using iterator_concept = std::forward_iterator_tag;
        value_type id{};
        int n = 0;
        value_type operator*() const { return id; }
        Iter &operator++() {
            int j = K - 1;
            while (j >= 0 && id[j] == (Distinct ? n - K + j : n - 1)) j--;
            if (j < 0) return id.fill(n), *this;
            id[j]++;
            for (int t = j + 1; t < K; t++) id[t] = Sorted ? id[t - 1] + Distinct : 0;
            return *this;
        }
        Iter operator++(int) { Iter res = *this; ++*this; return res; }
        bool operator==(const Iter &) const = default;
        bool operator==(std::default_sentinel_t) const { return id[0] == n; }
    };
    Iter begin() const {
        Iter it{{}, n};
        if (Distinct) std::iota(it.id.begin(), it.id.end(), 0);
        if (Distinct ? n < K : n == 0) it.id.fill(n);
        return it;
    }
    std::default_sentinel_t end() const { return {}; }
};

// a std::tuple of references, or a std::array for ranges of values such as iota
template<int K, bool Sorted, bool Distinct>
inline constexpr Adaptor tuples{[](auto a) {
    int n = int(std::ranges::ssize(a));
    return IndexTuples<K, Sorted, Distinct>(n) | std::views::transform([a = std::move(a)](const std::array<int, K> &id) {
        return [&]<std::size_t... J>(std::index_sequence<J...>) {
            if constexpr (std::is_reference_v<decltype(a[0])>) return std::tie(a[id[J]]...);
            else return std::array{a[id[J]]...};
        }(std::make_index_sequence<K>());
    });
}};

template<int K> inline constexpr auto combinations = tuples<K, true, true>;
template<int K> inline constexpr auto combinations_with_replacement = tuples<K, true, false>;
template<int K> inline constexpr auto product = tuples<K, false, false>;

} // namespace vw
