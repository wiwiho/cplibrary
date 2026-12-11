#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Misc/Views.hpp"
#include "Geometry/ConvexHull.hpp"

template<typename T>
concept IndexIntoAccepts = requires(T &&t) { index_into(std::forward<T>(t)); };

int main() {
    // the hull as points, replacing the input
    {
        std::vector<Point<int>> pts{ {0, 0}, {2, 0}, {1, 1}, {2, 2}, {0, 2}, {1, 0} };
        pts = get_convex_hull(pts) | index_into(pts) | to_vector;
        assert(pts == std::vector<Point<int>>({ {0, 0}, {2, 0}, {2, 2}, {0, 2} }));
    }
    // elements are references, so they can be modified
    {
        std::vector<int> a{10, 20, 30, 40};
        std::vector<int> id{3, 1};
        for (int &x : id | index_into(a)) x = -x;
        assert(a == std::vector<int>({10, -20, 30, -40}));
        static_assert(std::same_as<std::ranges::range_reference_t<decltype(id | index_into(a))>, int &>);
    }
    // const ranges, other index types and containers
    {
        const std::array<std::string, 3> s{"a", "b", "c"};
        std::vector<long long> id{2, 0, 2};
        auto v = id | index_into(s) | to_vector;
        static_assert(std::same_as<decltype(v), std::vector<std::string>>);
        assert(v == std::vector<std::string>({"c", "a", "c"}));
        static_assert(std::same_as<std::ranges::range_reference_t<decltype(id | index_into(s))>, const std::string &>);
    }
    // temporaries are rejected, since the view would dangle
    static_assert(IndexIntoAccepts<std::vector<int> &>);
    static_assert(!IndexIntoAccepts<std::vector<int>>);
    // composes with other views
    {
        std::vector<int> a{5, 6, 7, 8};
        auto v = std::views::iota(0, 4) | std::views::reverse | index_into(a) | to_vector;
        assert(v == std::vector<int>({8, 7, 6, 5}));
    }
}
