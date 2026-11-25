#pragma once

#include "Point.hpp"

template<typename T, T eps = default_eps<T>, typename MulT = T>
int half_plane(const Point<T, eps, MulT> &a, const Point<T, eps, MulT> &base = Point<T, eps, MulT>(1, 0)) {
    using Pt = Point<T, eps, MulT>;
    int c = Pt::sign(cross(base, a));
    return c < 0 || (c == 0 && Pt::sign(dot(base, a)) < 0);
}
template<typename T, T eps = default_eps<T>, typename MulT = T>
bool polar_compare(const Point<T, eps, MulT> &a, 
                   const Point<T, eps, MulT> &b, 
                   const Point<T, eps, MulT> &base = Point<T, eps, MulT>(1, 0)) {
    using Pt = Point<T, eps, MulT>;
    if (int A = half_plane(a, base), B = half_plane(b, base); A != B)
        return A < B;
    if (int res = Pt::sign(cross(a, b)); res != 0)
        return res > 0;
    return dist2(a) < dist2(b);
}

