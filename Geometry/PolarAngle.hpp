#pragma once

#include "Point.hpp"

// 0 if the angle from base counterclockwise to a is in [0, pi), 1 if in [pi, 2pi)
template<GeoPoint P, GeoPoint Base = P>
int half_plane(const P &a, const Base &base = Base(1, 0)) {
    int c = sgn(cross(base, a));
    return c < 0 || (c == 0 && sgn(dot(base, a)) < 0);
}
// by the angle from base counterclockwise in [0, 2pi), then by length
template<GeoPoint P, GeoPoint Q, GeoPoint Base = P>
bool polar_compare(const P &a, const Q &b, const Base &base = Base(1, 0)) {
    if (int ha = half_plane(a, base), hb = half_plane(b, base); ha != hb)
        return ha < hb;
    if (int res = sgn(cross(a, b)); res != 0)
        return res > 0;
    return sgn(dist2(a), dist2(b)) < 0;
}
