---
title: Discretizer
documentation_of: ../../DataStructure/Discretizer.hpp
status: stable
---

Discretization (離散化, or coordinate compression): collect values, sort and deduplicate them, then map values to 0-indexed ids and back.

::::struct{name="Discretizer<T, Comp>"}

```cpp
template<typename T, typename Comp = std::less<>>
struct Discretizer;
```

Values are added with `add`, then `build` sorts and deduplicates them. Call `add` only before `build`, and the queries only after it; both are checked with `assert`.

- `typename T`: the value type.
- `typename Comp`: a strict weak order on `T`. Values `a` and `b` are equal when neither `comp(a, b)` nor `comp(b, a)`. With the default `std::less<>`, `T` only needs `operator<`.
- `std::vector<T> vals`: the sorted distinct values after `build`. Of equal values, an unspecified one is kept.
- `bool built`: whether `build` has been called.
- `Comp comp`: the comparator.

In the functions below, "less" and "greater" follow `comp`.

:::function{name="Discretizer"}

```cpp
explicit Discretizer(Comp comp = Comp());
explicit Discretizer(const R &r, Comp comp = Comp());
```

The constructor with a range `r` calls `add(r)` and then `build()`. Do not call `add` or `build` after it.

- `r`: any input range whose elements convert to `T`.
:::

:::function{name="add"}

```cpp
void add(const T &x);
void add(const R &r);
```

Adds a value, or every element of a range. Only before `build`.
:::

:::function[$O(n \log n)$]{name="build"}

```cpp
void build();
```

Sorts and deduplicates `vals`. Can be called only once.
:::

:::function[$O(1)$]{name="size"}

```cpp
int size() const;
```

The number of distinct values.
:::

:::function[$O(1)$]{name="operator[]" pattern="operator\[\]"}

```cpp
const T &operator[](int i) const;
```

The value with id `i`.
:::

:::function[$O(\log n)$]{name="id, contains"}

```cpp
int id(const T &x) const;
bool contains(const T &x) const;
```

`id(x)` is the id of `x`, or `-1` if it has not been added. `contains(x)` is `id(x) != -1`.
:::

:::function[$O(\log n)$]{name="lower, upper, floor_id"}

```cpp
int lower(const T &x) const;     // first id with value >= x
int upper(const T &x) const;     // first id with value > x
int floor_id(const T &x) const;  // last id with value <= x, -1 if none
```

For values that may not have been added. A range of values maps to a half-open range of ids, which is empty if no value lies in it:

- $[l, r]$ maps to `[lower(l), upper(r))`.
- $[l, r)$ maps to `[lower(l), lower(r))`.
:::

:::function[$O(k \log n)$]{name="compress"}

```cpp
std::vector<int> compress(const R &r) const;
```

The `id` of every element of `r`, where $k$ is the length of `r`; `-1` for elements that have not been added.
:::

::::

## Examples

### Example: compress an array

```cpp
std::vector<long long> a{100, -5, 100, 7};
Discretizer<long long> d(a);
std::vector<int> c = d.compress(a); // {2, 0, 2, 1}
long long v = d[c[3]]; // 7
```

### Example: values from several sources

```cpp
std::vector<std::pair<int, int>> segs{ {1, 5}, {3, 9} };
Discretizer<int> d;
for (auto [l, r] : segs) d.add(l), d.add(r);
d.build();
```

### Example: queries on values that may not exist

```cpp
Discretizer<int> d(std::vector<int>{2, 4, 4, 8});
int l = 3, r = 8;
auto [lo, hi] = std::pair(d.lower(l), d.upper(r)); // ids of values in [3, 8]: [1, 3)
int f = d.floor_id(1);   // -1
int g = d.id(5);         // -1
bool has = d.contains(5); // false
```

### Example: with a 1-indexed BIT

```cpp
std::vector<int> a{5, 1, 5, 3};
Discretizer<int> d(a);
BIT<long long> bit(d.size());
long long inversions = 0;
for (int i = 0; i < int(a.size()); i++) {
    int x = d.id(a[i]) + 1;
    inversions += i - bit.query(x);
    bit.modify(x, 1);
}
```

### Example: custom comparator

```cpp
std::vector<int> a{3, -1, 4, -3};
Discretizer<int, std::greater<>> desc(a);
std::vector<int> c = desc.compress(a); // {1, 2, 0, 3}: largest value gets id 0

auto by_abs = [](int x, int y) { return std::abs(x) < std::abs(y); };
Discretizer<int, decltype(by_abs)> d(a, by_abs);
int k = d.size(); // 3: 3 and -3 share an id
```

### Example: distinct ranks, ties broken by index

```cpp
std::vector<int> a{3, 1, 3};
Discretizer<std::pair<int, int>> d;
for (int i = 0; i < int(a.size()); i++) d.add({a[i], i});
d.build();
int r2 = d.id({a[2], 2}); // 2
```
