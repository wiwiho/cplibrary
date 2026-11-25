#pragma once

#include "utils.hpp"
#include "Point.hpp"
#include "Line.hpp"

template<typename T, T eps = default_eps<T>, typename MulT = T>
struct Circle {
    using Pt = Point<T, eps, MulT>;
    using Ln = Line<T, eps, MulT>;
    using value_type = T;
    using mul_type = MulT;
    static constexpr T eps_val = eps;

    Pt o;
    T r;

    Circle(): o(), r(0) {}
    Circle(const Pt &_o, T _r): o(_o), r(_r) {}

    template<typename U, U _eps, typename _MulT>
    Circle(const Circle<U, _eps, _MulT> &other): o(other.o), r(static_cast<T>(other.r)) {}

    friend bool operator==(const Circle &x, const Circle &y) = default;

    friend std::ostream &operator<<(std::ostream &o, const Circle &c) {
        return o << '(' << c.o << ',' << c.r << ')';
    }

    // 4: separated, 3: externally tangent, 2: intersecting, 1: internally tangent, 0: one contains the other
    // circles shouldn't be identical
    friend int count_common_tangents(const Circle &c1, const Circle &c2) {
        MulT d2 = dist2(c1.o, c2.o);
        int sum = Pt::cmp(d2, MulT(c1.r + c2.r) * MulT(c1.r + c2.r));
        if (sum > 0) return 4;
        if (sum == 0) return 3;
        int diff = Pt::cmp(d2, MulT(c1.r - c2.r) * MulT(c1.r - c2.r));
        if (diff > 0) return 2;
        if (diff == 0) return 1;
        return 0;
    }

    // c1 in c2, non-strict
    friend bool circle_in_circle(const Circle &c1, const Circle &c2) {
        if (Pt::cmp(c1.r, c2.r) > 0) return false;
        if (Pt::cmp(c1.r, c2.r) == 0) return c1.o == c2.o;
        return count_common_tangents(c1, c2) == 0;
    }

    // -1: inside, 0: on, 1: outside
    friend int point_to_circle(const Pt &p, const Circle &c) {
        return Pt::cmp(dist2(c.o, p), MulT(c.r) * MulT(c.r));
    }

    // ordered from l.a to l.b, duplicated if tangent
    template<typename Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret, T, eps>, typename _MulT = Ret>
    friend std::vector<Point<Ret, _eps, _MulT>> circle_line_intersection(const Circle &c, const Ln &l) {
        using RetP = Point<Ret, _eps, _MulT>;
        auto p = projection<Ret, _eps, _MulT>(c.o, l);
        Ret h = Ret(c.r) * Ret(c.r) - Ret(dist2(p - RetP(c.o)));
        if (RetP::sign(h) < 0) return {};
        auto q = normal<Ret, _eps, _MulT>(l.direction()) * std::sqrt(std::max(h, Ret(0)));
        return {p - q, p + q};
    }

    // whether the segment intersects the boundary of the circle
    template<typename Ret = DefaultRational<T, MulT>>
    friend bool seg_circle_intersect(const Ln &l, const Circle &c) {
        using RetP = Point<Ret, eps_for<Ret, T, eps>>;
        Ret r(c.r);
        return std::max(point_to_circle(l.a, c), point_to_circle(l.b, c)) >= 0 &&
               RetP::cmp(point_to_seg_dist2<Ret>(c.o, l), r * r) <= 0;
    }

    // circles shouldn't be identical
    // first on the right of c1.o -> c2.o, second on the left, duplicated if tangent
    template<typename Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret, T, eps>, typename _MulT = Ret>
    friend std::vector<Point<Ret, _eps, _MulT>> circle_intersection(const Circle &c1, const Circle &c2) {
        using RetP = Point<Ret, _eps, _MulT>;
        int type = count_common_tangents(c1, c2);
        if (type == 0 || type == 4) return {};
        Ret r1(c1.r), r2(c2.r);
        Ret d = std::clamp(dist<Ret>(c1.o, c2.o), std::abs(r1 - r2), r1 + r2);
        Ret y = (r1 * r1 + d * d - r2 * r2) / (2 * d);
        Ret x = std::sqrt(std::max(r1 * r1 - y * y, Ret(0)));
        auto dir = normal<Ret, _eps, _MulT>(c2.o - c1.o);
        auto q1 = RetP(c1.o) + dir * y, q2 = rotate90(dir) * x;
        return {q1 - q2, q1 + q2};
    }

    // tangent points, first on the right of c.o -> p, second on the left
    // no tangent if p is on or inside the circle
    template<typename Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret, T, eps>, typename _MulT = Ret>
    friend std::vector<Point<Ret, _eps, _MulT>> point_circle_tangent(const Pt &p, const Circle &c) {
        using RetP = Point<Ret, _eps, _MulT>;
        MulT x = dist2(p - c.o), d = x - MulT(c.r) * MulT(c.r);
        if (Pt::sign(d) <= 0) return {};
        auto v = RetP(p - c.o);
        auto q1 = RetP(c.o) + v * (Ret(c.r) * Ret(c.r) / Ret(x));
        auto q2 = rotate90(v) * (Ret(c.r) * std::sqrt(Ret(d)) / Ret(x));
        return {q1 - q2, q1 + q2};
    }

    // circles shouldn't be identical
    // each line goes from c1 to c2, tangent lines touching at one point are not returned
    template<typename Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret, T, eps>, typename _MulT = Ret>
    friend std::vector<Line<Ret, _eps, _MulT>> external_tangent(const Circle &c1, const Circle &c2) {
        using RetC = Circle<Ret, _eps, _MulT>;
        RetC d1(c1), d2(c2);
        std::vector<Line<Ret, _eps, _MulT>> res;
        if (Pt::cmp(c1.r, c2.r) == 0) {
            auto dr = rotate90(normal<Ret, _eps, _MulT>(d2.o - d1.o)) * d1.r;
            res.emplace_back(d1.o + dr, d2.o + dr);
            res.emplace_back(d1.o - dr, d2.o - dr);
        } else {
            auto p = (d2.o * d1.r - d1.o * d2.r) / (d1.r - d2.r);
            auto ps = point_circle_tangent<Ret, _eps, _MulT>(p, d1), qs = point_circle_tangent<Ret, _eps, _MulT>(p, d2);
            for (int i = 0; i < std::ssize(ps) && i < std::ssize(qs); i++)
                res.emplace_back(ps[i], qs[i]);
        }
        return res;
    }
    // each line goes from c1 to c2, tangent lines touching at one point are not returned
    template<typename Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret, T, eps>, typename _MulT = Ret>
    friend std::vector<Line<Ret, _eps, _MulT>> internal_tangent(const Circle &c1, const Circle &c2) {
        using RetC = Circle<Ret, _eps, _MulT>;
        RetC d1(c1), d2(c2);
        std::vector<Line<Ret, _eps, _MulT>> res;
        auto p = (d1.o * d2.r + d2.o * d1.r) / (d1.r + d2.r);
        auto ps = point_circle_tangent<Ret, _eps, _MulT>(p, d1), qs = point_circle_tangent<Ret, _eps, _MulT>(p, d2);
        for (int i = 0; i < std::ssize(ps) && i < std::ssize(qs); i++)
            res.emplace_back(ps[i], qs[i]);
        return res;
    }

    // signed area of the intersection of triangle (c.o, a, b) and the circle
    template<typename Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret, T, eps>, typename _MulT = Ret>
    friend Ret triangle_circle_intersection_area(const Circle &c, const Pt &a, const Pt &b) {
        using RetP = Point<Ret, _eps, _MulT>;
        if (a == b) return 0;
        auto angle = [](const RetP &u, const RetP &v) {
            return std::atan2(Ret(cross(u, v)), Ret(dot(u, v)));
        };
        Ret r(c.r);
        RetP p1(a - c.o), p2(b - c.o);
        auto v = circle_line_intersection<Ret, _eps, _MulT>(Circle<Ret, _eps, _MulT>(RetP(), r), Line<Ret, _eps, _MulT>(p1, p2));
        if (v.empty()) return r * r * angle(p1, p2) / 2;
        bool b1 = RetP::cmp(dist2(p1), r * r) > 0, b2 = RetP::cmp(dist2(p2), r * r) > 0;
        if (b1 && b2) {
            if (RetP::sign(dot(p1 - v[0], p2 - v[0])) <= 0 && RetP::sign(dot(p1 - v[1], p2 - v[1])) <= 0)
                return (r * r * (angle(p1, v[0]) + angle(v[1], p2)) + cross(v[0], v[1])) / 2;
            return r * r * angle(p1, p2) / 2;
        }
        if (b1) return (r * r * angle(p1, v[0]) + cross(v[0], p2)) / 2;
        if (b2) return (cross(p1, v[1]) + r * r * angle(v[1], p2)) / 2;
        return cross(p1, p2) / 2;
    }

    template<typename Ret = DefaultFloat<T>>
    friend Ret circle_intersection_area(const Circle &c1, const Circle &c2) {
        int type = count_common_tangents(c1, c2);
        if (type >= 3) return 0;
        if (type <= 1) {
            Ret r(std::min(c1.r, c2.r));
            return r * r * std::numbers::pi_v<Ret>;
        }
        Ret d = dist<Ret>(c1.o, c2.o);
        // area of the part of circle r2 cut by the common chord
        auto segment = [&](Ret r1, Ret r2) {
            Ret alpha = std::acos(std::clamp((r2 * r2 + d * d - r1 * r1) / (2 * r2 * d), Ret(-1), Ret(1)));
            return r2 * r2 * (alpha - std::sin(alpha) * std::cos(alpha));
        };
        return segment(Ret(c1.r), Ret(c2.r)) + segment(Ret(c2.r), Ret(c1.r));
    }
};

template<typename PointType>
struct CircleType;

template<typename T, T eps, typename MulT>
struct CircleType<Point<T, eps, MulT>> {
    using type = Circle<T, eps, MulT>;
};
