---
title: Views
documentation_of: ../../Misc/Views.hpp
---

Range adaptors to pipe the results of other templates, e.g. turn the indices returned by [get_convex_hull](Geometry/ConvexHull.hpp) into points.

:::function[$O(1)$ per element]{name="index_into"}

```cpp
template<std::ranges::random_access_range R>
auto index_into(R &r);
```

An adaptor that maps each index `i` of the piped range to `r[i]`: `ids | index_into(r)`. The elements are references into `r`, so they can be modified, and the view is lazy.

- `R &r`: the range to index; temporaries are rejected.

> [!WARNING]
> The view refers to `r`, so `r` must outlive it, and must not be resized while it is in use. Collect it with `to_vector` to keep the elements; assigning the collected result back to `r` itself is fine.

:::

:::type{name="to_vector" pattern="auto to_vector"}

```cpp
inline constexpr auto to_vector = std::ranges::to<std::vector>();
```

`range | to_vector` collects the range into a `std::vector` of its value type.
:::

## Examples

### Example: replace points by their convex hull

```cpp
std::vector<Point<int>> pts{ {0, 0}, {2, 0}, {1, 1}, {2, 2}, {0, 2}, {1, 0} };
pts = get_convex_hull(pts) | index_into(pts) | to_vector;   // (0, 0), (2, 0), (2, 2), (0, 2)
```

### Example: visit selected elements without copying

```cpp
std::vector<int> a{10, 20, 30, 40};
std::vector<int> id{3, 1};
for (int &x : id | index_into(a)) x = -x;   // a = {10, -20, 30, -40}
```

### Example: elements in sorted order of keys

```cpp
std::vector<std::string> name{"carol", "alice", "bob"};
std::vector<int> age{30, 25, 41};
std::vector<int> ord(name.size());
std::iota(ord.begin(), ord.end(), 0);
std::ranges::sort(ord, {}, [&](int i) { return age[i]; });
auto by_age = ord | index_into(name) | to_vector;   // alice, carol, bob
```
