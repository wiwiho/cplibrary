#pragma once

#include "utils.hpp"

template<typename T, T eps = default_eps<T>, typename MulT = T>
struct Point {
    using value_type = T;
    using mul_type = MulT;
    static constexpr T eps_val = eps;

    T x, y;
    Point(): x(0), y(0) {}
    Point(T _x, T _y): x(_x), y(_y) {}

    template<typename U, U _eps, typename _MulT>
    Point(const Point<U, _eps, _MulT> &other): x(static_cast<T>(other.x)), y(static_cast<T>(other.y)) {}

    static int sign(auto x) { return (x > eps) - (x < -eps); }
    static int cmp(auto x, auto y) { return sign(x - y); }

    friend std::ostream &operator<<(std::ostream &o, const Point &p) {
        return o << '(' << p.x << ',' << p.y << ')';
    }

    friend std::strong_ordering operator<=>(const Point &a, const Point &b) {
        if (auto res = cmp(a.x, b.x); res != 0)
            return res <=> 0;
        return cmp(a.y, b.y) <=> 0;
    }
    friend bool operator==(const Point &a, const Point &b) {
        return cmp(a.x, b.x) == 0 && cmp(a.y, b.y) == 0;
    }

    Point operator-() const { return Point(-x, -y); }

    Point &operator+=(const Point &p) {
        x += p.x, y += p.y;
        return *this;
    }
    Point &operator-=(const Point &p) {
        x -= p.x, y -= p.y;
        return *this;
    }
    Point &operator*=(T v) {
        x *= v, y *= v;
        return *this;
    }
    Point &operator/=(T v) {
        x /= v, y /= v;
        return *this;
    }

    friend Point operator+(const Point &a, const Point &b) { return Point(a) += b; }
    friend Point operator-(const Point &a, const Point &b) { return Point(a) -= b; }
    friend Point operator*(const Point &p, T v) { return Point(p) *= v; }
    friend Point operator/(const Point &p, T v) { return Point(p) /= v; }

    friend MulT dot(const Point &a, const Point &b) {
        return MulT(a.x) * MulT(b.x) + MulT(a.y) * MulT(b.y);
    }
    friend MulT cross(const Point &a, const Point &b) {
        return MulT(a.x) * MulT(b.y) - MulT(a.y) * MulT(b.x);
    }
    // the one-argument versions are the distance from the origin
    friend MulT dist2(const Point &p) {
        return dot(p, p);
    }
    friend MulT dist2(const Point &a, const Point &b) {
        return dist2(a - b);
    }

    template<typename Ret = DefaultFloat<T>>
    friend Ret dist(const Point &a) {
        return std::sqrt(static_cast<Ret>(dist2(a))); 
    }
    template<typename Ret = DefaultFloat<T>>
    friend Ret dist(const Point &a, const Point &b) {
        return dist<Ret>(a - b); 
    }
    template<typename Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret, T, eps>, typename _MulT = Ret>
    friend Point<Ret, _eps, _MulT> normal(const Point &a) {
        return Point<Ret, _eps, _MulT>(a) / dist<Ret>(a);
    }

    friend MulT area(const Point &a, const Point &b, const Point &c) {
        return cross(b - a, c - a);
    }
    friend int ori(const Point &a, const Point &b, const Point &c) {
        return sign(area(a, b, c));
    }
    friend bool collinear(const Point &a, const Point &b, const Point &c) {
        return ori(a, b, c) == 0;
    }
    friend bool parallel(const Point &a, const Point &b) {
        return sign(cross(a, b)) == 0;
    }
    friend bool same_direction(const Point &a, const Point &b) {
        return parallel(a, b) && sign(dot(a, b)) > 0;
    }

    friend Point rotate90(const Point &p) {
        return Point(-p.y, p.x);
    }
    friend Point rotate270(const Point &p) {
        return rotate90(-p);
    }
    template<typename Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret, T, eps>, typename _MulT = Ret>
    friend Point<Ret, _eps, _MulT> rotate(const Point &p, Ret ang) {
        return Point<Ret, _eps, _MulT>(Ret(p.x) * std::cos(ang) - Ret(p.y) * std::sin(ang), Ret(p.x) * std::sin(ang) + Ret(p.y) * std::cos(ang));
    }
    template<typename Ret = DefaultFloat<T>>
    friend Ret angle(const Point &p) {
        return std::atan2(Ret(p.y), Ret(p.x));
    }

    friend bool _between_angle(const Point &o, const Point &a, const Point &b, const Point &p, int strict) {
        return ori(o, a, p) >= strict && ori(o, p, b) >= strict;
    }
    // whether op located between the counter-clockwise interval of oa and ob
    friend bool between_angle(const Point &o, const Point &a, const Point &b, const Point &p, int strict) {
        if (ori(o, a, b) >= 0) return _between_angle(o, a, b, p, strict);
        return !_between_angle(o, b, a, p, !strict);
    }
};
