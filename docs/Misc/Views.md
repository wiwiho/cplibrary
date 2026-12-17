---
title: Views
documentation_of: ../../Misc/Views.hpp
---

Range adaptors in the namespace `vw`, to be piped as `r | vw::...`: they pick elements by index, cut slices, and view a range cyclically, e.g. the edges of a polygon. `Cyclic` indexes a range modulo its length. The adaptors of [Combinations](Combinations.hpp) are in `vw` too.

:::function[$O(1)$ per element]{name="vw::index_into" pattern="auto index_into"}

```cpp
template<std::ranges::random_access_range R>
auto index_into(R &r);
```

An adaptor that maps each index `i` of the piped range to `r[i]`: `ids | vw::index_into(r)`. The elements are references into `r`, so they can be modified, and the view is lazy.

- `R &r`: the range to index; temporaries are rejected.

> [!WARNING]
> The view refers to `r`, so `r` must outlive it, and must not be resized while it is in use. Collect it with `vw::to_vector` to keep the elements; assigning the collected result back to `r` itself is fine.

:::

:::variable{name="vw::to_vector" pattern="auto to_vector"}

```cpp
inline constexpr auto to_vector = std::ranges::to<std::vector>();
```

`range | vw::to_vector` collects the range into a `std::vector` of its value type.
:::

:::function[$O(1)$ per element]{name="vw::slice, vw::from1" pattern="auto slice"}

```cpp
constexpr auto slice(std::ptrdiff_t l, std::ptrdiff_t r);
inline constexpr auto from1 = std::views::drop(1);
```

`r | vw::slice(l, r)` is the elements with indices in $[l, r)$, and `r | vw::from1` all elements but the first. Both are references into the range.

> [!WARNING]
> `vw::from1` goes up to the end of the range. For a 1-indexed array with more than $n + 1$ elements, such as a global `int a[MAXN]`, use `vw::slice(1, n + 1)`.

:::

:::function[$O(1)$ per element]{name="vw::cyclic_slice" pattern="auto cyclic_slice"}

```cpp
constexpr auto cyclic_slice(std::ptrdiff_t l, std::ptrdiff_t r);
```

`a | vw::cyclic_slice(l, r)` is $a_{l \bmod n}, a_{(l + 1) \bmod n}, \dots, a_{(r - 1) \bmod n}$, where $n$ is the length of `a`. It is a random access view, of references into `a` if `a` has references, and it may go around `a` several times.

- `l, r`: any integers with $l \le r$, also negative ones. $n$ must be positive unless $l = r$.

`a` is any random access range, such as a `std::vector`, a C array or `std::views::iota(0, n)`. As with the standard adaptors, an lvalue `a` is referenced and must outlive the view, while a temporary is moved into the view. This holds for `vw::rotated`, `vw::cyclic_adjacent` and [Combinations](Combinations.hpp) too.
:::

:::function[$O(1)$ per element]{name="vw::rotated" pattern="auto rotated"}

```cpp
constexpr auto rotated(std::ptrdiff_t k);
```

`a | vw::rotated(k)` is $a_k, a_{k + 1}, \dots, a_{n - 1}, a_0, \dots, a_{k - 1}$, with $k$ taken modulo $n$, so `vw::rotated(-1)` starts with the last element. `a` itself is not changed.
:::

:::function[$O(K)$ per element]{name="vw::cyclic_adjacent, vw::cyclic_pairwise" pattern="Adaptor cyclic_adjacent"}

```cpp
template<std::size_t K>
inline constexpr Adaptor cyclic_adjacent;
inline constexpr auto cyclic_pairwise = cyclic_adjacent<2>;
```

`a | vw::cyclic_adjacent<K>` is the $n$ tuples $(a_i, a_{(i + 1) \bmod n}, \dots, a_{(i + K - 1) \bmod n})$ for $i = 0, \dots, n - 1$, like `std::views::adjacent<K>` around a cycle. The tuples hold references, so they can be unpacked by `auto [p, q]` and modified. `vw::cyclic_pairwise` gives the $n$ edges of a polygon.

$n < K$ is allowed: the tuples then repeat elements.
:::

::::struct{name="Cyclic<R>"}

```cpp
template<std::ranges::random_access_range R>
struct Cyclic;
```

Wraps a range so that `c[i]` is `r[i mod n]` for every integer `i`, also a negative one: `Cyclic c(poly); c[i - 1], c[i + 1]`. `R` is deduced from the constructor. `begin` and `end` are those of `r`, so `c` is still a range.

- `typename R`: the type of the range, `const` for a constant one.
- `R &r`: the wrapped range; it must outlive `c`. Temporaries are rejected.

:::function[$O(1)$]{name="operator[]" pattern="operator\[\]"}

```cpp
decltype(auto) operator[](std::ptrdiff_t i) const;
```

A reference to `r[i mod n]`. The range must not be empty.
:::

::::

## Examples

### Example: replace points by their convex hull

```cpp
std::vector<Point<int>> pts{ {0, 0}, {2, 0}, {1, 1}, {2, 2}, {0, 2}, {1, 0} };
pts = get_convex_hull(pts) | vw::index_into(pts) | vw::to_vector;   // (0, 0), (2, 0), (2, 2), (0, 2)
```

### Example: visit selected elements without copying

```cpp
std::vector<int> a{10, 20, 30, 40};
std::vector<int> id{3, 1};
for (int &x : id | vw::index_into(a)) x = -x;   // a = {10, -20, 30, -40}
```

### Example: elements in sorted order of keys

```cpp
std::vector<std::string> name{"carol", "alice", "bob"};
std::vector<int> age{30, 25, 41};
std::vector<int> ord(name.size());
std::iota(ord.begin(), ord.end(), 0);
std::ranges::sort(ord, {}, [&](int i) { return age[i]; });
auto by_age = ord | vw::index_into(name) | vw::to_vector;   // alice, carol, bob
```

### Example: the used part of a 1-indexed array

```cpp
int n = 3;
static int a[100005]{0, 5, 6, 7};
for (int x : a | vw::slice(1, n + 1)) std::cout << x << ' ';   // 5 6 7
std::vector<int> b{0, 5, 6, 7};   // exactly n + 1 elements
int sum = std::ranges::fold_left(b | vw::from1, 0, std::plus<>());   // 18
```

### Example: edges and corners of a polygon

```cpp
std::vector<Point<int>> poly{ {0, 0}, {4, 0}, {4, 3}, {0, 3} };
long long area2 = 0;
for (auto [p, q] : poly | vw::cyclic_pairwise) area2 += cross(p, q);   // 24
int convex_corners = 0;
for (auto [p, q, r] : poly | vw::cyclic_adjacent<3>) convex_corners += ori(p, q, r) > 0;   // 4
```

### Example: the chain of vertices from i to j

```cpp
std::vector<Point<int>> poly{ {0, 0}, {4, 0}, {5, 2}, {3, 4}, {0, 3} };
int n = poly.size(), i = 3, j = 1;
auto chain = poly | vw::cyclic_slice(i, (j < i ? j + n : j) + 1) | vw::to_vector;   // (3, 4), (0, 3), (0, 0), (4, 0)
auto from_last = poly | vw::rotated(-1) | vw::to_vector;   // (0, 3), (0, 0), (4, 0), (5, 2), (3, 4)
```

### Example: neighbors of each vertex

```cpp
std::vector<Point<int>> poly{ {0, 0}, {4, 0}, {4, 3}, {0, 3} };
Cyclic c(poly);
for (int i = 0; i < int(poly.size()); i++) {
    auto prev = c[i - 1], next = c[i + 1];
    // ...
}
```
