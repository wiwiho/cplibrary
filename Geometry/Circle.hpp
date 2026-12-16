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
};

template<typename O>
inline constexpr bool is_circle = false;
template<typename T, Bound C>
inline constexpr bool is_circle<Circle<T, C>> = true;
template<typename O>
concept GeoCircle = is_circle<O>;

// Functions on several circles (or lines) first convert them with as_common<F>, as in Line.hpp.

// 4: separated, 3: externally tangent, 2: intersecting, 1: internally tangent, 0: one contains the other
// circles shouldn't be identical
template<typename F = void, GeoCircle C1, GeoCircle C2>
int count_common_tangents(const C1 &x, const C2 &y) {
    auto [c1, c2] = as_common<F>(x, y);
    using Sq = typename decltype(c1)::Sq;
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
template<typename F = void, GeoCircle C1, GeoCircle C2>
bool circle_in_circle(const C1 &x, const C2 &y) {
    auto [c1, c2] = as_common<F>(x, y);
    if (sgn(c1.r, c2.r) > 0) return false;
    if (sgn(c1.r, c2.r) == 0) return c1.o == c2.o;
    return count_common_tangents(c1, c2) == 0;
}

// -1: inside, 0: on, 1: outside
template<typename F = void, GeoPoint Q, GeoCircle D>
int point_to_circle(const Q &q, const D &d) {
    auto [p, c] = as_common<F>(q, d);
    using Sq = typename decltype(c)::Sq;
    return sgn(dist2(c.o, p), Sq(c.r) * c.r);
}

// ordered from l.a to l.b, duplicated if tangent
template<typename F = void, GeoCircle C, GeoLine L>
auto circle_line_intersection(const C &c, const L &l) {
    using R = FloatOr<F, CommonValue<C, L>>;
    auto p = projection<R>(c.o, l);
    R h = R(c.r) * R(c.r) - dist2(p - Point<R>(c.o));
    if (sgn(h) < 0) return std::vector<Point<R>>{};
    auto q = normal<R>(l.direction()) * std::sqrt(std::max(h, R(0)));
    return std::vector<Point<R>>{p - q, p + q};
}

// whether the segment intersects the boundary of the circle, exact
template<typename F = void, GeoLine M, GeoCircle D>
bool seg_circle_intersect(const M &m, const D &d) {
    auto [l, c] = as_common<F>(m, d);
    using T = typename decltype(c)::value_type;
    constexpr double B = decltype(c)::bound;
    if (std::max(point_to_circle(l.a, c), point_to_circle(l.b, c)) < 0) return false;
    auto e = point_to_seg_dist2(c.o, l);
    if constexpr (ExactInt<T>) {
        using R = Ratio<T, B * B, 1.0>;
        return e <= R(typename R::Num(c.r) * c.r);
    } else {
        return sgn(e, c.r * c.r) <= 0;
    }
}

// circles shouldn't be identical
// first on the right of c1.o -> c2.o, second on the left, duplicated if tangent
template<typename F = void, GeoCircle C1, GeoCircle C2>
auto circle_intersection(const C1 &c1, const C2 &c2) {
    using R = FloatOr<F, CommonValue<C1, C2>>;
    int type = count_common_tangents(c1, c2);
    if (type == 0 || type == 4) return std::vector<Point<R>>{};
    R r1(c1.r), r2(c2.r);
    R d = std::clamp(dist<R>(c1.o, c2.o), std::abs(r1 - r2), r1 + r2);
    R y = (r1 * r1 + d * d - r2 * r2) / (2 * d);
    R x = std::sqrt(std::max(r1 * r1 - y * y, R(0)));
    auto dir = normal<R>(c2.o - c1.o);
    auto q1 = Point<R>(c1.o) + dir * y, q2 = rotate90(dir) * x;
    return std::vector<Point<R>>{q1 - q2, q1 + q2};
}

// tangent points, first on the right of c.o -> p, second on the left
// no tangent if p is on or inside the circle
template<typename F = void, GeoPoint Q, GeoCircle D>
auto point_circle_tangent(const Q &q, const D &dc) {
    using R = FloatOr<F, CommonValue<Q, D>>;
    auto [p, c] = as_common(q, dc);
    using Sq = typename decltype(c)::Sq;
    Sq x = dist2(p, c.o), d = x - Sq(c.r) * c.r;
    if (sgn(d) <= 0) return std::vector<Point<R>>{};
    Point<R> v(p - c.o);
    auto q1 = Point<R>(c.o) + v * (R(c.r) * R(c.r) / R(x));
    auto q2 = rotate90(v) * (R(c.r) * std::sqrt(R(d)) / R(x));
    return std::vector<Point<R>>{q1 - q2, q1 + q2};
}

// circles shouldn't be identical
// each line goes from its tangent point on c1 to the one on c2; if the circles are internally
// tangent, the single tangent goes from the touching point along rotate90(c2.o - c1.o)
template<typename F = void, GeoCircle C1, GeoCircle C2>
auto external_tangent(const C1 &c1, const C2 &c2) {
    using R = FloatOr<F, CommonValue<C1, C2>>;
    Circle<R> d1(c1), d2(c2);
    std::vector<Line<R>> res;
    int type = count_common_tangents(c1, c2);
    if (type == 0) return res;
    if (sgn(c1.r, c2.r) == 0) {
        auto dr = rotate90(normal(d2.o - d1.o)) * d1.r;
        res.emplace_back(d1.o + dr, d2.o + dr);
        res.emplace_back(d1.o - dr, d2.o - dr);
        return res;
    }
    // the external center of similarity
    auto p = (d2.o * d1.r - d1.o * d2.r) / (d1.r - d2.r);
    if (type == 1) return std::vector{Line<R>(p, p + rotate90(d2.o - d1.o))};
    auto ps = point_circle_tangent(p, d1), qs = point_circle_tangent(p, d2);
    for (int i = 0; i < std::ssize(ps) && i < std::ssize(qs); i++)
        res.emplace_back(ps[i], qs[i]);
    return res;
}
// as external_tangent; if the circles are externally tangent, the single tangent goes from the
// touching point along rotate90(c2.o - c1.o)
template<typename F = void, GeoCircle C1, GeoCircle C2>
auto internal_tangent(const C1 &c1, const C2 &c2) {
    using R = FloatOr<F, CommonValue<C1, C2>>;
    Circle<R> d1(c1), d2(c2);
    std::vector<Line<R>> res;
    int type = count_common_tangents(c1, c2);
    if (type <= 2) return res;
    // the internal center of similarity
    auto p = (d1.o * d2.r + d2.o * d1.r) / (d1.r + d2.r);
    if (type == 3) return std::vector{Line<R>(p, p + rotate90(d2.o - d1.o))};
    auto ps = point_circle_tangent(p, d1), qs = point_circle_tangent(p, d2);
    for (int i = 0; i < std::ssize(ps) && i < std::ssize(qs); i++)
        res.emplace_back(ps[i], qs[i]);
    return res;
}

// signed area of the intersection of triangle (c.o, a, b) and the circle
template<typename F = void, GeoCircle C, GeoPoint A, GeoPoint B>
auto triangle_circle_intersection_area(const C &c, const A &a, const B &b) {
    using R = FloatOr<F, CommonValue<C, A, B>>;
    using P = Point<R>;
    if (a == b) return R(0);
    auto angle = [](const P &u, const P &v) { return std::atan2(cross(u, v), dot(u, v)); };
    R r(c.r);
    P p1(a - c.o), p2(b - c.o);
    auto v = circle_line_intersection(Circle<R>(P(), r), Line<R>(p1, p2));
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
template<typename F = void, typename T, Bound B, GeoCircle C>
auto polygon_circle_intersection_area(const std::vector<Point<T, B>> &poly, const C &c) {
    using R = FloatOr<F, CommonValue<Point<T, B>, C>>;
    R res = 0;
    for (int i = 0; i < std::ssize(poly); i++)
        res += triangle_circle_intersection_area<R>(c, poly[i], poly[(i + 1) % std::ssize(poly)]);
    return res;
}

template<typename F = void, GeoCircle C1, GeoCircle C2>
auto circle_intersection_area(const C1 &c1, const C2 &c2) {
    using R = FloatOr<F, CommonValue<C1, C2>>;
    int type = count_common_tangents(c1, c2);
    if (type >= 3) return R(0);
    if (type <= 1) {
        R r = std::min(R(c1.r), R(c2.r));
        return r * r * std::numbers::pi_v<R>;
    }
    R d = dist<R>(c1.o, c2.o);
    // area of the part of circle r2 cut by the common chord
    auto segment = [&](R r1, R r2) {
        R alpha = std::acos(std::clamp((r2 * r2 + d * d - r1 * r1) / (2 * r2 * d), R(-1), R(1)));
        return r2 * r2 * (alpha - std::sin(alpha) * std::cos(alpha));
    };
    return segment(R(c1.r), R(c2.r)) + segment(R(c2.r), R(c1.r));
}

template<typename P>
struct CircleType;
template<typename T, Bound C>
struct CircleType<Point<T, C>> {
    using type = Circle<T, C>;
};
