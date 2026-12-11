#pragma once

#include "utils.hpp"
#include "Point.hpp"

// radius = 2 * area / perimeter
template<typename F = void, GeoPoint P>
auto incenter(const P &a, const P &b, const P &c) {
    using R = FloatOr<F, typename P::value_type>;
    R la = dist<R>(b, c), lb = dist<R>(c, a), lc = dist<R>(a, b);
    return (Point<R>(a) * la + Point<R>(b) * lb + Point<R>(c) * lc) / (la + lb + lc);
}

template<typename F = void, GeoPoint P>
auto circumcenter(const P &a, const P &b, const P &c) {
    using R = FloatOr<F, typename P::value_type>;
    auto ba = b - a, ca = c - a;
    R db(dist2(ba)), dc(dist2(ca)), d = 2 * R(cross(ba, ca));
    return Point<R>(a) - Point<R>(R(ba.y) * dc - R(ca.y) * db, R(ca.x) * db - R(ba.x) * dc) / d;
}

// H = A + B + C - 2O
template<typename F = void, GeoPoint P>
auto orthocenter(const P &a, const P &b, const P &c) {
    using R = FloatOr<F, typename P::value_type>;
    return Point<R>(a + b + c) - circumcenter<R>(a, b, c) * R(2);
}

// whether q is in the circumcircle of counterclockwise a, b, c; -1: in, 0: on, 1: out
template<GeoPoint P>
int point_in_circumcircle(const P &a, const P &b, const P &c, const P &q) {
    // each term is at most 64C^4 and the determinant at most 16C^4
    constexpr double C = P::bound;
    using W = Fit<typename P::value_type, 128 * C * C * C * C>;
    auto x = a - q, y = b - q, z = c - q;
    W det = W(dist2(x)) * cross(y, z) + W(dist2(y)) * cross(z, x) + W(dist2(z)) * cross(x, y);
    return -sgn(det);
}
