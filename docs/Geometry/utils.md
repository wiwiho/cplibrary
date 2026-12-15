---
title: Geometry Utilities
documentation_of: ../../Geometry/utils.hpp
---

The pieces shared by the geometry headers: the tolerance and `sgn`, the choice of integer types from coordinate bounds, and exact ratios for squared distances.

The geometry headers track a bound $C$ on the coordinates of every [Point](Point.hpp) in its type, and choose the type of each exact result from it: `cross` of two `Point<int>` is a `long long`, and `cross` of two `Point<long long>` is an `__int128`. When even `__int128` is not wide enough for some function, calling it fails to compile with a `static_assert`.

:::macro{name="GEOMETRY_NO_RANGE_CHECK" pattern="ifdef GEOMETRY_NO_RANGE_CHECK"}

```cpp
#define GEOMETRY_NO_RANGE_CHECK   // before including any geometry header
```

Turns off the range checks, for when you are sure that the values are smaller than the bounds suggest:

- a function that would overflow `__int128` compiles and computes in `__int128`;
- converting a point or line to a smaller bound becomes implicit (except from floating-point to integer coordinates).

`geometry_range_check` is `false` when it is defined.
:::

:::concept{name="ExactInt"}

```cpp
template<typename T>
concept ExactInt = std::integral<T> || std::same_as<T, __int128>;
```

The coordinate types whose bound is checked and whose products are widened.
:::

:::type{name="DefaultFloat<T>, FloatOr<F, T>" pattern="using DefaultFloat"}

```cpp
template<typename T>
using DefaultFloat = std::conditional_t<std::floating_point<T>, T, double>;
template<typename F, typename T>
using FloatOr = std::conditional_t<std::is_void_v<F>, DefaultFloat<T>, F>;
```

`DefaultFloat<T>` is the floating-point type of non-exact results: `T` itself if it is a floating-point type, otherwise `double`. Functions with a template parameter `F = void` use `FloatOr<F, T>`, i.e. `F` if given, otherwise `DefaultFloat<T>`.
:::

:::type{name="geo_eps<F>" pattern="inline F geo_eps"}

```cpp
template<std::floating_point F>
inline F geo_eps;   // 1e-6 for float, 1e-9 for double, 1e-12 for long double
```

The tolerance of `sgn` for the floating-point type `F`. It is a variable, not a constant, so it can be changed at the start of `main`, e.g. `geo_eps<double> = 1e-7;`.
:::

:::function[$O(1)$]{name="sgn" pattern="int sgn\(const T &x\)"}

```cpp
template<typename T> int sgn(const T &x);                          // -1, 0 or 1
template<typename T, typename U> int sgn(const T &x, const U &y);  // sign of x - y
```

For floating-point values, `sgn(x)` is `0` when $|x| \le$ `geo_eps`, and `sgn(x, y)` is `sgn(x - y)`. Otherwise they are exact, and `sgn(x, y)` compares without subtracting, so it also works on `Ratio` and does not overflow.

Every comparison in the geometry headers goes through `sgn`, including `==` and `<=>` of points.
:::

:::type{name="Fit<T, M>" pattern="using Fit"}

```cpp
template<typename T, double M>
using Fit = ...;
```

For integer `T`, the first of `T`, `long long` and `__int128` whose maximum is larger than `M`; for other `T`, `T` itself. If `__int128` is not large enough either, it fails with a `static_assert`, or gives `__int128` with `GEOMETRY_NO_RANGE_CHECK`.

Use it to pick a type in your own code, e.g. `Fit<int, 1e18>` is `long long`.
:::

:::struct{name="Bound"}

```cpp
struct Bound {
    double v;
    template<typename U> requires std::is_arithmetic_v<U>
    constexpr Bound(U x);
};
```

The type of the bound parameter of `Point`, `Line` and `Circle`. It accepts any number, so `Point<int, 1e6>`, `Point<int, 1000000>` and `Point<int, 1'000'000LL>` are the same type.
:::

:::type{name="default_bound<T>" pattern="inline constexpr double default_bound"}

```cpp
template<typename T>
inline constexpr double default_bound;
```

The bound of `Point<T>` when none is given: $10^9$ for `int`, $10^{18}$ for `long long`, the maximum of the type for other integer types, and infinity for non-integer types.
:::

:::type{name="CommonValue<Os...>" pattern="using CommonValue"}

```cpp
template<typename... Os>
using CommonValue = std::common_type_t<typename Os::value_type...>;
```

The common coordinate type of points, lines or circles, e.g. `double` for a `Point<int>` and a `Line<double>`.
:::

:::function[$O(1)$]{name="as_common"}

```cpp
template<typename F = void, typename... Os>
auto as_common(const Os &...os);   // std::tuple<...>
```

The objects (points, lines, circles) converted to one value type and bound, as a tuple: to `CommonValue<Os...>` and the largest bound if `F` is `void`, otherwise to `F` and `default_bound<F>`. Since no bound shrinks without `F`, no range check is needed. Each object keeps its kind, e.g. `as_common(Point<int>(), Line<double>())` is a `std::tuple<Point<double>, Line<double>>`.

The functions on several lines or circles call it first, so that they can take arguments of different types, and `F` forces the type, e.g. `seg_intersect<double>(l1, l2)`. Use it the same way in your own functions:

```cpp
auto [a, b] = as_common<F>(x, y);
```

`Rebind<X<T, C>, V, B>::type` is `X<V, B>`, the type it converts to.
:::

::::struct{name="Ratio<T, N, D>" pattern="struct Ratio"}

```cpp
template<typename T, double N, double D>
struct Ratio {
    Fit<T, N> num;
    Fit<T, D> den;
    Ratio(Num _num = 0, Den _den = 1);
    explicit operator F() const;   // for floating-point F
};
```

The exact value $num / den$ with $|num| \le N$ and $0 < den \le D$, returned by the squared-distance functions of [Line](Line.hpp) for integer coordinates.

- `Num`, `Den`: `Fit<T, N>` and `Fit<T, D>`.

:::function[$O(1)$]{name="operator<=>, operator==" pattern="operator<=>\(const Ratio"}

```cpp
template<typename T1, double N1, double D1, typename T2, double N2, double D2>
std::strong_ordering operator<=>(const Ratio<T1, N1, D1> &a, const Ratio<T2, N2, D2> &b);
template<typename T1, double N1, double D1, typename T2, double N2, double D2>
bool operator==(const Ratio<T1, N1, D1> &a, const Ratio<T2, N2, D2> &b);
```

Compares by cross-multiplying in `Fit<T, max(N1 * D2, N2 * D1)>`, so the comparison itself may fail the range check even if both ratios are fine.
:::

::::

## Examples

### Example: types chosen from bounds

```cpp
static_assert(std::same_as<Fit<int, 1e9>, int>);
static_assert(std::same_as<Fit<int, 2e18>, long long>);
static_assert(std::same_as<Fit<int, 1e19>, __int128>);
static_assert(std::same_as<Fit<double, 1e100>, double>);
static_assert(default_bound<int> == 1e9);
```

### Example: comparing with a tolerance

```cpp
double a = 0.1 + 0.2, b = 0.3;
bool same = sgn(a, b) == 0;   // true
geo_eps<double> = 0;
bool same2 = sgn(a, b) == 0;  // false
geo_eps<double> = 1e-9;
```
