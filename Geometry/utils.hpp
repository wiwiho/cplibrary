#pragma once

// Define GEOMETRY_NO_RANGE_CHECK before including to turn range errors into __int128 and to
// make conversions between bounds implicit.
#ifdef GEOMETRY_NO_RANGE_CHECK
inline constexpr bool geometry_range_check = false;
#else
inline constexpr bool geometry_range_check = true;
#endif

template<typename T>
concept ExactInt = std::integral<T> || std::same_as<T, __int128>;

template<typename T>
using DefaultFloat = std::conditional_t<std::floating_point<T>, T, double>;

// float type F, or DefaultFloat<T> if F is void
template<typename F, typename T>
using FloatOr = std::conditional_t<std::is_void_v<F>, DefaultFloat<T>, F>;

template<std::floating_point F>
inline F geo_eps = std::same_as<F, float> ? F(1e-6) : std::same_as<F, double> ? F(1e-9) : F(1e-12);

// exact for non-floating types, otherwise |x| <= geo_eps is 0
template<typename T>
int sgn(const T &x) {
    if constexpr (std::floating_point<T>) return (x > geo_eps<T>) - (x < -geo_eps<T>);
    else return (x > T(0)) - (x < T(0));
}
// the sign of x - y; exact types are compared without subtraction
template<typename T, typename U>
int sgn(const T &x, const U &y) {
    if constexpr (std::floating_point<T> || std::floating_point<U>) return sgn(x - y);
    else return (x > y) - (x < y);
}

// the smallest of T, long long and __int128 that holds |x| <= M if T is an integer, otherwise T
template<typename T, double M>
consteval auto fit_type() {
    constexpr double ll_max = 0x1p63, i128_max = 0x1p127;
    if constexpr (!ExactInt<T>) return std::type_identity<T>{};
    else if constexpr (sizeof(T) <= 8 && M < double(std::numeric_limits<std::conditional_t<sizeof(T) <= 8, T, long long>>::max()))
        return std::type_identity<T>{};
    else if constexpr (M < ll_max) return std::type_identity<long long>{};
    else {
        static_assert(!geometry_range_check || M < i128_max,
                      "may overflow __int128: lower the bound of the points, or define GEOMETRY_NO_RANGE_CHECK");
        return std::type_identity<__int128>{};
    }
}
template<typename T, double M>
using Fit = typename decltype(fit_type<T, M>())::type;

// a bound of coordinates as a template argument; accepts 1e9 and 1'000'000'000 alike
struct Bound {
    double v;
    template<typename U> requires std::is_arithmetic_v<U>
    constexpr Bound(U x): v(double(x)) {}
};

// the bound of |x| and |y| assumed by Point<T>
template<typename T>
inline constexpr double default_bound = !ExactInt<T> ? std::numeric_limits<double>::infinity()
                                      : std::same_as<T, int> ? 1e9
                                      : std::same_as<T, long long> ? 1e18
                                      : double(std::numeric_limits<std::conditional_t<sizeof(T) <= 8, T, long long>>::max());

// the common value type of geometric objects (points, lines, circles)
template<typename... Os>
using CommonValue = std::common_type_t<typename Os::value_type...>;

// X<T, C> with another value type and bound
template<typename O, typename V, double B>
struct Rebind;
template<template<typename, Bound> typename X, typename T, Bound C, typename V, double B>
struct Rebind<X<T, C>, V, B> {
    using type = X<V, B>;
};

// the objects converted to one type: F with its default bound if given, otherwise the common value
// type and the largest bound, which needs no range check
template<typename F = void, typename... Os>
auto as_common(const Os &...os) {
    if constexpr (std::is_void_v<F>) {
        constexpr double B = std::max({Os::bound...});
        return std::tuple<typename Rebind<Os, CommonValue<Os...>, B>::type...>(os...);
    } else {
        return std::tuple<typename Rebind<Os, F, default_bound<F>>::type...>(os...);
    }
}

// exact num / den with den > 0, |num| <= N, den <= D, for squared distances of integer points
template<typename T, double N, double D>
struct Ratio {
    using Num = Fit<T, N>;
    using Den = Fit<T, D>;
    Num num;
    Den den;
    Ratio(Num _num = 0, Den _den = 1): num(_num), den(_den) {}
    template<std::floating_point F>
    explicit operator F() const { return F(num) / F(den); }
};

template<typename T1, double N1, double D1, typename T2, double N2, double D2>
std::strong_ordering operator<=>(const Ratio<T1, N1, D1> &a, const Ratio<T2, N2, D2> &b) {
    using W = Fit<std::common_type_t<T1, T2>, std::max(N1 * D2, N2 * D1)>;
    return W(a.num) * W(b.den) <=> W(b.num) * W(a.den);
}
template<typename T1, double N1, double D1, typename T2, double N2, double D2>
bool operator==(const Ratio<T1, N1, D1> &a, const Ratio<T2, N2, D2> &b) {
    return (a <=> b) == 0;
}
