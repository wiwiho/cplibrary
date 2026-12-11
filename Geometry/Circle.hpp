#pragma once

#include "utils.hpp"
#include "Point.hpp"
#include "Line.hpp"

// C: |o.x|, |o.y|, r <= C
template<typename T, Bound C = default_bound<T>>
struct Circle {
    using Pt = Point<T, C>;
    using Ln = Line<T, C>;
    using value_type = T;
    static constexpr double bound = C.v;
    // holds squared distances between points of bound C
    using Sq = Fit<T, 8 * bound * bound>;

    Pt o;
    T r;

    Circle(): o(), r(0) {}
    Circle(const Pt &_o, T _r): o(_o), r(_r) {}

    template<typename U, Bound D>
    explicit(geometry_range_check ? !(D.v <= C.v) : std::floating_point<U> && !std::floating_point<T>)
    Circle(const Circle<U, D> &c): o(c.o), r(static_cast<T>(c.r)) {}

    friend bool operator==(const Circle &c1, const Circle &c2) {
        return c1.o == c2.o && sgn(c1.r, c2.r) == 0;
    }

    friend std::ostream &operator<<(std::ostream &o, const Circle &c) {
        return o << '(' << c.o << ',' << c.r << ')';
    }

    // 4: separated, 3: externally tangent, 2: intersecting, 1: internally tangent, 0: one contains the other
    // circles shouldn't be identical
    friend int count_common_tangents(const Circle &c1, const Circle &c2) {
        Sq d2 = dist2(c1.o, c2.o), s = Sq(c1.r) + c2.r, t = Sq(c1.r) - c2.r;
        int sum = sgn(d2, s * s);
        if (sum > 0) return 4;
        if (sum == 0) return 3;
        int diff = sgn(d2, t * t);
        if (diff > 0) return 2;
        if (diff == 0) return 1;
        return 0;
    }

    // c1 in c2, non-strict
    friend bool circle_in_circle(const Circle &c1, const Circle &c2) {
        if (sgn(c1.r, c2.r) > 0) return false;
        if (sgn(c1.r, c2.r) == 0) return c1.o == c2.o;
        return count_common_tangents(c1, c2) == 0;
    }

    // -1: inside, 0: on, 1: outside
    friend int point_to_circle(const Pt &p, const Circle &c) {
        return sgn(dist2(c.o, p), Sq(c.r) * c.r);
    }

    // ordered from l.a to l.b, duplicated if tangent
    template<typename F = DefaultFloat<T>>
    friend std::vector<Point<F>> circle_line_intersection(const Circle &c, const Ln &l) {
        auto p = projection<F>(c.o, l);
        F h = F(c.r) * F(c.r) - dist2(p - Point<F>(c.o));
        if (sgn(h) < 0) return {};
        auto q = normal<F>(l.direction()) * std::sqrt(std::max(h, F(0)));
        return {p - q, p + q};
    }

    // whether the segment intersects the boundary of the circle, exact
    friend bool seg_circle_intersect(const Ln &l, const Circle &c) {
        if (std::max(point_to_circle(l.a, c), point_to_circle(l.b, c)) < 0) return false;
        auto d = point_to_seg_dist2(c.o, l);
        if constexpr (ExactInt<T>) {
            using R = Ratio<T, bound * bound, 1.0>;
            return d <= R(typename R::Num(c.r) * c.r);
        } else {
            return sgn(d, c.r * c.r) <= 0;
        }
    }

    // circles shouldn't be identical
    // first on the right of c1.o -> c2.o, second on the left, duplicated if tangent
    template<typename F = DefaultFloat<T>>
    friend std::vector<Point<F>> circle_intersection(const Circle &c1, const Circle &c2) {
        int type = count_common_tangents(c1, c2);
        if (type == 0 || type == 4) return {};
        F r1(c1.r), r2(c2.r);
        F d = std::clamp(dist<F>(c1.o, c2.o), std::abs(r1 - r2), r1 + r2);
        F y = (r1 * r1 + d * d - r2 * r2) / (2 * d);
        F x = std::sqrt(std::max(r1 * r1 - y * y, F(0)));
        auto dir = normal<F>(c2.o - c1.o);
        auto q1 = Point<F>(c1.o) + dir * y, q2 = rotate90(dir) * x;
        return {q1 - q2, q1 + q2};
    }

    // tangent points, first on the right of c.o -> p, second on the left
    // no tangent if p is on or inside the circle
    template<typename F = DefaultFloat<T>>
    friend std::vector<Point<F>> point_circle_tangent(const Pt &p, const Circle &c) {
        Sq x = dist2(p, c.o), d = x - Sq(c.r) * c.r;
        if (sgn(d) <= 0) return {};
        Point<F> v(p - c.o);
        auto q1 = Point<F>(c.o) + v * (F(c.r) * F(c.r) / F(x));
        auto q2 = rotate90(v) * (F(c.r) * std::sqrt(F(d)) / F(x));
        return {q1 - q2, q1 + q2};
    }

    // circles shouldn't be identical
    // each line goes from c1 to c2, tangent lines touching at one point are not returned
    template<typename F = DefaultFloat<T>>
    friend std::vector<Line<F>> external_tangent(const Circle &c1, const Circle &c2) {
        Circle<F> d1(c1), d2(c2);
        std::vector<Line<F>> res;
        if (sgn(c1.r, c2.r) == 0) {
            auto dr = rotate90(normal(d2.o - d1.o)) * d1.r;
            res.emplace_back(d1.o + dr, d2.o + dr);
            res.emplace_back(d1.o - dr, d2.o - dr);
        } else {
            auto p = (d2.o * d1.r - d1.o * d2.r) / (d1.r - d2.r);
            auto ps = point_circle_tangent(p, d1), qs = point_circle_tangent(p, d2);
            for (int i = 0; i < std::ssize(ps) && i < std::ssize(qs); i++)
                res.emplace_back(ps[i], qs[i]);
        }
        return res;
    }
    // each line goes from c1 to c2, tangent lines touching at one point are not returned
    template<typename F = DefaultFloat<T>>
    friend std::vector<Line<F>> internal_tangent(const Circle &c1, const Circle &c2) {
        Circle<F> d1(c1), d2(c2);
        std::vector<Line<F>> res;
        auto p = (d1.o * d2.r + d2.o * d1.r) / (d1.r + d2.r);
        auto ps = point_circle_tangent(p, d1), qs = point_circle_tangent(p, d2);
        for (int i = 0; i < std::ssize(ps) && i < std::ssize(qs); i++)
            res.emplace_back(ps[i], qs[i]);
        return res;
    }

    // signed area of the intersection of triangle (c.o, a, b) and the circle
    template<typename F = DefaultFloat<T>>
    friend F triangle_circle_intersection_area(const Circle &c, const Pt &a, const Pt &b) {
        using P = Point<F>;
        if (a == b) return 0;
        auto angle = [](const P &u, const P &v) { return std::atan2(cross(u, v), dot(u, v)); };
        F r(c.r);
        P p1(a - c.o), p2(b - c.o);
        auto v = circle_line_intersection(Circle<F>(P(), r), Line<F>(p1, p2));
        if (v.empty()) return r * r * angle(p1, p2) / 2;
        bool b1 = sgn(dist2(p1), r * r) > 0, b2 = sgn(dist2(p2), r * r) > 0;
        if (b1 && b2) {
            if (sgn(dot(v[0], p1, p2)) <= 0 && sgn(dot(v[1], p1, p2)) <= 0)
                return (r * r * (angle(p1, v[0]) + angle(v[1], p2)) + cross(v[0], v[1])) / 2;
            return r * r * angle(p1, p2) / 2;
        }
        if (b1) return (r * r * angle(p1, v[0]) + cross(v[0], p2)) / 2;
        if (b2) return (cross(p1, v[1]) + r * r * angle(v[1], p2)) / 2;
        return cross(p1, p2) / 2;
    }

    // signed area of the intersection of the polygon and the circle, positive if counterclockwise
    template<typename F = DefaultFloat<T>>
    friend F polygon_circle_intersection_area(const std::vector<Pt> &poly, const Circle &c) {
        F res = 0;
        for (int i = 0; i < std::ssize(poly); i++)
            res += triangle_circle_intersection_area<F>(c, poly[i], poly[(i + 1) % std::ssize(poly)]);
        return res;
    }

    template<typename F = DefaultFloat<T>>
    friend F circle_intersection_area(const Circle &c1, const Circle &c2) {
        int type = count_common_tangents(c1, c2);
        if (type >= 3) return 0;
        if (type <= 1) {
            F r(std::min(c1.r, c2.r));
            return r * r * std::numbers::pi_v<F>;
        }
        F d = dist<F>(c1.o, c2.o);
        // area of the part of circle r2 cut by the common chord
        auto segment = [&](F r1, F r2) {
            F alpha = std::acos(std::clamp((r2 * r2 + d * d - r1 * r1) / (2 * r2 * d), F(-1), F(1)));
            return r2 * r2 * (alpha - std::sin(alpha) * std::cos(alpha));
        };
        return segment(F(c1.r), F(c2.r)) + segment(F(c2.r), F(c1.r));
    }
};

template<typename PointType>
struct CircleType;
template<typename T, Bound C>
struct CircleType<Point<T, C>> {
    using type = Circle<T, C>;
};
