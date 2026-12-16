#pragma once

#include "utils.hpp"
#include "Point.hpp"
#include "Line.hpp"

// twice the signed area, positive if counterclockwise
// at most 8C^2 for a simple polygon; integers are summed modulo 2^k, since partial sums may exceed it
template<typename T, Bound C>
auto twice_area(const std::vector<Point<T, C>> &poly) {
    using W = Fit<T, 8 * C.v * C.v>;
    auto sum = [&]<typename S>(S res) {
        int n = std::ssize(poly);
        for (int i = 0; i < n; i++) res += S(cross(poly[i], poly[(i + 1) % n]));
        return W(res);
    };
    if constexpr (ExactInt<T>) return sum(std::make_unsigned_t<W>(0));
    else return sum(W(0));
}

// -1: inside, 0: on the boundary, 1: outside; the polygon may be in either order
template<GeoPoint P, typename T, Bound C>
int point_to_polygon(const P &p, const std::vector<Point<T, C>> &poly) {
    int n = std::ssize(poly);
    bool in = false;
    for (int i = 0; i < n; i++) {
        Point<T, C> u = poly[i], v = poly[(i + 1) % n];
        if (point_on_seg(p, Line<T, C>(u, v))) return 0;
        if (sgn(u.y, v.y) < 0) std::swap(u, v);
        // whether the edge crosses the ray from p to the right; (v.y, u.y] counts each vertex once
        if (sgn(v.y, p.y) < 0 && sgn(p.y, u.y) <= 0 && ori(p, u, v) > 0) in = !in;
    }
    return in ? -1 : 1;
}

// whether the ray from poly[i] towards p starts inside the polygon (counterclockwise, may be
// non-convex); strict: the rays along the two edges at poly[i] don't count; p != poly[i]
template<typename T, Bound C, GeoPoint P>
bool vertex_ray_inside(const std::vector<Point<T, C>> &poly, int i, const P &p, bool strict) {
    int n = std::ssize(poly);
    return between_angle(poly[i], poly[(i + 1) % n], poly[(i + n - 1) % n], p, strict);
}

// polygons must be counterclockwise, and may be non-convex
template<typename F = void, typename T, Bound C>
auto polygon_union_area(const std::vector<std::vector<Point<T, C>>> &polys) {
    using R = FloatOr<F, T>;
    R res = 0;
    for (auto &p : polys) {
        for (int i = 0; i < std::ssize(p); i++) {
            auto a = p[i], b = p[(i + 1) % std::ssize(p)];
            // parts of edge ab not covered by other polygons, as parameters in [0, 1]
            std::vector<std::pair<R, int>> segs{ {0, 0}, {1, 0} };
            for (auto &q : polys) {
                if (&p == &q) continue;
                for (int j = 0; j < std::ssize(q); j++) {
                    auto c = q[j], d = q[(j + 1) % std::ssize(q)];
                    int sc = ori(a, b, c), sd = ori(a, b, d);
                    if (sc != sd && std::min(sc, sd) < 0) {
                        R sa(cross(c, d, a)), sb(cross(c, d, b));
                        segs.emplace_back(sa / (sa - sb), sgn(sc - sd));
                    }
                    // overlapping edges in the same direction count for one of the polygons only
                    if (sc == 0 && sd == 0 && &q < &p && sgn(dot(b - a, d - c)) > 0) {
                        auto u = c - a, v = d - a, w = b - a;
                        R uw = sgn(w.x) ? R(u.x) / R(w.x) : R(u.y) / R(w.y);
                        R vw = sgn(w.x) ? R(v.x) / R(w.x) : R(v.y) / R(w.y);
                        segs.emplace_back(uw, 1);
                        segs.emplace_back(vw, -1);
                    }
                }
            }
            std::ranges::sort(segs);
            for (auto &s : segs) s.first = std::clamp(s.first, R(0), R(1));
            R sum = 0;
            int cnt = segs[0].second;
            for (int k = 1; k < std::ssize(segs); k++) {
                if (!cnt) sum += segs[k].first - segs[k - 1].first;
                cnt += segs[k].second;
            }
            res += R(cross(a, b)) * sum;
        }
    }
    return res / 2;
}
