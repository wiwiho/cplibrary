---
title: Offset Vector
documentation_of: ../../Misc/OffsetVector.hpp
---

A `std::vector` indexed from an arbitrary, possibly negative, lower bound, e.g. a DP table `dp[-n..n]`.

::::struct{name="OffsetVector<T>"}

```cpp
template<typename T>
struct OffsetVector;
```

- `typename T`: the element type; `bool` is fine.
- `int lo`: the smallest index.
- `std::vector<T> a`: the elements; `a[i - lo]` is the element with index `i`.

`begin` and `end` are those of `a`, so it is a range of the elements from index `lo` to `hi()`, and works with `std::ranges::fill`, range `for` and so on.

:::function[$O(hi - lo)$]{name="OffsetVector"}

```cpp
OffsetVector(int _lo, int _hi, const T &v = T());
```

Indices from `_lo` to `_hi`, **both inclusive**, all set to `v`.

> [!WARNING]
> The upper bound is inclusive, unlike most ranges in this library: `OffsetVector<int> dp(-n, n)` has $2n + 1$ elements.

:::

:::function[$O(1)$]{name="hi"}

```cpp
int hi() const;
```

The largest index.
:::

:::function[$O(1)$]{name="operator[]" pattern="operator\[\]"}

```cpp
decltype(auto) operator[](this auto &self, int i);
```

The element with index `i`, for $lo \le i \le hi$; not checked.
:::

::::

## Examples

### Example: DP over a balance in [-n, n]

```cpp
std::vector<int> a{1, -1, -1, 1, 1};
int n = a.size();   // dp[b]: subsequences with sum b
OffsetVector<long long> dp(-n, n);
dp[0] = 1;
for (int x : a) {
    OffsetVector<long long> nxt(-n, n);
    for (int b = dp.lo; b <= dp.hi(); b++) if (dp[b]) {
        nxt[b] += dp[b];
        if (b + x >= -n && b + x <= n) nxt[b + x] += dp[b];
    }
    dp = nxt;
}
long long ways = dp[0];   // 10, including the empty one
```

### Example: two dimensions

```cpp
int n = 3, m = 4;
OffsetVector<OffsetVector<int>> dist(-n, n, OffsetVector<int>(-m, m, -1));
dist[0][0] = 0;
dist[-3][4] = 7;
```
