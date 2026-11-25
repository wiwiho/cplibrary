---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Numeric/Fraction.hpp\"\n\n#line 2 \"Numeric/i128.hpp\"\n\
    \ninline char *u128_to_chars(char *e, unsigned __int128 x) {\n    constexpr unsigned\
    \ long long B = 10000000000000000000ULL;\n    while (x >= B) {\n        unsigned\
    \ long long r = x % B;\n        x /= B;\n        for (int i = 0; i < 19; i++)\
    \ *--e = char('0' + r % 10), r /= 10;\n    }\n    unsigned long long r = x;\n\
    \    do *--e = char('0' + r % 10), r /= 10; while (r);\n    return e;\n}\n\ninline\
    \ std::ostream &operator<<(std::ostream &o, unsigned __int128 x) {\n    char buf[40],\
    \ *e = buf + 40, *p = u128_to_chars(e, x);\n    return o << std::string_view(p,\
    \ e - p);\n}\ninline std::ostream &operator<<(std::ostream &o, __int128 x) {\n\
    \    char buf[41], *e = buf + 41, *p = u128_to_chars(e, x < 0 ? -(unsigned __int128)x\
    \ : x);\n    if (x < 0) *--p = '-';\n    return o << std::string_view(p, e - p);\n\
    }\n\ninline std::istream &operator>>(std::istream &i, unsigned __int128 &x) {\n\
    \    std::string s;\n    if (!(i >> s)) return i;\n    x = 0;\n    for (char c\
    \ : s) if (c != '+') x = x * 10 + (c - '0');\n    return i;\n}\ninline std::istream\
    \ &operator>>(std::istream &i, __int128 &x) {\n    std::string s;\n    if (!(i\
    \ >> s)) return i;\n    unsigned __int128 u = 0;\n    for (char c : s) if (c !=\
    \ '-' && c != '+') u = u * 10 + (c - '0');\n    x = s[0] == '-' ? -u : u;\n  \
    \  return i;\n}\n#line 4 \"Numeric/Fraction.hpp\"\n\ntemplate<typename T, bool\
    \ use_gcd = false>\nstruct Fraction {\n    T n, d;\n\n    // std::gcd doesn't\
    \ accept class types such as BigInt\n    static constexpr T gcd(T a, T b) {\n\
    \        while (b != T(0)) a = std::exchange(b, a % b);\n        return a < T(0)\
    \ ? -a : a;\n    }\n\n    // allows implicit conversion from built-in integers\
    \ when T is a class type such as BigInt\n    template<std::integral I>\n    constexpr\
    \ Fraction(I _n): n(_n), d(1) {}\n    constexpr Fraction(T _n = 0, T _d = 1):\
    \ n(_n), d(_d) {\n        if constexpr (use_gcd) {\n            T g = gcd(n, d);\n\
    \            n /= g, d /= g;\n        }\n        if (d < 0) n = -n, d = -d;\n\
    \    }\n    template<typename U, bool _use_gcd>\n    explicit(!std::is_convertible_v<U,\
    \ T>) constexpr Fraction(const Fraction<U, _use_gcd> &other): Fraction(T(other.n),\
    \ T(other.d)) {}\n\n    Fraction simplified() const {\n        T g = gcd(n, d);\n\
    \        return Fraction(n / g, d / g);\n    }\n\n    Fraction operator+() const\
    \ { return *this; }\n    Fraction operator-() const { return Fraction(-n, d);\
    \ }\n\n    Fraction &operator+=(const Fraction &b) {\n        if (d == b.d) return\
    \ *this = Fraction(n + b.n, d);\n        return *this = Fraction(n * b.d + b.n\
    \ * d, d * b.d);\n    }\n    Fraction &operator-=(const Fraction &b) {\n     \
    \   if (d == b.d) return *this = Fraction(n - b.n, d);\n        return *this =\
    \ Fraction(n * b.d - b.n * d, d * b.d);\n    }\n    Fraction &operator*=(const\
    \ Fraction &b) { return *this = Fraction(n * b.n, d * b.d); }\n    Fraction &operator/=(const\
    \ Fraction &b) {\n        if (d == b.d) return *this = Fraction(n, b.n);\n   \
    \     return *this = Fraction(n * b.d, d * b.n);\n    }\n\n    friend Fraction\
    \ operator+(const Fraction &a, const Fraction &b) { return Fraction(a) += b; }\n\
    \    friend Fraction operator-(const Fraction &a, const Fraction &b) { return\
    \ Fraction(a) -= b; }\n    friend Fraction operator*(const Fraction &a, const\
    \ Fraction &b) { return Fraction(a) *= b; }\n    friend Fraction operator/(const\
    \ Fraction &a, const Fraction &b) { return Fraction(a) /= b; }\n\n    friend bool\
    \ operator==(const Fraction &a, const Fraction &b) {\n        if constexpr (use_gcd)\
    \ return a.n == b.n && a.d == b.d;\n        else return a.d == b.d ? a.n == b.n\
    \ : a.n * b.d == b.n * a.d;\n    }\n    friend std::strong_ordering operator<=>(const\
    \ Fraction &a, const Fraction &b) {\n        if (a.d == b.d) return a.n <=> b.n;\n\
    \        return a.n * b.d <=> b.n * a.d;\n    }\n\n    // rounded toward zero\n\
    \    T val() const { return n / d; }\n    T floor() const { return n / d - (n\
    \ % d != 0 && n < 0); }\n    T ceil() const { return n / d + (n % d != 0 && n\
    \ > 0); }\n\n    template<std::floating_point F>\n    explicit constexpr operator\
    \ F() const { return F(n) / F(d); }\n\n    friend std::ostream &operator<<(std::ostream\
    \ &o, const Fraction &v) {\n        o << v.n;\n        if (v.d != 1) o << '/'\
    \ << v.d;\n        return o;\n    }\n};\n"
  code: "#pragma once\n\n#include \"i128.hpp\"\n\ntemplate<typename T, bool use_gcd\
    \ = false>\nstruct Fraction {\n    T n, d;\n\n    // std::gcd doesn't accept class\
    \ types such as BigInt\n    static constexpr T gcd(T a, T b) {\n        while\
    \ (b != T(0)) a = std::exchange(b, a % b);\n        return a < T(0) ? -a : a;\n\
    \    }\n\n    // allows implicit conversion from built-in integers when T is a\
    \ class type such as BigInt\n    template<std::integral I>\n    constexpr Fraction(I\
    \ _n): n(_n), d(1) {}\n    constexpr Fraction(T _n = 0, T _d = 1): n(_n), d(_d)\
    \ {\n        if constexpr (use_gcd) {\n            T g = gcd(n, d);\n        \
    \    n /= g, d /= g;\n        }\n        if (d < 0) n = -n, d = -d;\n    }\n \
    \   template<typename U, bool _use_gcd>\n    explicit(!std::is_convertible_v<U,\
    \ T>) constexpr Fraction(const Fraction<U, _use_gcd> &other): Fraction(T(other.n),\
    \ T(other.d)) {}\n\n    Fraction simplified() const {\n        T g = gcd(n, d);\n\
    \        return Fraction(n / g, d / g);\n    }\n\n    Fraction operator+() const\
    \ { return *this; }\n    Fraction operator-() const { return Fraction(-n, d);\
    \ }\n\n    Fraction &operator+=(const Fraction &b) {\n        if (d == b.d) return\
    \ *this = Fraction(n + b.n, d);\n        return *this = Fraction(n * b.d + b.n\
    \ * d, d * b.d);\n    }\n    Fraction &operator-=(const Fraction &b) {\n     \
    \   if (d == b.d) return *this = Fraction(n - b.n, d);\n        return *this =\
    \ Fraction(n * b.d - b.n * d, d * b.d);\n    }\n    Fraction &operator*=(const\
    \ Fraction &b) { return *this = Fraction(n * b.n, d * b.d); }\n    Fraction &operator/=(const\
    \ Fraction &b) {\n        if (d == b.d) return *this = Fraction(n, b.n);\n   \
    \     return *this = Fraction(n * b.d, d * b.n);\n    }\n\n    friend Fraction\
    \ operator+(const Fraction &a, const Fraction &b) { return Fraction(a) += b; }\n\
    \    friend Fraction operator-(const Fraction &a, const Fraction &b) { return\
    \ Fraction(a) -= b; }\n    friend Fraction operator*(const Fraction &a, const\
    \ Fraction &b) { return Fraction(a) *= b; }\n    friend Fraction operator/(const\
    \ Fraction &a, const Fraction &b) { return Fraction(a) /= b; }\n\n    friend bool\
    \ operator==(const Fraction &a, const Fraction &b) {\n        if constexpr (use_gcd)\
    \ return a.n == b.n && a.d == b.d;\n        else return a.d == b.d ? a.n == b.n\
    \ : a.n * b.d == b.n * a.d;\n    }\n    friend std::strong_ordering operator<=>(const\
    \ Fraction &a, const Fraction &b) {\n        if (a.d == b.d) return a.n <=> b.n;\n\
    \        return a.n * b.d <=> b.n * a.d;\n    }\n\n    // rounded toward zero\n\
    \    T val() const { return n / d; }\n    T floor() const { return n / d - (n\
    \ % d != 0 && n < 0); }\n    T ceil() const { return n / d + (n % d != 0 && n\
    \ > 0); }\n\n    template<std::floating_point F>\n    explicit constexpr operator\
    \ F() const { return F(n) / F(d); }\n\n    friend std::ostream &operator<<(std::ostream\
    \ &o, const Fraction &v) {\n        o << v.n;\n        if (v.d != 1) o << '/'\
    \ << v.d;\n        return o;\n    }\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: Numeric/Fraction.hpp
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: Numeric/Fraction.hpp
layout: document
redirect_from:
- /library/Numeric/Fraction.hpp
- /library/Numeric/Fraction.hpp.html
title: Numeric/Fraction.hpp
---
