#pragma once

#include "utils.hpp"
#include "Point.hpp"
#include "Line.hpp"
#include "PolarAngle.hpp"

// l1 and l2 shouldn't be parallel
template<typename F = void, GeoLine L0, GeoLine L1, GeoLine L2>
bool line_contain(const L0 &l0, const L1 &l1, const L2 &l2, bool strict = true) {
    return intersection_side<F>(l1, l2, l0) >= int(strict);
}

// assumes the intersection is not empty
template<typename T, Bound C>
bool half_plane_unbounded(const std::vector<Line<T, C>> &arr) {
    if (arr.empty()) return true;
    std::vector<decltype(arr[0].direction())> d;
    for (auto &l : arr) d.emplace_back(l.direction());
    std::ranges::sort(d, [](const auto &a, const auto &b) { return polar_compare(a, b); });
    for (int i = 0; i < std::ssize(d); i++) {
        auto &a = d[i], &b = d[(i + 1) % std::ssize(d)];
        int s = sgn(cross(a, b));
        if (s < 0 || (s == 0 && sgn(dot(a, b)) < 0)) return true;
    }
    // a single direction
    return same_direction(d[0], d.back());
}

// arr shouldn't be empty; the result must be bounded (add a bounding box), and C must include it
template<typename T, Bound C>
std::vector<Line<T, C>> half_plane_intersection(std::vector<Line<T, C>> arr, bool need_sort = true) {
    using Ln = Line<T, C>;
    if (need_sort) {
        std::ranges::sort(arr, [&](const Ln &a, const Ln &b) {
            if (!same_direction(a, b)) return polar_compare(a.direction(), b.direction());
            return side(b.b, a) < 0;
        });
    }
    std::deque<Ln> dq(1, arr[0]);
    auto pop_back = [&](int t, const Ln &p) {
        while (std::ssize(dq) >= t && !line_contain(p, dq.end()[-2], dq.back()))
            dq.pop_back();
    };
    auto pop_front = [&](int t, const Ln &p) {
        while (std::ssize(dq) >= t && !line_contain(p, dq[0], dq[1]))
            dq.pop_front();
    };
    for (auto &p : arr)
        if (!same_direction(dq.back(), p))
            pop_back(2, p), pop_front(2, p), dq.emplace_back(p);
    pop_back(3, dq[0]), pop_front(3, dq.back());
    return std::vector<Ln>(dq.begin(), dq.end());
}
