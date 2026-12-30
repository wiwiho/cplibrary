---
title: Rounding
documentation_of: ../../Numeric/Rounding.hpp
status: stable
---

Integer division rounded down or up, correct for every combination of signs (`/` in C++ rounds toward zero).

:::function[$O(1)$]{name="ifloor, iceil"}

```cpp
auto ifloor(std::integral auto a, std::integral auto b);
auto iceil(std::integral auto a, std::integral auto b);
```

`ifloor(a, b)` is $\lfloor a / b \rfloor$ and `iceil(a, b)` is $\lceil a / b \rceil$. The result has the type of `a / b`, e.g. `long long` for an `int` and a `long long`.

- `a`: the dividend, of any sign.
- `b`: the divisor, of any sign but not `0`.

> [!WARNING]
> Do not mix a negative value with an unsigned type that `a / b` converts it to: `ifloor(-7, 2u)` is `2147483643`, not `-4`. In particular, cast `v.size()` to a signed type or use `std::ssize(v)`.

> [!NOTE]
> As with `/`, dividing the minimum value of a signed type by `-1` overflows.

:::

## Examples

### Example: negative operands

```cpp
int a = ifloor(-7, 2); // -4, while -7 / 2 is -3
int b = iceil(-7, 2);  // -3
int c = ifloor(7, -2); // -4
int d = iceil(-7, -2); // 4
```

### Example: count multiples in a range

```cpp
long long l = -10, r = 7, k = 3;
long long cnt = ifloor(r, k) - iceil(l, k) + 1; // 6: -9, -6, -3, 0, 3, 6
```

### Example: integer solutions of a linear inequality

```cpp
// a * x <= b; dividing by a negative a flips the inequality
long long a = -3, b = 7;
if (a > 0) {
    long long max_x = ifloor(b, a);
    std::cout << "x <= " << max_x << '\n';
} else if (a < 0) {
    long long min_x = iceil(b, a);
    std::cout << "x >= " << min_x << '\n'; // x >= -2
}
```

### Example: binary search over negative values

```cpp
// the smallest x in [l, r] with x * x * x >= -30
long long l = -100, r = 100;
while (l < r) {
    long long m = ifloor(l + r, 2); // (l + r) / 2 may be r when l + r < 0
    if (m * m * m >= -30) r = m;
    else l = m + 1;
}
std::cout << l << '\n'; // -3
```
