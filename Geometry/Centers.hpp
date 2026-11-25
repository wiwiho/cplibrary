#pragma once

#include "utils.hpp"
#include "Point.hpp"

template<typename Pt, typename Ret = DefaultFloat<typename Pt::value_type>>
using FloatPoint = Point<Ret, eps_for<Ret, typename Pt::value_type, Pt::eps_val>>;

// radius = 2 * area / perimeter
template<typename Pt, typename RetPt = FloatPoint<Pt>>
RetPt incenter(const Pt &a, const Pt &b, const Pt &c) {
    using Ret = typename RetPt::value_type;
    Ret la = dist<Ret>(b, c), lb = dist<Ret>(c, a), lc = dist<Ret>(a, b);
    return (RetPt(a) * la + RetPt(b) * lb + RetPt(c) * lc) / (la + lb + lc);
}

template<typename Pt, typename RetPt = FloatPoint<Pt>>
RetPt circumcenter(const Pt &a, const Pt &b, const Pt &c) {
    using Ret = typename RetPt::value_type;
    RetPt ba(b - a), ca(c - a);
    Ret db = dist2(ba), dc = dist2(ca), d = 2 * cross(ba, ca);
    return RetPt(a) - RetPt(ba.y * dc - ca.y * db, ca.x * db - ba.x * dc) / d;
}

// H = A + B + C - 2O
template<typename Pt, typename RetPt = FloatPoint<Pt>>
RetPt orthocenter(const Pt &a, const Pt &b, const Pt &c) {
    using Ret = typename RetPt::value_type;
    return RetPt(a + b + c) - circumcenter<Pt, RetPt>(a, b, c) * Ret(2);
}

// whether q is in the circumcircle of counterclockwise a, b, c; -1: in, 0: on, 1: out
// MulT of Pt should hold O(C^4)
template<typename Pt>
int point_in_circumcircle(const Pt &a, const Pt &b, const Pt &c, const Pt &q) {
    Pt x = a - q, y = b - q, z = c - q;
    auto det = dist2(x) * cross(y, z) + dist2(y) * cross(z, x) + dist2(z) * cross(x, y);
    return -Pt::sign(det);
}
