#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Misc/Views.hpp"
#include "Geometry/ConvexHull.hpp"

template<typename T>
concept IndexIntoAccepts = requires(T &&t) { vw::index_into(std::forward<T>(t)); };
template<typename T>
concept RotatedAccepts = requires(T &&t) { std::forward<T>(t) | vw::rotated(1); };
template<typename T>
concept CyclicAccepts = requires(T &&t) { Cyclic(std::forward<T>(t)); };

int mod(long long i, int n) { return int((i % n + n) % n); }

int main() {
    // the hull as points, replacing the input
    {
        std::vector<Point<int>> pts{ {0, 0}, {2, 0}, {1, 1}, {2, 2}, {0, 2}, {1, 0} };
        pts = get_convex_hull(pts) | vw::index_into(pts) | vw::to_vector;
        assert(pts == std::vector<Point<int>>({ {0, 0}, {2, 0}, {2, 2}, {0, 2} }));
    }
    // elements are references, so they can be modified
    {
        std::vector<int> a{10, 20, 30, 40};
        std::vector<int> id{3, 1};
        for (int &x : id | vw::index_into(a)) x = -x;
        assert(a == std::vector<int>({10, -20, 30, -40}));
        static_assert(std::same_as<std::ranges::range_reference_t<decltype(id | vw::index_into(a))>, int &>);
    }
    // const ranges, other index types and containers
    {
        const std::array<std::string, 3> s{"a", "b", "c"};
        std::vector<long long> id{2, 0, 2};
        auto v = id | vw::index_into(s) | vw::to_vector;
        static_assert(std::same_as<decltype(v), std::vector<std::string>>);
        assert(v == std::vector<std::string>({"c", "a", "c"}));
        static_assert(std::same_as<std::ranges::range_reference_t<decltype(id | vw::index_into(s))>, const std::string &>);
    }
    // temporaries are rejected, since the view would dangle
    static_assert(IndexIntoAccepts<std::vector<int> &>);
    static_assert(!IndexIntoAccepts<std::vector<int>>);
    static_assert(RotatedAccepts<std::vector<int> &>);
    static_assert(CyclicAccepts<std::vector<int> &>);
    static_assert(!CyclicAccepts<std::vector<int>>);
    // composes with other views
    {
        std::vector<int> a{5, 6, 7, 8};
        auto v = std::views::iota(0, 4) | std::views::reverse | vw::index_into(a) | vw::to_vector;
        assert(v == std::vector<int>({8, 7, 6, 5}));
    }
    // slice and from1, also on a C array larger than the data
    {
        int a[10]{0, 1, 2, 3, 4};
        assert((a | vw::slice(1, 5) | vw::to_vector) == std::vector<int>({1, 2, 3, 4}));
        assert((a | vw::slice(3, 3) | vw::to_vector).empty());
        std::vector<int> b{0, 7, 8};
        assert((b | vw::from1 | vw::to_vector) == std::vector<int>({7, 8}));
        for (int &x : b | vw::slice(0, 2)) x++;
        assert(b == std::vector<int>({1, 8, 8}));
    }
    // cyclic views against brute force
    for (int n = 0; n <= 6; n++) {
        std::vector<int> a(n);
        std::iota(a.begin(), a.end(), 100);
        if (n > 0) {
            for (long long l = -15; l <= 15; l++) for (long long r = l; r <= l + 15; r++) {
                std::vector<int> want;
                for (long long i = l; i < r; i++) want.emplace_back(a[mod(i, n)]);
                assert((a | vw::cyclic_slice(l, r) | vw::to_vector) == want);
            }
        }
        for (int k = -13; k <= 13; k++) {
            std::vector<int> want;
            for (int i = 0; i < n; i++) want.emplace_back(a[mod(i + k, n)]);
            assert((a | vw::rotated(k) | vw::to_vector) == want);
        }
        std::vector<std::tuple<int, int, int>> want3;
        std::vector<std::pair<int, int>> want2;
        for (int i = 0; i < n; i++) {
            want3.emplace_back(a[i], a[mod(i + 1, n)], a[mod(i + 2, n)]);
            want2.emplace_back(a[i], a[mod(i + 1, n)]);
        }
        std::vector<std::tuple<int, int, int>> got3;
        for (auto [x, y, z] : a | vw::cyclic_adjacent<3>) got3.emplace_back(x, y, z);
        assert(got3 == want3);
        std::vector<std::pair<int, int>> got2;
        for (auto [x, y] : a | vw::cyclic_pairwise) got2.emplace_back(x, y);
        assert(got2 == want2);
        assert(std::ranges::ssize(a | vw::cyclic_adjacent<1>) == n);
    }
    // cyclic views are random access and refer to the elements
    {
        std::vector<int> a{1, 2, 3};
        auto v = a | vw::rotated(-1);
        static_assert(std::ranges::random_access_range<decltype(v)>);
        static_assert(std::ranges::sized_range<decltype(v)>);
        static_assert(std::same_as<std::ranges::range_reference_t<decltype(v)>, int &>);
        assert(v[0] == 3 && v.size() == 3);
        v[0] = 9;
        assert(a[2] == 9);
        for (auto [x, y] : a | vw::cyclic_pairwise) x += y;
        assert(a == std::vector<int>({3, 11, 12}));
        const std::vector<int> c{4, 5};
        static_assert(std::same_as<std::ranges::range_reference_t<decltype(c | vw::cyclic_slice(-3, 3))>, const int &>);
        auto e = a | vw::cyclic_adjacent<2>;
        static_assert(std::ranges::random_access_range<decltype(e)>);
        auto [p, q] = e[2];
        assert(&p == &a[2] && &q == &a[0]);
    }
    // temporaries and other views are kept in the cyclic views
    {
        static_assert(RotatedAccepts<std::vector<int>>);
        static_assert(!RotatedAccepts<std::list<int> &>);
        auto v = std::vector<int>{1, 2, 3} | vw::rotated(1);
        std::vector<int> junk(1000, 7);
        assert((v | vw::to_vector) == std::vector<int>({2, 3, 1}));
        assert((std::views::iota(0, 5) | vw::rotated(-2) | vw::to_vector) == std::vector<int>({3, 4, 0, 1, 2}));
        static_assert(std::same_as<std::ranges::range_reference_t<decltype(std::views::iota(0, 5) | vw::cyclic_pairwise)>, std::tuple<int, int>>);
        int cnt = 0;
        for (auto [x, y] : std::views::iota(0, 4) | vw::cyclic_pairwise) cnt += (x + 1) % 4 == y;
        assert(cnt == 4);
    }
    // the cyclic index wrapper
    {
        std::vector<int> a{1, 2, 3, 4};
        Cyclic c(a);
        for (long long i = -20; i <= 20; i++) assert(&c[i] == &a[mod(i, 4)]);
        c[-1] = 7;
        assert(a[3] == 7);
        assert(std::ranges::equal(c, a));
        const std::vector<int> b{5, 6};
        Cyclic d(b);
        static_assert(std::same_as<decltype(d[0]), const int &>);
        assert(d[5] == 6);
        int arr[3]{1, 2, 3};
        Cyclic e(arr);
        assert(e[-4] == 3);
    }
}
