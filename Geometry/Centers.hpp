#pragma once

#include "utils.hpp"
#include "Point.hpp"

// (a + b + c) / 3
template<typename F = void, GeoPoint A, GeoPoint B, GeoPoint C>
auto centroid(const A &a, const B &b, const C &c) {
    using R = FloatOr<F, CommonValue<A, B, C>>;
    return Point<R>(a + b + c) / R(3);
}

// radius = 2 * area / perimeter
template<typename F = void, GeoPoint A, GeoPoint B, GeoPoint C>
auto incenter(const A &a, const B &b, const C &c) {
    using R = FloatOr<F, CommonValue<A, B, C>>;
    R la = dist<R>(b, c), lb = dist<R>(c, a), lc = dist<R>(a, b);
    return (Point<R>(a) * la + Point<R>(b) * lb + Point<R>(c) * lc) / (la + lb + lc);
}

template<typename F = void, GeoPoint A, GeoPoint B, GeoPoint C>
auto circumcenter(const A &a, const B &b, const C &c) {
    using R = FloatOr<F, CommonValue<A, B, C>>;
    auto ba = b - a, ca = c - a;
    R db(dist2(ba)), dc(dist2(ca)), d = 2 * R(cross(ba, ca));
    return Point<R>(a) - Point<R>(R(ba.y) * dc - R(ca.y) * db, R(ca.x) * db - R(ba.x) * dc) / d;
}

// H = A + B + C - 2O
template<typename F = void, GeoPoint A, GeoPoint B, GeoPoint C>
auto orthocenter(const A &a, const B &b, const C &c) {
    using R = FloatOr<F, CommonValue<A, B, C>>;
    return Point<R>(a + b + c) - circumcenter<R>(a, b, c) * R(2);
}

// whether q is in the circumcircle of counterclockwise a, b, c; -1: in, 0: on, 1: out
template<typename F = void, GeoPoint A, GeoPoint B, GeoPoint C, GeoPoint Q>
int point_in_circumcircle(const A &pa, const B &pb, const C &pc, const Q &pq) {
    auto [a, b, c, q] = as_common<F>(pa, pb, pc, pq);
    // each term is at most 64C^4 and the determinant at most 16C^4
    constexpr double M = decltype(a)::bound;
    using W = Fit<typename decltype(a)::value_type, 128 * M * M * M * M>;
    auto x = a - q, y = b - q, z = c - q;
    W det = W(dist2(x)) * cross(y, z) + W(dist2(y)) * cross(z, x) + W(dist2(z)) * cross(x, y);
    return -sgn(det);
}
