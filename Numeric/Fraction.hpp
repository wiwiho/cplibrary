#pragma once

template<typename T, bool use_gcd = false>
struct Fraction {
    T n, d;

    constexpr Fraction(T _n = 0, T _d = 1): n(_n), d(_d) {
        if constexpr (use_gcd) {
            T g = std::gcd(n, d);
            n /= g, d /= g;
        }
        if (d < 0) n = -n, d = -d;
    }

    Fraction simplified() const {
        T g = std::gcd(n, d);
        return Fraction(n / g, d / g);
    }

    Fraction operator+() const { return *this; }
    Fraction operator-() const { return Fraction(-n, d); }

    Fraction &operator+=(const Fraction &b) { return *this = Fraction(n * b.d + b.n * d, d * b.d); }
    Fraction &operator-=(const Fraction &b) { return *this = Fraction(n * b.d - b.n * d, d * b.d); }
    Fraction &operator*=(const Fraction &b) { return *this = Fraction(n * b.n, d * b.d); }
    Fraction &operator/=(const Fraction &b) { return *this = Fraction(n * b.d, d * b.n); }

    friend Fraction operator+(const Fraction &a, const Fraction &b) { return Fraction(a) += b; }
    friend Fraction operator-(const Fraction &a, const Fraction &b) { return Fraction(a) -= b; }
    friend Fraction operator*(const Fraction &a, const Fraction &b) { return Fraction(a) *= b; }
    friend Fraction operator/(const Fraction &a, const Fraction &b) { return Fraction(a) /= b; }

    friend bool operator==(const Fraction &a, const Fraction &b) {
        if constexpr (use_gcd) return a.n == b.n && a.d == b.d;
        else return a.n * b.d == b.n * a.d;
    }
    friend std::strong_ordering operator<=>(const Fraction &a, const Fraction &b) {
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
