#pragma once

#include "utils.hpp"
#include "Point.hpp"

template<typename T, Bound C = default_bound<T>>
struct Line {
    using Pt = Point<T, C>;
    using value_type = T;
    static constexpr double bound = C.v;

    Pt a, b;

    Line() {}
    Line(const Pt &_a, const Pt &_b): a(_a), b(_b) {}

    template<typename U, Bound D>
    explicit(geometry_range_check ? !(D.v <= C.v) : std::floating_point<U> && !std::floating_point<T>)
    Line(const Line<U, D> &l): a(l.a), b(l.b) {}

    friend std::ostream &operator<<(std::ostream &o, const Line &l) {
        return o << l.a << "--" << l.b;
    }

    // b - a, with bound 2C
    auto direction() const { return b - a; }
};

template<typename L>
inline constexpr bool is_line = false;
template<typename T, Bound C>
inline constexpr bool is_line<Line<T, C>> = true;
template<typename L>
concept GeoLine = is_line<L>;

// Functions on several lines (or circles) first convert them with as_common<F>: to the common type,
// or to F if given, e.g. seg_intersect<double>(l1, l2).

template<typename F = void, GeoLine L1, GeoLine L2>
bool parallel(const L1 &x, const L2 &y) {
    auto [l1, l2] = as_common<F>(x, y);
    return parallel(l1.direction(), l2.direction());
}
template<typename F = void, GeoLine L1, GeoLine L2>
bool same_direction(const L1 &x, const L2 &y) {
    auto [l1, l2] = as_common<F>(x, y);
    return same_direction(l1.direction(), l2.direction());
}

// 1: left, 0: on the line, -1: right
template<GeoPoint P, GeoLine L>
int side(const P &p, const L &l) { return ori(l.a, l.b, p); }

template<typename F = void, GeoPoint P, GeoLine L>
auto projection(const P &p, const L &l) {
    using R = FloatOr<F, CommonValue<P, L>>;
    auto d = l.direction();
    return Point<R>(l.a) + Point<R>(d) * (R(dot(l.a, p, l.b)) / R(dist2(d)));
}
template<typename F = void, GeoPoint P, GeoLine L>
auto reflection(const P &p, const L &l) {
    using R = FloatOr<F, CommonValue<P, L>>;
    return projection<R>(p, l) * R(2) - Point<R>(p);
}

// the lines must not be parallel
template<typename F = void, GeoLine L1, GeoLine L2>
auto line_intersection(const L1 &l1, const L2 &l2) {
    using R = FloatOr<F, CommonValue<L1, L2>>;
    auto d1 = l1.direction(), d2 = l2.direction();
    return Point<R>(l1.a) + Point<R>(d1) * (R(cross(l2.a, l2.b, l1.a)) / R(cross(d1, d2)));
}
// side of the intersection of l1 and l2 relative to l, exact; l1 and l2 must not be parallel
template<typename F = void, GeoLine L1, GeoLine L2, GeoLine L3>
int intersection_side(const L1 &x, const L2 &y, const L3 &z) {
    auto [l1, l2, l] = as_common<F>(x, y, z);
    // each cross is at most 8C^2
    constexpr double C = decltype(l)::bound;
    using W = Fit<typename decltype(l)::value_type, 64 * C * C * C * C>;
    W p0 = cross(l.a, l.b, l2.a), q0 = cross(l.a, l.b, l2.b);
    W p1 = cross(l1.a, l1.b, l2.a), q1 = cross(l1.a, l1.b, l2.b);
    if (sgn(p1, q1) < 0) p1 = -p1, q1 = -q1;
    return sgn(q0 * p1, p0 * q1);
}

// l.a != l.b
template<GeoPoint P, GeoLine L>
bool point_on_line(const P &p, const L &l) {
    return side(p, l) == 0;
}
template<GeoPoint P, GeoLine L>
bool point_on_seg(const P &p, const L &l) {
    return side(p, l) == 0 && sgn(dot(p, l.a, l.b)) <= 0;
}
template<GeoPoint P, GeoLine L>
bool point_strictly_on_seg(const P &p, const L &l) {
    return side(p, l) == 0 && sgn(dot(p, l.a, l.b)) < 0;
}

template<typename F = void, GeoLine L1, GeoLine L2>
bool seg_intersect(const L1 &x, const L2 &y) {
    auto [l1, l2] = as_common<F>(x, y);
    int s1 = side(l1.a, l2), s2 = side(l1.b, l2);
    if (s1 == 0 && s2 == 0)
        return point_on_seg(l1.a, l2) || point_on_seg(l1.b, l2) ||
               point_on_seg(l2.a, l1) || point_on_seg(l2.b, l1);
    return s1 * s2 <= 0 && side(l2.a, l1) * side(l2.b, l1) <= 0;
}
// a single crossing point that is not an endpoint
template<typename F = void, GeoLine L1, GeoLine L2>
bool seg_strictly_intersect(const L1 &x, const L2 &y) {
    auto [l1, l2] = as_common<F>(x, y);
    return side(l1.a, l2) * side(l1.b, l2) < 0 && side(l2.a, l1) * side(l2.b, l1) < 0;
}
// line l (l.a != l.b) and segment s
template<typename F = void, GeoLine L1, GeoLine L2>
bool line_seg_intersect(const L1 &x, const L2 &y) {
    auto [l, s] = as_common<F>(x, y);
    return side(s.a, l) * side(s.b, l) <= 0;
}
// a single crossing point that is not an endpoint of s
template<typename F = void, GeoLine L1, GeoLine L2>
bool line_seg_strictly_intersect(const L1 &x, const L2 &y) {
    auto [l, s] = as_common<F>(x, y);
    return side(s.a, l) * side(s.b, l) < 0;
}
// rays from a towards b; parallel rays or meeting at a source don't count
template<typename F = void, GeoLine L1, GeoLine L2>
bool ray_intersect(const L1 &x, const L2 &y) {
    auto [l1, l2] = as_common<F>(x, y);
    int s = sgn(cross(l1.direction(), l2.direction()));
    return s != 0 && side(l1.a, l2) == s && side(l2.a, l1) == -s;
}

// exact squared distances: Ratio for integers, the value type otherwise
template<typename F = void, GeoPoint Q, GeoLine M>
auto point_to_line_dist2(const Q &q, const M &m) {
    auto [p, l] = as_common<F>(q, m);
    using T = typename decltype(l)::value_type;
    constexpr double C = decltype(l)::bound;
    auto c = cross(l.a, l.b, p);
    auto d = dist2(l.direction());
    if constexpr (ExactInt<T>) {
        using R = Ratio<T, 64 * C * C * C * C, 8 * C * C>;
        if (sgn(d) == 0) return R(dist2(p, l.a));
        return R(typename R::Num(c) * c, d);
    } else {
        if (sgn(d) == 0) return T(dist2(p, l.a));
        return T(c * c / d);
    }
}
template<typename F = void, GeoPoint Q, GeoLine M>
auto point_to_seg_dist2(const Q &q, const M &m) {
    auto [p, l] = as_common<F>(q, m);
    using R = decltype(point_to_line_dist2(p, l));
    if (sgn(dot(l.a, p, l.b)) >= 0 && sgn(dot(l.b, p, l.a)) >= 0) return point_to_line_dist2(p, l);
    return R(std::min(dist2(p, l.a), dist2(p, l.b)));
}
template<typename F = void, GeoLine L1, GeoLine L2>
auto seg_dist2(const L1 &x, const L2 &y) {
    auto [l1, l2] = as_common<F>(x, y);
    if (seg_intersect(l1, l2)) return decltype(point_to_seg_dist2(l1.a, l2))(0);
    return std::min({point_to_seg_dist2(l1.a, l2), point_to_seg_dist2(l1.b, l2),
                     point_to_seg_dist2(l2.a, l1), point_to_seg_dist2(l2.b, l1)});
}

template<typename F = void, GeoPoint P, GeoLine L>
auto point_to_line_dist(const P &p, const L &l) {
    using R = FloatOr<F, CommonValue<P, L>>;
    if (l.a == l.b) return dist<R>(p, l.a);
    return std::abs(R(cross(l.a, l.b, p))) / dist<R>(l.direction());
}
template<typename F = void, GeoPoint P, GeoLine L>
auto point_to_seg_dist(const P &p, const L &l) {
    using R = FloatOr<F, CommonValue<P, L>>;
    if (sgn(dot(l.a, p, l.b)) >= 0 && sgn(dot(l.b, p, l.a)) >= 0) return point_to_line_dist<R>(p, l);
    return std::min(dist<R>(p, l.a), dist<R>(p, l.b));
}
template<typename F = void, GeoLine L1, GeoLine L2>
auto seg_dist(const L1 &l1, const L2 &l2) {
    using R = FloatOr<F, CommonValue<L1, L2>>;
    if (seg_intersect(l1, l2)) return R(0);
    return std::min({point_to_seg_dist<R>(l1.a, l2), point_to_seg_dist<R>(l1.b, l2),
                     point_to_seg_dist<R>(l2.a, l1), point_to_seg_dist<R>(l2.b, l1)});
}

template<typename P>
struct LineType;
template<typename T, Bound C>
struct LineType<Point<T, C>> {
    using type = Line<T, C>;
};
