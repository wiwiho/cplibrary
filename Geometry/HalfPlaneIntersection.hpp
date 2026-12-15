#pragma once

#include "utils.hpp"
#include "Point.hpp"
#include "Line.hpp"
#include "PolarAngle.hpp"

// whether the intersection of l1 and l2 is on the left of l0
// l1 and l2 shouldn't be parallel
template<typename F = void, GeoLine L0, GeoLine L1, GeoLine L2>
bool line_contain(const L0 &l0, const L1 &l1, const L2 &l2, bool strict = true) {
    return intersection_side<F>(l1, l2, l0) >= int(strict);
}

// half-planes are on the left of the lines, arr shouldn't be empty
// the result must be bounded (add a bounding box if needed), otherwise the output may be wrong
// fewer than 3 lines in the output means the intersection is empty or has zero area
// the bound C must include the bounding box, and 64C^4 must fit in __int128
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
