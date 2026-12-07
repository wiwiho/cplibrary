---
title: Monotone Dynamic Hull
documentation_of: ../../DataStructure/MonotoneDynamicHull.hpp
status: stable
---

The best candidate $i$ of $f(i, j)$ for each position $j$, when each new candidate is added at one end and dominates all the others on that side. Use it for 1D/1D DP with the quadrangle inequality (convex or concave), or for a convex hull of lines added in slope order.

::::struct{name="MonotoneDynamicHull<F, Comp, Intersect>" line="9-13"}

```cpp
struct IntersectWithBinarySearch {};

template<typename F, typename Comp = std::less<>, typename Intersect = IntersectWithBinarySearch>
    requires std::invocable<F &, int, long long> &&
            (std::same_as<Intersect, IntersectWithBinarySearch> ||
             std::convertible_to<std::invoke_result_t<Intersect &, int, int>, long long>)
struct MonotoneDynamicHull;
```

The candidates in the hull are ordered from left to right. Of two candidates $a$ left of $b$, among the positions where both are valid, $b$ is strictly better than $a$ exactly on a suffix (possibly empty or all of them). `add_right` puts a new candidate at the right end, so it must dominate every candidate in the hull in this way on the right; `add_left` puts it at the left end. Each candidate is then the best on a range of positions, kept as a deque of segments. Ties go to the left candidate.

| Situation | Add with | `Comp` |
| --- | --- | --- |
| $\min$, $f$ satisfies $f(a, c) + f(b, d) \le f(a, d) + f(b, c)$ ($a < b$, $c < d$), e.g. 1D/1D with convex cost, $a$ added first | `add_right` | `std::less<>` |
| $\min$, the reverse inequality, e.g. 1D/1D with concave cost, $a$ added first | `add_left` | `std::less<>` |
| $\max$ of lines: the new slope is the largest so far / the smallest so far | `add_right` / `add_left` | `std::greater<>` |
| $\min$ of lines: the new slope is the smallest so far / the largest so far | `add_right` / `add_left` | `std::less<>` |

A candidate can be valid on only a range $[l, r]$ of positions. Call the side at which a candidate is added its near side (`r` for `add_right`, `l` for `add_left`), and the other one its far side.

- The far side bound must not reach past those of the candidates in the hull: `add_right` needs `l` at least the `l` of each of them, and `add_left` needs `r` at most their `r`. For example, `l` nondecreasing over `add_right` calls.
- The near side bound is not restricted, and it cuts the candidates in the hull: after `add_right(i, l, r)` they are invalid after `r`, and after `add_left(i, l, r)` before `l`. If the bound keeps moving toward the near side (such as `r = i + k`), this changes nothing. If it moves away, the positions it cuts off must never be queried again, such as `j <= i` after `dp[i]` is computed.

* `typename F`: `f(i, j)` is the value of candidate `i` at position `j`, called with `int` and `long long`. Its results are compared by `Comp`.
* `typename Comp`: `comp(x, y)` tells whether value `x` is strictly better than `y`.
* `typename Intersect`: `intersect(a, b)`, for `a` left of `b`, returns the first position where `b` is strictly better than `a`, e.g. the intersection of two lines. This makes adding amortized $O(1)$. `IntersectWithBinarySearch` (the default) finds it by binary search.
* `F f`: the function.
* `long long lo, hi`: the positions $[lo, hi]$.
* `Comp comp`: the comparator.
* `Intersect intersect`: the intersection function.
* `std::deque<Seg> dq`: the segments `{i, l, r}`, from left to right.

> [!NOTE]
> `f(i, j)` is only called with `j` in $[lo, hi]$ and in the valid range of `i`, and only during `add_right` and `add_left`. For a DP, `dp[i]` must be known when `i` is added, but `f` may read it by reference.

:::function{name="MonotoneDynamicHull"}

```cpp
MonotoneDynamicHull(F f, long long lo, long long hi, Comp comp = Comp(), Intersect intersect = Intersect());
```

An empty hull on positions $[lo, hi]$. The template arguments are deduced. `lo - 1` and `hi + 1` must not overflow.

`intersect(a, b)` must agree with `f` and `comp`, including ties: on a tie `b` is not better. Only the positions where both are valid matter, so when `b` wins on all or none of them, any position before or after them works, even outside $[lo, hi]$ (e.g. `std::numeric_limits<long long>::max()` for parallel lines).

> [!WARNING]
> Round the intersection the right way. For lines $a_1 x + b_1$ left of $a_2 x + b_2$ under $\max$, the second line wins at $x > \frac{b_1 - b_2}{a_2 - a_1}$, so the answer is the floor plus one, but `/` in C++ rounds toward zero.

:::

:::function[$O(\log(hi - lo))$ or $O(1)$ amortized]{name="add_right, add_left"}

```cpp
void add_right(int i, long long l = -INF, long long r = INF);
void add_left(int i, long long l = -INF, long long r = INF);
```

Adds candidate `i` at the right or left end, valid on $[l, r]$ clamped to $[lo, hi]$ (by default all of it). `i` is any `int` id. See above for the rules on valid ranges.

Without `intersect`, each call does one binary search over positions, so the cost does not depend on the number of candidates.
:::

:::function[$O(\log n)$]{name="query"}

```cpp
int query(long long j) const;
```

The best candidate at `j`, or `-1` if no candidate is valid there. Queries can come in any order. $n$ is the number of segments.
:::

:::function[$O(1)$ amortized]{name="query_left, query_right"}

```cpp
int query_left(long long j);
int query_right(long long j);
```

The same as `query`, for monotone queries. `query_left` needs `j` nondecreasing over its calls and discards the positions left of `j`. `query_right` needs `j` nonincreasing and discards the positions right of `j`. Discarded positions must never be queried again, also with `query`. Candidates may still be added in between.
:::

::::

## Examples

### Example: 1D/1D DP with convex cost

$dp_j = \min_{0 \le i < j} dp_i + (j - i)^2 + c$. Each $i$ is valid on $[i + 1, n]$, and a later $i$ dominates on the right.

```cpp
int n = 5;
long long c = 3;
std::vector<long long> dp(n + 1);
auto f = [&](int i, long long j) { return dp[i] + (j - i) * (j - i) + c; };
MonotoneDynamicHull hull(f, 1, n);
hull.add_right(0, 1, n);
for (int j = 1; j <= n; j++) {
    dp[j] = f(hull.query_left(j), j);
    hull.add_right(j, j + 1, n);
}
```

### Example: 1D/1D DP with concave cost

$dp_j = \min_{0 \le i < j} dp_i + \sqrt{j - i}$. A later $i$ dominates on the left. Since `l = j + 1` is the near side bound, `add_left` cuts off the positions $\le j$, which are already computed.

```cpp
int n = 5;
std::vector<double> dp(n + 1);
auto f = [&](int i, long long j) { return dp[i] + std::sqrt(double(j - i)); };
MonotoneDynamicHull hull(f, 1, n);
hull.add_left(0, 1, n);
for (int j = 1; j <= n; j++) {
    dp[j] = f(hull.query_left(j), j);
    hull.add_left(j, j + 1, n);
}
```

### Example: transitions to at most k positions ahead

$dp_j = \min_{j - k \le i < j} dp_i + (j - i)^2$: each $i$ is valid on $[i + 1, i + k]$. Both bounds increase, which is allowed for `add_right`.

```cpp
int n = 6, k = 2;
std::vector<long long> dp(n + 1);
auto f = [&](int i, long long j) { return dp[i] + (j - i) * (j - i); };
MonotoneDynamicHull hull(f, 1, n);
hull.add_right(0, 1, k);
for (int j = 1; j <= n; j++) {
    dp[j] = f(hull.query_left(j), j);
    hull.add_right(j, j + 1, j + k);
}
```

### Example: min-plus convolution with a convex sequence

$c_k = \min_{i + j = k} a_i + b_j$ where $a$ is convex and $b$ is arbitrary. Each $j$ is a candidate with $f(j, k) = b_j + a_{k - j}$, valid on $[j, j + n - 1]$. Since the differences of $a$ are nondecreasing, $f(j_2, k) - f(j_1, k)$ is nonincreasing in $k$ for $j_1 < j_2$, so $j_2$ dominates on the right. This takes $O((n + m) \log(n + m))$. It does not work for a concave $a$: the far side bound would move outward.

```cpp
std::vector<long long> a{4, 1, 0, 1, 4}, b{3, 0, 5};
int n = int(a.size()), m = int(b.size());
auto f = [&](int j, long long k) { return b[j] + a[k - j]; };
MonotoneDynamicHull hull(f, 0, n + m - 2);
for (int j = 0; j < m; j++) hull.add_right(j, j, j + n - 1);
std::vector<long long> c(n + m - 1);
for (int k = 0; k <= n + m - 2; k++) c[k] = f(hull.query_left(k), k);
```

### Example: maximum of lines with slopes in increasing order

Queries at integer $x$ in $[-10^9, 10^9]$, in any order.

```cpp
std::vector<std::pair<long long, long long>> lines{ {-2, 5}, {0, 1}, {3, -4} }; // (a, b): a x + b
auto f = [&](int i, long long x) { return lines[i].first * x + lines[i].second; };
MonotoneDynamicHull hull(f, -1'000'000'000, 1'000'000'000, std::greater<>());
for (int i = 0; i < int(lines.size()); i++) hull.add_right(i);
long long y = f(hull.query(7), 7); // 17
long long z = f(hull.query(-3), -3); // 11
```

### Example: lines with O(1) intersections, from both ends

Each new slope is either the largest or the smallest so far, and the intersections are computed directly.

```cpp
std::vector<std::pair<long long, long long>> lines{ {0, 1}, {3, -4}, {-2, 5}, {5, -20} }; // (a, b): a x + b
auto f = [&](int i, long long x) { return lines[i].first * x + lines[i].second; };
auto floor_div = [](long long p, long long q) { return p / q - (p % q != 0 && (p < 0) != (q < 0)); };
// the first x where line b (the larger slope) is above line a
auto intersect = [&](int a, int b) {
    auto [a1, b1] = lines[a];
    auto [a2, b2] = lines[b];
    if (a1 == a2) return b2 > b1 ? std::numeric_limits<long long>::min() : std::numeric_limits<long long>::max();
    return floor_div(b1 - b2, a2 - a1) + 1;
};
MonotoneDynamicHull hull(f, -1'000'000'000, 1'000'000'000, std::greater<>(), intersect);
hull.add_right(0);
hull.add_right(1); // slope 3, the largest so far
hull.add_left(2);  // slope -2, the smallest so far
hull.add_right(3); // slope 5, the largest so far
long long y = f(hull.query(10), 10); // 30
long long z = f(hull.query(-3), -3); // 11
```
