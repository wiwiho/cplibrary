#pragma once

#include "Point.hpp"

// indices of the hull counterclockwise from the smallest point
// strict: drop points in the middle of hull edges
template<typename T, Bound C>
std::vector<int> get_convex_hull(const std::vector<Point<T, C>> &pts, bool strict = true, bool sort_and_unique = true) {
    std::vector<int> id(std::ssize(pts));
    std::iota(id.begin(), id.end(), 0);
    if (sort_and_unique) {
        std::ranges::sort(id, [&](int x, int y) { return pts[x] < pts[y]; });
        id.erase(std::ranges::unique(id, [&](int x, int y) { return pts[x] == pts[y]; }).begin(), id.end());
    }
    if (std::ssize(id) <= 1) return id;
    // otherwise the way back would visit the middle points again
    if (!strict && std::ranges::all_of(id, [&](int j) { return ori(pts[id[0]], pts[id.back()], pts[j]) == 0; }))
        return id;
    std::vector<int> hull;
    for (int tt = 0; tt < 2; tt++) {
        int sz = std::ssize(hull);
        for (int j : id) {
            while (std::ssize(hull) - sz >= 2 && ori(pts[hull.end()[-2]], pts[hull.back()], pts[j]) < int(strict))
                hull.pop_back();
            hull.emplace_back(j);
        }
        hull.pop_back();
        std::ranges::reverse(id);
    }
    return hull;
}
