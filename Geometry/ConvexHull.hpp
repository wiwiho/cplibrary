#pragma once

#include "Point.hpp"

template<typename T, T eps = default_eps<T>, typename MulT = T>
vector<int> get_convex_hull(const vector<Point<T, eps, MulT>> &pts, bool sort_and_unique = true) {
    vector<int> id(ssize(pts));
    iota(id.begin(), id.end(), 0);
    if (sort_and_unique) {
        ranges::sort(id, [&](int x, int y) { return pts[x] < pts[y]; });
        id.erase(ranges::unique(id, [&](int x, int y) { return pts[x] == pts[y]; }).begin(), id.end());
    }
    if (ssize(id) <= 1) return id;
    vector<int> hull;
    for (int tt = 0; tt < 2; tt++) {
        int sz = ssize(hull);
        for (int j : id) {
            while (ssize(hull) - sz >= 2 && ori(pts[hull.end()[-2]], pts[hull.back()], pts[j]) <= 0)
                hull.pop_back();
            hull.push_back(j);
        }
        hull.pop_back();
        ranges::reverse(id);
    }
    return hull;
}

template<typename T, T eps = default_eps<T>, typename MulT = T>
vector<int> get_convex_hull_nonstrict(const vector<Point<T, eps, MulT>> &pts, bool sort_and_unique = true) {
    vector<int> id(ssize(pts));
    iota(id.begin(), id.end(), 0);
    if (sort_and_unique) {
        ranges::sort(id, [&](int x, int y) { return pts[x] < pts[y]; });
        id.erase(ranges::unique(id, [&](int x, int y) { return pts[x] == pts[y]; }).begin(), id.end());
    }
    if (ssize(id) <= 1) return id;
    vector<int> hull;
    for (int tt = 0; tt < 2; tt++) {
        int sz = ssize(hull);
        for (int j : id) {
            while (ssize(hull) - sz >= 2 && ori(pts[hull.end()[-2]], pts[hull.back()], pts[j]) < 0)
                hull.pop_back();
            hull.push_back(j);
        }
        hull.pop_back();
        ranges::reverse(id);
    }
    return hull;
}
