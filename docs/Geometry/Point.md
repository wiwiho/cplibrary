---
title: Point
documentation_of: ../../Geometry/Point.hpp
---

A 2D point (or vector) with a bound on its coordinates, and the basic operations on it: arithmetic, dot and cross products, distances, orientation and rotation. Every other geometry header is built on it.

::::struct{name="Point<T, C>"}

```cpp
template<typename T, Bound C = default_bound<T>>
struct Point;
```

The bound `C` promises $|x|, |y| \le C$, and decides the types of exact results: `cross` and `dot` of two points with bound $C$ are at most $2C^2$, so `cross` of two `Point<int>` is a `long long`, and of two `Point<long long>` an `__int128`. Operations that return new points widen the bound, e.g. `a - b` has bound $2C$. A function whose intermediate values could overflow `__int128` fails to compile; then give the points a smaller bound that the problem guarantees, or define [GEOMETRY_NO_RANGE_CHECK](utils.hpp).

For non-integer `T` the bound is infinite and nothing is checked or widened. All comparisons go through [sgn](utils.hpp), so floating-point coordinates are compared with the tolerance `geo_eps`.

The operations are free function templates that accept points with different `T` and `C`, e.g. `cross(a, b, c)` for a `Point<int>`, a `Point<long long, 1e6>` and a `Point<double>`: they compute in the common type, with the bounds widened as needed. So do the functions of the other geometry headers.

- `typename T`: the coordinate type, e.g. `int`, `long long` or `double`.
- `Bound C`: the bound of $|x|$ and $|y|$. Defaults to [default_bound](utils.hpp)`<T>`: $10^9$ for `int`, $10^{18}$ for `long long`, infinity for floating-point types.
- `T x, y`: the coordinates.
- `value_type`: `T`.
- `bound`: `C` as a `double`.

> [!NOTE]
> Operations that return a new value track the bound: `a + b`, `a - b`, `dot`, `cross`, `dist2`. Operations that write into an existing type keep it and do not check it: `+=`, `-=`, `*=`, `/=`, and `p * v`, `p / v` with integer results. As with `short`, where `s + t` is an `int` but `s += t` stays a `short`, keeping the value within the bound is then up to you.

:::function{name="Point" pattern="Point\(\): x"}

```cpp
Point();                // (0, 0)
Point(T _x, T _y);
template<typename U, Bound D>
explicit(...) Point(const Point<U, D> &p);
```

The converting constructor casts each coordinate with `static_cast<T>`. It is implicit only if the bound does not shrink ($D \le C$), so `Point<double> q = p;` works for any integer point `p`, but `Point<int> d = b - a;` does not compile, since `b - a` has bound $2 \cdot 10^9$; write `Point<int> d(b - a);` if you know it fits. With `GEOMETRY_NO_RANGE_CHECK` it is implicit except from floating-point to integer coordinates.
:::

:::function[$O(1)$]{name="operator+, operator-" pattern="auto operator\+\("}

```cpp
template<GeoPoint P, GeoPoint Q> auto operator+(const P &a, const Q &b);
template<GeoPoint P, GeoPoint Q> auto operator-(const P &a, const Q &b);
```

A point with bound $B = C_a + C_b$ and coordinates `Fit<common type, B>`. E.g. the difference of two `Point<int>` is a `Point<int, 2e9>`, since $2 \cdot 10^9$ still fits in `int`, and the difference of two `Point<long long>` is a `Point<__int128, 2e18>`.
:::

:::function[$O(1)$]{name="operator-, +=, -=, *=, /=" pattern="Point operator-\(\) const"}

```cpp
Point operator-() const;
Point &operator+=(const Point &p);
Point &operator-=(const Point &p);
template<typename V> Point &operator*=(V v);   // V: an arithmetic type or __int128
template<typename V> Point &operator/=(V v);
```

They keep the type, so the bound is not checked (unary `-` cannot exceed it). Like `x *= v` for numbers, `*=` and `/=` compute in the common type of `T` and `V`, then convert back to `T`: for `Point<int> p(3, 5)`, `p *= 1.5` gives `(4, 7)`.

> [!WARNING]
> Accumulating points with `+=` silently exceeds the bound. To sum $n$ points of `Point<int>` into `Point<long long> s`, declare it with the bound of the sum, e.g. `Point<long long, 1e15> s;` for $n \le 10^6$, so that later products of `s` are computed in a wide enough type.

:::

:::function[$O(1)$]{name="operator*, operator/" pattern="auto operator\*\(const P &p, V v\)"}

```cpp
template<GeoPoint P, GeoScalar V> auto operator*(const P &p, V v);
template<GeoPoint P, GeoScalar V> auto operator*(V v, const P &p);
template<GeoPoint P, GeoScalar V> auto operator/(const P &p, V v);
```

Computed in `R`, the common type of the coordinates and `v`, so `Point<int>(3, 5) * 1.5` is `Point<double>(4.5, 7.5)`, and `/` truncates only if both are integers. The result is `Point<R>` with the bound of `p` if `R` is an integer or the type of `p`, which is not checked as with `*=`, or the default bound if integers turn into floating point.

- `GeoScalar V`: an arithmetic type or `__int128`.
:::

:::function[$O(1)$]{name="operator<=>, operator==" pattern="std::strong_ordering operator<=>"}

```cpp
template<GeoPoint P, GeoPoint Q> std::strong_ordering operator<=>(const P &a, const Q &b);
template<GeoPoint P, GeoPoint Q> bool operator==(const P &a, const Q &b);
```

Lexicographic by `(x, y)`, with `sgn`.

> [!WARNING]
> With floating-point coordinates, equality is not transitive, so sorting or deduplicating points that are closer than `geo_eps` but not equal may give unexpected results.

:::

:::function[$O(1)$]{name="dot, cross" pattern="auto dot\(const P &a"}

```cpp
template<GeoPoint P, GeoPoint Q> auto dot(const P &a, const Q &b);    // Fit<common type, 2 * Ca * Cb>
template<GeoPoint P, GeoPoint Q> auto cross(const P &a, const Q &b);
template<GeoPoint O, GeoPoint P, GeoPoint Q> auto dot(const O &o, const P &a, const Q &b);    // dot(a - o, b - o)
template<GeoPoint O, GeoPoint P, GeoPoint Q> auto cross(const O &o, const P &a, const Q &b);  // cross(a - o, b - o)
```

$a_x b_x + a_y b_y$ and $a_x b_y - a_y b_x$. `cross(a, b) > 0` iff `b` is counterclockwise from `a`. `cross(o, a, b)` is twice the signed area of the triangle $(o, a, b)$, positive if it is counterclockwise.
:::

:::function[$O(1)$]{name="dist2, dist" pattern="auto dist2\(const P &p\)"}

```cpp
template<GeoPoint P> auto dist2(const P &p);                           // |p|^2
template<GeoPoint P, GeoPoint Q> auto dist2(const P &a, const Q &b);   // |a - b|^2
template<typename F = void, GeoPoint P> auto dist(const P &p);
template<typename F = void, GeoPoint P, GeoPoint Q> auto dist(const P &a, const Q &b);
```

Squared distances are exact; `dist` takes the square root in [FloatOr](utils.hpp)`<F, T>`, i.e. `F` if given, otherwise `double` for integer coordinates. The one-argument versions are the distance from the origin.
:::

:::function[$O(1)$]{name="ori, collinear" pattern="int ori"}

```cpp
template<GeoPoint P, GeoPoint Q, GeoPoint R> int ori(const P &a, const Q &b, const R &c);   // sgn(cross(a, b, c))
template<GeoPoint P, GeoPoint Q, GeoPoint R> bool collinear(const P &a, const Q &b, const R &c);
```

`ori` is `1` if `c` is on the left of $a \to b$, `-1` on the right and `0` if collinear.
:::

:::function[$O(1)$]{name="parallel, same_direction" pattern="bool parallel\(const P"}

```cpp
template<GeoPoint P, GeoPoint Q> bool parallel(const P &a, const Q &b);        // cross is 0
template<GeoPoint P, GeoPoint Q> bool same_direction(const P &a, const Q &b);  // parallel and dot > 0
```

On vectors. A zero vector is parallel to everything but has the same direction as nothing.
:::

:::function[$O(1)$]{name="rotate90, rotate270, rotate" pattern="P rotate90"}

```cpp
template<GeoPoint P> P rotate90(const P &p);    // (-y, x), counterclockwise
template<GeoPoint P> P rotate270(const P &p);   // (y, -x), clockwise
template<std::floating_point F, GeoPoint P> Point<F> rotate(const P &p, F ang);
```

Rotation around the origin; `rotate` turns counterclockwise by `ang` radians, and its result has the type of `ang`.
:::

:::function[$O(1)$]{name="normal" pattern="auto normal"}

```cpp
template<typename F = void, GeoPoint P>
auto normal(const P &p);   // Point<FloatOr<F, T>>
```

The unit vector in the direction of `p`, i.e. normalized, not perpendicular (that is `rotate90`). `p` must not be zero.
:::

:::function[$O(1)$]{name="angle" pattern="auto angle"}

```cpp
template<typename F = void, GeoPoint P>
auto angle(const P &p);   // FloatOr<F, T>
```

`std::atan2(p.y, p.x)`, in $[-\pi, \pi]$. To sort by angle exactly, use [polar_compare](PolarAngle.hpp) instead.
:::

:::function[$O(1)$]{name="between_angle"}

```cpp
template<GeoPoint O, GeoPoint A, GeoPoint B, GeoPoint P>
bool between_angle(const O &o, const A &a, const B &b, const P &p, bool strict);
```

Whether the ray $o \to p$ lies in the angle swept counterclockwise from $o \to a$ to $o \to b$. The angle may be larger than $\pi$. If $o \to a$ and $o \to b$ point the same way, the angle is $0$, not $2\pi$.

- `strict`: `true` excludes the two boundary rays, `false` includes them.

For the interior angle at a polygon vertex, see `vertex_ray_inside` in [Polygon](Polygon.hpp).
:::

::::

:::concept{name="GeoPoint"}

```cpp
template<typename P>
concept GeoPoint = is_point<P>;   // P is some Point<T, C>
```

The points accepted by the free functions.
:::

## Examples

### Example: integer points from input

```cpp
using Pt = Point<int>;
std::vector<Pt> p(3);
std::istringstream in("0 0 4 0 0 3");
for (auto &[x, y] : p) in >> x >> y;
long long twice_area = cross(p[0], p[1], p[2]);   // 12
bool ccw = ori(p[0], p[1], p[2]) > 0;             // true
double len = dist(p[1], p[2]);                    // 5
```

### Example: which types the products get

```cpp
using Pt = Point<int>;
Pt a(1'000'000'000, -1'000'000'000), b(-1'000'000'000, 1'000'000'000);
auto d = a - b;   // Point<int, 2e9>: still fits in int
static_assert(std::same_as<decltype(d), Point<int, 2e9>>);
static_assert(std::same_as<decltype(cross(a, b)), long long>);
static_assert(std::same_as<decltype(dist2(d)), long long>);   // 8e18 < 2^63
static_assert(std::same_as<decltype(cross(Point<long long>(), Point<long long>())), __int128>);
```

### Example: a smaller bound than the type's default

Coordinates up to $10^6$ in `long long`: products stay in `long long`, and functions that need $O(C^4)$ or more compile.

```cpp
using Pt = Point<long long, 1e6>;
Pt a(1'000'000, 0), b(0, 1'000'000);
static_assert(std::same_as<decltype(cross(a, b)), long long>);
```

### Example: floating-point points

```cpp
using Pt = Point<double>;
Pt a(0.1 + 0.2, 0), b(0.3, 1e-12);
bool same = a == b;                                 // true, within geo_eps<double>
Pt r = rotate(Pt(1, 0), std::numbers::pi / 2);
bool up = r == Pt(0, 1);                            // true
```

### Example: polygon area

```cpp
using Pt = Point<int>;
std::vector<Pt> poly{ {0, 0}, {4, 0}, {4, 3}, {0, 3} };   // counterclockwise
long long twice = 0;
for (int i = 0; i < std::ssize(poly); i++)
    twice += cross(poly[i], poly[(i + 1) % std::ssize(poly)]);
// area = twice / 2 = 12, negative if clockwise
```
