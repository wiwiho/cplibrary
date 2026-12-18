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

template<typename T, Bound C>
void half_plane_sort(std::vector<Line<T, C>> &arr) {
    std::ranges::sort(arr, [](const auto &a, const auto &b) {
        if (!same_direction(a, b)) return polar_compare(a.direction(), b.direction());
        return side(b.b, a) < 0;
    });
}

// sorts arr, then rotates it to start right after a gap of at least pi between directions
template<typename T, Bound C>
bool half_plane_sort_from_gap(std::vector<Line<T, C>> &arr) {
    half_plane_sort(arr);
    int n = std::ssize(arr);
    if (n == 0 || same_direction(arr[0], arr.back())) return true;
    for (int i = 0; i < n; i++) {
        auto a = arr[i].direction(), b = arr[(i + 1) % n].direction();
        if (int s = sgn(cross(a, b)); s < 0 || (s == 0 && sgn(dot(a, b)) < 0)) {
            std::ranges::rotate(arr, arr.begin() + (i + 1) % n);
            return true;
        }
    }
    return false;
}

// an intersection without interior (empty, a ray, a line) counts as bounded
template<typename T, Bound C>
bool half_plane_unbounded(std::vector<Line<T, C>> arr) {
    if (!half_plane_sort_from_gap(arr)) return false;
    if (arr.empty() || !parallel(arr[0], arr.back()) || same_direction(arr[0], arr.back())) return true;
    // a gap of exactly pi: the other lines hold far along arr.back(), so only the strip matters
    return std::ranges::none_of(arr, [&](const auto &l) {
        return same_direction(l, arr.back()) && side(arr[0].a, l) <= 0;
    });
}

// arr shouldn't be empty; the result must be bounded (add a bounding box), and C must include it
template<typename T, Bound C>
std::vector<Line<T, C>> half_plane_intersection(std::vector<Line<T, C>> arr, bool need_sort = true) {
    using Ln = Line<T, C>;
    if (need_sort) half_plane_sort(arr);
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

// half_plane_unbounded(arr) must hold
template<typename T, Bound C>
std::vector<Line<T, C>> half_plane_intersection_unbounded(std::vector<Line<T, C>> arr) {
    half_plane_sort_from_gap(arr);
    std::vector<Line<T, C>> h;
    // the first and the last line are never popped, so only the back changes
    for (auto &p : arr)
        if (h.empty() || !same_direction(h.back(), p)) {
            while (std::ssize(h) >= 2 && !line_contain(p, h.end()[-2], h.back())) h.pop_back();
            h.emplace_back(p);
        }
    return h;
}
