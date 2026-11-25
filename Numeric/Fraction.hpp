#pragma once

#include "i128.hpp"

template<typename T, bool use_gcd = false>
struct Fraction {
    T n, d;

    // std::gcd doesn't accept class types such as BigInt
    static constexpr T gcd(T a, T b) {
        while (b != T(0)) a = std::exchange(b, a % b);
        return a < T(0) ? -a : a;
    }

    // allows implicit conversion from built-in integers when T is a class type such as BigInt
    template<std::integral I>
    constexpr Fraction(I _n): n(_n), d(1) {}
    constexpr Fraction(T _n = 0, T _d = 1): n(_n), d(_d) {
        if constexpr (use_gcd) {
            T g = gcd(n, d);
            n /= g, d /= g;
        }
        if (d < 0) n = -n, d = -d;
    }
    template<typename U, bool _use_gcd>
    explicit(!std::is_convertible_v<U, T>) constexpr Fraction(const Fraction<U, _use_gcd> &other): Fraction(T(other.n), T(other.d)) {}

    Fraction simplified() const {
        T g = gcd(n, d);
        return Fraction(n / g, d / g);
    }

    Fraction operator+() const { return *this; }
    Fraction operator-() const { return Fraction(-n, d); }

    Fraction &operator+=(const Fraction &b) {
        if (d == b.d) return *this = Fraction(n + b.n, d);
        return *this = Fraction(n * b.d + b.n * d, d * b.d);
    }
    Fraction &operator-=(const Fraction &b) {
        if (d == b.d) return *this = Fraction(n - b.n, d);
        return *this = Fraction(n * b.d - b.n * d, d * b.d);
    }
    Fraction &operator*=(const Fraction &b) { return *this = Fraction(n * b.n, d * b.d); }
    Fraction &operator/=(const Fraction &b) {
        if (d == b.d) return *this = Fraction(n, b.n);
        return *this = Fraction(n * b.d, d * b.n);
    }

    friend Fraction operator+(const Fraction &a, const Fraction &b) { return Fraction(a) += b; }
    friend Fraction operator-(const Fraction &a, const Fraction &b) { return Fraction(a) -= b; }
    friend Fraction operator*(const Fraction &a, const Fraction &b) { return Fraction(a) *= b; }
    friend Fraction operator/(const Fraction &a, const Fraction &b) { return Fraction(a) /= b; }

    friend bool operator==(const Fraction &a, const Fraction &b) {
        if constexpr (use_gcd) return a.n == b.n && a.d == b.d;
        else return a.d == b.d ? a.n == b.n : a.n * b.d == b.n * a.d;
    }
    friend std::strong_ordering operator<=>(const Fraction &a, const Fraction &b) {
        if (a.d == b.d) return a.n <=> b.n;
        return a.n * b.d <=> b.n * a.d;
    }

    // rounded toward zero
    T val() const { return n / d; }
    T floor() const { return n / d - (n % d != 0 && n < 0); }
    T ceil() const { return n / d + (n % d != 0 && n > 0); }

    template<std::floating_point F>
    explicit constexpr operator F() const { return F(n) / F(d); }

    friend std::ostream &operator<<(std::ostream &o, const Fraction &v) {
        o << v.n;
        if (v.d != 1) o << '/' << v.d;
        return o;
    }
};
