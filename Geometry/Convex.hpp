#pragma once

#include "utils.hpp"
#include "Point.hpp"
#include "Line.hpp"
#include "Misc/CyclicBitonicSearch.hpp"

// Convex polygons are counterclockwise without collinear points, as get_convex_hull returns them.

// poly must not be empty
template<GeoPoint P, typename T, Bound C>
int point_to_convex(const P &p, const std::vector<Point<T, C>> &poly) {
    using L = Line<T, C>;
    int n = std::ssize(poly);
    if (n < 3) return point_on_seg(p, L(poly[0], poly.back())) ? 0 : 1;
    if (ori(poly[0], poly[1], p) <= 0) return point_on_seg(p, L(poly[0], poly[1])) ? 0 : 1;
    if (ori(poly[0], poly.back(), p) >= 0) return point_on_seg(p, L(poly[0], poly.back())) ? 0 : 1;
    // the last l with p on the left of poly[0] -> poly[l]
    int l = 1, r = n - 2;
    while (l < r) {
        int m = (l + r + 1) / 2;
        if (ori(poly[0], poly[m], p) >= 0) l = m;
        else r = m - 1;
    }
    return -ori(poly[l], poly[l + 1], p);
}

template<typename T, Bound C, GeoPoint P>
int convex_extreme(const std::vector<Point<T, C>> &poly, const P &dir) {
    return cyclic_bitonic_search(std::ssize(poly), [&](int a, int b) {
        return sgn(dot(dir, poly[a]), dot(dir, poly[b])) > 0;
    });
}

// p must be strictly outside
template<GeoPoint P, typename T, Bound C>
std::pair<int, int> convex_tangents(const P &p, const std::vector<Point<T, C>> &poly) {
    auto find = [&](int s) {
        return cyclic_bitonic_search(std::ssize(poly), [&](int a, int b) { return ori(p, poly[a], poly[b]) == s; });
    };
    return {find(1), find(-1)};
}

template<GeoLine L, typename T, Bound C>
std::pair<int, int> line_convex_intersection(const L &l, const std::vector<Point<T, C>> &poly) {
    int n = std::ssize(poly);
    auto d = l.direction();
    auto pos = [&](int i) { return -side(poly[i], l); };
    int a = convex_extreme(poly, rotate270(d)), b = convex_extreme(poly, rotate90(d));
    if (pos(a) < 0 || pos(b) > 0) return {-1, -1};
    // the last vertex on the side of lo, walking from lo to hi, or the next one if it is on l
    auto find = [&](int lo, int hi) {
        int t = lo;
        while ((lo + 1) % n != hi) {
            int m = (lo + hi + (lo < hi ? 0 : n)) / 2 % n;
            (pos(m) == pos(t) ? lo : hi) = m;
        }
        return (lo + !pos(hi)) % n;
    };
    std::pair<int, int> res{find(b, a), find(a, b)};
    if (res.first == res.second) return {res.first, -1};
    if (!pos(res.first) && !pos(res.second)) {
        switch ((res.first - res.second + n + 1) % n) {
            case 0: return {res.first, res.first};
            case 2: return {res.second, res.second};
        }
    }
    return res;
}

// a and b must start from their smallest points
template<typename T1, Bound C1, typename T2, Bound C2>
auto minkowski_sum(const std::vector<Point<T1, C1>> &a, const std::vector<Point<T2, C2>> &b) {
    int n = std::ssize(a), m = std::ssize(b);
    std::vector<decltype(a[0] + b[0])> res;
    for (int i = 0, j = 0; i < n || j < m;) {
        res.emplace_back(a[i % n] + b[j % m]);
        int s = sgn(cross(a[(i + 1) % n] - a[i % n], b[(j + 1) % m] - b[j % m]));
        if (i < n && s >= 0) i++;
        if (j < m && s <= 0) j++;
    }
    return res;
}
