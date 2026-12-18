#pragma once

#include "utils.hpp"
#include "Point.hpp"
#include "Line.hpp"
#include "PolarAngle.hpp"
#include "HalfPlaneIntersection.hpp"

// l1 and l2 shouldn't be parallel; every line is moved outward by the same symbolic eps
template<typename F = void, GeoLine L1, GeoLine L2, GeoLine L3>
int intersection_side_relaxed(const L1 &x, const L2 &y, const L3 &z) {
    if (int s = intersection_side<F>(x, y, z)) return s;
    auto [l1, l2, l] = as_common<F>(x, y, z);
    // the side is (N + B eps) / cross(u1, u2); B is a sum of three crosses of directions, 24C^2
    constexpr double C = decltype(l)::bound;
    using W = Fit<typename decltype(l)::value_type, 24 * C * C>;
    auto u = l.direction(), u1 = l1.direction(), u2 = l2.direction();
    W b = W(cross(u, u1)) + W(cross(u1, u2)) + W(cross(u2, u));
    return sgn(b) * sgn(cross(u1, u2));
}

enum class HalfPlaneShape { empty, point, segment, ray, line, polygon, unbounded };

template<typename T, Bound C>
std::pair<HalfPlaneShape, std::vector<Line<T, C>>> closed_half_plane_intersection(std::vector<Line<T, C>> arr) {
    using Ln = Line<T, C>;
    using enum HalfPlaneShape;
    // the lines moved outward by eps have an open intersection iff the closed one is nonempty
    auto contain = [](const Ln &p, const Ln &l1, const Ln &l2) { return intersection_side_relaxed(l1, l2, p) > 0; };
    if (half_plane_sort_from_gap(arr)) {
        if (arr.empty() || !parallel(arr[0], arr.back()) || same_direction(arr[0], arr.back()))
            return {unbounded, half_plane_intersection_unbounded(arr)};
        // a gap of exactly pi: the other lines hold far along arr.back(), so the strip decides
        int w = 1;
        for (auto &l : arr)
            if (same_direction(l, arr.back())) w = std::min(w, side(arr[0].a, l));
        if (w < 0) return {empty, {}};
        if (w > 0) return {unbounded, half_plane_intersection_unbounded(arr)};
        std::vector<Ln> h;
        for (auto &p : arr)
            if (h.empty() || !same_direction(h.back(), p)) {
                while (std::ssize(h) >= 2 && !contain(p, h.end()[-2], h.back())) h.pop_back();
                h.emplace_back(p);
            }
        if (std::ssize(h) == 2) return {line, {h[1]}};
        return {ray, {h.back(), h.end()[-2]}};
    }
    if (auto h = half_plane_intersection(arr, false); std::ssize(h) >= 3) return {polygon, h};

    std::deque<Ln> dq(1, arr[0]);
    auto pop_back = [&](int t, const Ln &p) {
        while (std::ssize(dq) >= t && !contain(p, dq.end()[-2], dq.back())) dq.pop_back();
    };
    auto pop_front = [&](int t, const Ln &p) {
        while (std::ssize(dq) >= t && !contain(p, dq[0], dq[1])) dq.pop_front();
    };
    for (auto &p : arr)
        if (!same_direction(dq.back(), p))
            pop_back(2, p), pop_front(2, p), dq.emplace_back(p);
    pop_back(3, dq[0]), pop_front(3, dq.back());
    std::vector<Ln> h(dq.begin(), dq.end());
    int k = std::ssize(h);
    if (k < 3) return {empty, {}};
    // as eps -> 0 the relaxed polygon shrinks to the intersection, so every line of h touches it
    if (std::ranges::all_of(h, [&](const Ln &l) { return intersection_side(h[0], h[1], l) == 0; }))
        return {point, {h[0], h[1]}};
    // a segment: two opposite lines of h on it, and between them the lines through each end
    auto less = [](const auto &u, const auto &v) { return !same_direction(u, v) && polar_compare(u, v); };
    for (int i = 0; i < k; i++) {
        auto d = -h[i].direction();
        int j = std::ranges::lower_bound(h, d, less, &Ln::direction) - h.begin();
        if (j < k && same_direction(h[j].direction(), d) && side(h[j].a, h[i]) == 0)
            return {segment, {h[i], h[(i + 1) % k], h[(j + 1) % k]}};
    }
    assert(false);
    return {};
}
