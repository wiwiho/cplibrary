#pragma once

#include "utils.hpp"
#include "Point.hpp"
#include "Line.hpp"
#include "PolarAngle.hpp"

template<typename Ln>
using HalfPlaneMulT = std::conditional_t<std::integral<typename Ln::value_type>, WideInt<typename Ln::mul_type>, typename Ln::mul_type>;

// whether the intersection of l1 and l2 is on the left of l0
// l1 and l2 shouldn't be parallel
template<typename Ln, typename MulT = HalfPlaneMulT<Ln>>
bool line_contain(const Ln &l0, const Ln &l1, const Ln &l2, bool strict = true) {
    auto area_pair = [&](const Ln &a, const Ln &b) {
        return std::pair(cross(a.direction(), b.a - a.a), cross(a.direction(), b.b - a.a));
    };
    auto [a02x, a02y] = area_pair(l0, l2);
    auto [a12x, a12y] = area_pair(l1, l2);
    if (Ln::Pt::cmp(a12x, a12y) < 0) a12x *= -1, a12y *= -1;
    return Ln::Pt::cmp(MulT(a02y) * MulT(a12x), MulT(a02x) * MulT(a12y)) >= int(strict);
}

// half-planes are on the left of the lines, arr shouldn't be empty
// the result must be bounded (add a bounding box if needed), otherwise the output may be wrong
// fewer than 3 lines in the output means the intersection is empty or has zero area
// MulT should hold the product of two cross products, i.e. O(C^4) where C includes the bounding box
template<typename Ln, typename MulT = HalfPlaneMulT<Ln>>
std::vector<Ln> half_plane_intersection(std::vector<Ln> arr) {
    std::ranges::sort(arr, [&](const Ln &a, const Ln &b) {
        if (!same_direction(a, b)) return polar_compare(a.direction(), b.direction());
        return side(b.b, a) < 0;
    });
    std::deque<Ln> dq(1, arr[0]);
    auto pop_back = [&](int t, const Ln &p) {
        while (std::ssize(dq) >= t && !line_contain<Ln, MulT>(p, dq.end()[-2], dq.back()))
            dq.pop_back();
    };
    auto pop_front = [&](int t, const Ln &p) {
        while (std::ssize(dq) >= t && !line_contain<Ln, MulT>(p, dq[0], dq[1]))
            dq.pop_front();
    };
    for (auto &p : arr)
        if (!same_direction(dq.back(), p))
            pop_back(2, p), pop_front(2, p), dq.push_back(p);
    pop_back(3, dq[0]), pop_front(3, dq.back());
    return std::vector<Ln>(dq.begin(), dq.end());
}
