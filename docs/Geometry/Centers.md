---
title: Triangle Centers
documentation_of: ../../Geometry/Centers.hpp
---

The centroid, incenter, circumcenter and orthocenter of a triangle, and an exact test of whether a point is inside the circumcircle.

:::function[$O(1)$]{name="centroid"}

```cpp
template<typename F = void, GeoPoint A, GeoPoint B, GeoPoint C>
auto centroid(const A &a, const B &b, const C &c);   // Point<FloatOr<F, T>>
```

The intersection of the medians, $(a + b + c) / 3$; the sum is computed exactly first.
:::

:::function[$O(1)$]{name="incenter"}

```cpp
template<typename F = void, GeoPoint A, GeoPoint B, GeoPoint C>
auto incenter(const A &a, const B &b, const C &c);   // Point<FloatOr<F, T>>
```

The center of the inscribed circle. Its radius is $2S / (|ab| + |bc| + |ca|)$, where $2S$ is `std::abs(cross(a, b, c))`.

- `typename F`: the floating-point type of the result, see [FloatOr](utils.hpp); `double` for integer coordinates by default.
:::

:::function[$O(1)$]{name="circumcenter"}

```cpp
template<typename F = void, GeoPoint A, GeoPoint B, GeoPoint C>
auto circumcenter(const A &a, const B &b, const C &c);   // Point<FloatOr<F, T>>
```

The center of the circumscribed circle; its radius is `dist(o, a)`. The points must not be collinear. The squared lengths and the cross product are computed exactly before the division.
:::

:::function[$O(1)$]{name="orthocenter"}

```cpp
template<typename F = void, GeoPoint A, GeoPoint B, GeoPoint C>
auto orthocenter(const A &a, const B &b, const C &c);   // Point<FloatOr<F, T>>
```

The intersection of the altitudes, computed as $a + b + c - 2O$ with the circumcenter $O$. The points must not be collinear.
:::

:::function[$O(1)$]{name="point_in_circumcircle"}

```cpp
template<typename F = void, GeoPoint A, GeoPoint B, GeoPoint C, GeoPoint Q>
int point_in_circumcircle(const A &a, const B &b, const C &c, const Q &q);
```

Whether `q` is inside the circumcircle of `a`, `b`, `c`: `-1` inside, `0` on, `1` outside. Exact for integer coordinates.

- `a`, `b`, `c`: must be in counterclockwise order; clockwise order flips the sign.

The determinant is at most $16C^4$, but its intermediate sums reach $128C^4$, so it needs $C \le 2^{30} \approx 1.07 \cdot 10^9$ for integer coordinates: `Point<int>` works, `Point<long long>` needs a smaller bound than its default. The points are converted by [as_common](utils.hpp)`<F>` first, so `point_in_circumcircle<double>(a, b, c, q)` computes in floating point instead.
:::

## Examples

### Example: incircle and circumcircle

```cpp
using Pt = Point<int>;
Pt a(0, 0), b(4, 0), c(0, 3);
auto i = incenter(a, b, c);                // (1, 1)
double ri = std::abs(cross(a, b, c)) / (dist(a, b) + dist(b, c) + dist(c, a));   // 1
auto o = circumcenter(a, b, c);            // (2, 1.5)
double ro = dist(o, a);                    // 2.5
auto h = orthocenter(a, b, c);             // (0, 0)
auto g = centroid(a, b, c);                // (4/3, 1)
```

### Example: in-circle test with large coordinates

```cpp
using Pt = Point<int>;
Pt a(1'000'000'000, 0), b(0, 1'000'000'000), c(-1'000'000'000, 0);
int on = point_in_circumcircle(a, b, c, Pt(600'000'000, 800'000'000));   // 0
int in = point_in_circumcircle(a, b, c, Pt(600'000'000, 799'999'999));   // -1
```
