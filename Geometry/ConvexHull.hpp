#pragma once

#include "Point.hpp"

template<typename T, T eps = default_eps<T>, typename MulT = T>
std::vector<int> get_convex_hull(const std::vector<Point<T, eps, MulT>> &pts, bool sort_and_unique = true) {
    std::vector<int> id(std::ssize(pts));
    std::iota(id.begin(), id.end(), 0);
    if (sort_and_unique) {
        std::ranges::sort(id, [&](int x, int y) { return pts[x] < pts[y]; });
        id.erase(std::ranges::unique(id, [&](int x, int y) { return pts[x] == pts[y]; }).begin(), id.end());
    }
    if (std::ssize(id) <= 1) return id;
    std::vector<int> hull;
    for (int tt = 0; tt < 2; tt++) {
        int sz = std::ssize(hull);
        for (int j : id) {
            while (std::ssize(hull) - sz >= 2 && ori(pts[hull.end()[-2]], pts[hull.back()], pts[j]) <= 0)
                hull.pop_back();
            hull.push_back(j);
        }
        hull.pop_back();
        std::ranges::reverse(id);
    }
    return hull;
}

template<typename T, T eps = default_eps<T>, typename MulT = T>
std::vector<int> get_convex_hull_nonstrict(const std::vector<Point<T, eps, MulT>> &pts, bool sort_and_unique = true) {
    std::vector<int> id(std::ssize(pts));
    std::iota(id.begin(), id.end(), 0);
    if (sort_and_unique) {
        std::ranges::sort(id, [&](int x, int y) { return pts[x] < pts[y]; });
        id.erase(std::ranges::unique(id, [&](int x, int y) { return pts[x] == pts[y]; }).begin(), id.end());
    }
    if (std::ssize(id) <= 1) return id;
    std::vector<int> hull;
    for (int tt = 0; tt < 2; tt++) {
        int sz = std::ssize(hull);
        for (int j : id) {
            while (std::ssize(hull) - sz >= 2 && ori(pts[hull.end()[-2]], pts[hull.back()], pts[j]) < 0)
                hull.pop_back();
            hull.push_back(j);
        }
        hull.pop_back();
        std::ranges::reverse(id);
    }
    return hull;
}
