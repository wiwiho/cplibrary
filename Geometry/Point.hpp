#pragma once

#include "utils.hpp"

// C: |x|, |y| <= C, which decides the types of exact products (ignored for non-integer T)
template<typename T, Bound C = default_bound<T>>
struct Point {
    using value_type = T;
    static constexpr double bound = C.v;

    T x, y;
    Point(): x(0), y(0) {}
    Point(T _x, T _y): x(_x), y(_y) {}

    // implicit only if the bound does not shrink
    template<typename U, Bound D>
    explicit(geometry_range_check ? !(D.v <= C.v) : std::floating_point<U> && !std::floating_point<T>)
    Point(const Point<U, D> &p): x(static_cast<T>(p.x)), y(static_cast<T>(p.y)) {}

    friend std::ostream &operator<<(std::ostream &o, const Point &p) {
        return o << '(' << p.x << ',' << p.y << ')';
    }

    // these keep the type, so the bound is not checked; like x *= v for numbers
    Point operator-() const { return Point(-x, -y); }
    Point &operator+=(const Point &p) { x += p.x, y += p.y; return *this; }
    Point &operator-=(const Point &p) { x -= p.x, y -= p.y; return *this; }
    template<typename V> requires std::is_arithmetic_v<V> || ExactInt<V>
    Point &operator*=(V v) { x = static_cast<T>(x * v), y = static_cast<T>(y * v); return *this; }
    template<typename V> requires std::is_arithmetic_v<V> || ExactInt<V>
    Point &operator/=(V v) { x = static_cast<T>(x / v), y = static_cast<T>(y / v); return *this; }
};

template<typename P>
inline constexpr bool is_point = false;
template<typename T, Bound C>
inline constexpr bool is_point<Point<T, C>> = true;
template<typename P>
concept GeoPoint = is_point<P>;


// the bound of a + b and a - b is the sum of the bounds
template<GeoPoint P, GeoPoint Q>
auto operator+(const P &a, const Q &b) {
    constexpr double B = P::bound + Q::bound;
    using R = Fit<CommonValue<P, Q>, B>;
    return Point<R, B>(R(a.x) + R(b.x), R(a.y) + R(b.y));
}
template<GeoPoint P, GeoPoint Q>
auto operator-(const P &a, const Q &b) {
    constexpr double B = P::bound + Q::bound;
    using R = Fit<CommonValue<P, Q>, B>;
    return Point<R, B>(R(a.x) - R(b.x), R(a.y) - R(b.y));
}

template<typename V>
concept GeoScalar = std::is_arithmetic_v<V> || ExactInt<V>;

// p * v and p / v are computed in the common type R of the coordinates and v;
// the bound is kept unchecked as *= does, unless integers turn into floating point
template<GeoPoint P, GeoScalar V, typename R = std::common_type_t<typename P::value_type, V>>
using ScaledPoint = Point<R, ExactInt<R> || std::same_as<R, typename P::value_type> ? P::bound : default_bound<R>>;

template<GeoPoint P, GeoScalar V>
auto operator*(const P &p, V v) {
    using Q = ScaledPoint<P, V>;
    using R = typename Q::value_type;
    return Q(R(p.x) * R(v), R(p.y) * R(v));
}
template<GeoPoint P, GeoScalar V>
auto operator*(V v, const P &p) { return p * v; }
template<GeoPoint P, GeoScalar V>
auto operator/(const P &p, V v) {
    using Q = ScaledPoint<P, V>;
    using R = typename Q::value_type;
    return Q(R(p.x) / R(v), R(p.y) / R(v));
}

template<GeoPoint P, GeoPoint Q>
std::strong_ordering operator<=>(const P &a, const Q &b) {
    if (int s = sgn(a.x, b.x); s != 0) return s <=> 0;
    return sgn(a.y, b.y) <=> 0;
}
template<GeoPoint P, GeoPoint Q>
bool operator==(const P &a, const Q &b) {
    return sgn(a.x, b.x) == 0 && sgn(a.y, b.y) == 0;
}

template<GeoPoint P, GeoPoint Q>
auto dot(const P &a, const Q &b) {
    using R = Fit<CommonValue<P, Q>, 2 * P::bound * Q::bound>;
    return R(a.x) * R(b.x) + R(a.y) * R(b.y);
}
template<GeoPoint P, GeoPoint Q>
auto cross(const P &a, const Q &b) {
    using R = Fit<CommonValue<P, Q>, 2 * P::bound * Q::bound>;
    return R(a.x) * R(b.y) - R(a.y) * R(b.x);
}
// (a - o) and (b - o)
template<GeoPoint O, GeoPoint P, GeoPoint Q>
auto dot(const O &o, const P &a, const Q &b) { return dot(a - o, b - o); }
template<GeoPoint O, GeoPoint P, GeoPoint Q>
auto cross(const O &o, const P &a, const Q &b) { return cross(a - o, b - o); }

template<GeoPoint P>
auto dist2(const P &p) { return dot(p, p); }
template<GeoPoint P, GeoPoint Q>
auto dist2(const P &a, const Q &b) { return dist2(a - b); }
template<typename F = void, GeoPoint P>
auto dist(const P &p) {
    using R = FloatOr<F, typename P::value_type>;
    return std::sqrt(R(dist2(p)));
}
template<typename F = void, GeoPoint P, GeoPoint Q>
auto dist(const P &a, const Q &b) { return dist<F>(a - b); }

template<GeoPoint P, GeoPoint Q, GeoPoint R>
int ori(const P &a, const Q &b, const R &c) { return sgn(cross(a, b, c)); }
template<GeoPoint P, GeoPoint Q, GeoPoint R>
bool collinear(const P &a, const Q &b, const R &c) { return ori(a, b, c) == 0; }
template<GeoPoint P, GeoPoint Q>
bool parallel(const P &a, const Q &b) { return sgn(cross(a, b)) == 0; }
template<GeoPoint P, GeoPoint Q>
bool same_direction(const P &a, const Q &b) { return parallel(a, b) && sgn(dot(a, b)) > 0; }

template<GeoPoint P>
P rotate90(const P &p) { return P(-p.y, p.x); }
template<GeoPoint P>
P rotate270(const P &p) { return P(p.y, -p.x); }

template<typename F = void, GeoPoint P>
auto normal(const P &p) {
    using R = FloatOr<F, typename P::value_type>;
    return Point<R>(p) / dist<R>(p);
}
template<std::floating_point F, GeoPoint P>
Point<F> rotate(const P &p, F ang) {
    F x(p.x), y(p.y), c = std::cos(ang), s = std::sin(ang);
    return Point<F>(x * c - y * s, x * s + y * c);
}
template<typename F = void, GeoPoint P>
auto angle(const P &p) {
    using R = FloatOr<F, typename P::value_type>;
    return std::atan2(R(p.y), R(p.x));
}

// whether o -> p is in the angle swept counterclockwise from o -> a to o -> b
template<GeoPoint O, GeoPoint A, GeoPoint B, GeoPoint P>
bool between_angle(const O &o, const A &a, const B &b, const P &p, bool strict) {
    auto in = [&](const auto &u, const auto &v, int s) { return ori(o, u, p) >= s && ori(o, p, v) >= s; };
    if (ori(o, a, b) >= 0) return in(a, b, strict);
    return !in(b, a, !strict);
}
