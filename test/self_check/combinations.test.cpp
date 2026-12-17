#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Misc/Combinations.hpp"

template<int K, bool Sorted, bool Distinct>
std::vector<std::array<int, K>> brute(int n) {
    std::vector<std::array<int, K>> res;
    std::array<int, K> id{};
    auto rec = [&](auto &&self, int j) -> void {
        if (j == K) return res.emplace_back(id), void();
        for (int x = 0; x < n; x++) {
            if (j > 0 && Sorted && (Distinct ? x <= id[j - 1] : x < id[j - 1])) continue;
            id[j] = x;
            self(self, j + 1);
        }
    };
    rec(rec, 0);
    return res;
}

template<int K>
void check(int n) {
    auto ids = std::views::iota(0, n);
    assert((ids | vw::combinations<K> | vw::to_vector) == (brute<K, true, true>(n)));
    assert((ids | vw::combinations_with_replacement<K> | vw::to_vector) == (brute<K, true, false>(n)));
    assert((ids | vw::product<K> | vw::to_vector) == (brute<K, false, false>(n)));
    // elements of a range, in the order of the indices
    std::vector<int> a(n);
    for (int i = 0; i < n; i++) a[i] = i * i + 3;
    auto want = brute<K, true, false>(n);
    for (auto &t : want) for (int &x : t) x = a[x];
    auto got = a | vw::combinations_with_replacement<K>
        | std::views::transform([](auto t) { return std::apply([](auto... x) { return std::array{x...}; }, t); });
    assert((got | vw::to_vector) == want);
}

int main() {
    for (int n = 0; n <= 6; n++) check<1>(n), check<2>(n), check<3>(n), check<4>(n), check<5>(n);
    static_assert(std::ranges::forward_range<decltype(std::views::iota(0, 5) | vw::combinations<3>)>);
    static_assert(std::ranges::view<decltype(std::views::iota(0, 5) | vw::product<2>)>);
    // values give arrays, lvalues give tuples of references
    {
        std::vector<std::string> s{"a", "b", "c"};
        static_assert(std::same_as<std::ranges::range_reference_t<decltype(std::views::iota(0, 3) | vw::product<2>)>, std::array<int, 2>>);
        static_assert(std::same_as<std::ranges::range_reference_t<decltype(s | vw::combinations<2>)>, std::tuple<std::string &, std::string &>>);
        const auto &cs = s;
        static_assert(std::same_as<std::ranges::range_reference_t<decltype(cs | vw::combinations<2>)>, std::tuple<const std::string &, const std::string &>>);
        for (auto [x, y] : s | vw::combinations<2>) x += y;
        assert(s == std::vector<std::string>({"abc", "bc", "c"}));
    }
    // temporaries are kept in the view
    {
        auto v = std::vector<int>{1, 2, 3} | vw::combinations<2>;
        std::vector<int> junk(1000, 7);
        int sum = 0;
        for (auto [x, y] : v) sum += x * y;
        assert(sum == 2 + 3 + 6);
    }
    // structured bindings, and composing with other views
    {
        int cnt = 0;
        for (auto [i, j, k] : std::views::iota(0, 5) | vw::combinations<3>) assert(i < j && j < k), cnt++;
        assert(cnt == 10);
        auto v = std::views::iota(0, 3) | vw::product<2> | std::views::filter([](auto t) { return t[0] != t[1]; });
        assert(std::ranges::distance(v) == 6);
        auto it = vw::IndexTuples<2, true, true>(4).begin();
        auto jt = it++;
        assert(*jt == (std::array{0, 1}) && *it == (std::array{0, 2}));
        assert((std::views::iota(0, 1) | vw::combinations<2>).empty() && !(std::views::iota(0, 1) | vw::product<3>).empty());
    }
}
