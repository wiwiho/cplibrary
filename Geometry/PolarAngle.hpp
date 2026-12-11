#pragma once

#include "Point.hpp"

// 0 if the angle from base counterclockwise to a is in [0, pi), 1 if in [pi, 2pi)
template<GeoPoint P>
int half_plane(const P &a, const P &base = P(1, 0)) {
    int c = sgn(cross(base, a));
    return c < 0 || (c == 0 && sgn(dot(base, a)) < 0);
}
// by the angle from base counterclockwise in [0, 2pi), then by length
template<GeoPoint P>
bool polar_compare(const P &a, const P &b, const P &base = P(1, 0)) {
    if (int A = half_plane(a, base), B = half_plane(b, base); A != B)
        return A < B;
    if (int res = sgn(cross(a, b)); res != 0)
        return res > 0;
    return sgn(dist2(a), dist2(b)) < 0;
}
