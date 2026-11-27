---
title: Sparse Table
documentation_of: ../../DataStructure/SparseTable.hpp
---

A static range minimum query with $O(1)$ queries. It returns both the position and the value of the minimum.

```cpp
template<typename T, typename Comp = std::less<>>
struct SparseTable;
SparseTable(int n, const std::vector<T> &arr, Comp comp = Comp());
std::pair<int, T> query(int l, int r) const; // [l, r)
```

* $O(n \log n)$ time and memory to build, $O(1)$ per query.
* `query` is half-open and requires `l < r`. It returns `(index, value)`; on ties the leftmost index is returned.
* `comp` is the "less than" of the order, so `std::greater<>()` gives range maximum.
* `n >= 1` is required. `arr` is copied, so it does not need to outlive the table.

## Members

| Member | Description |
| --- | --- |
| `n`, `lg` | Size and number of levels. |
| `arr` | Copy of the array. |
| `tab[i][j]` | Index of the minimum of `[j, j + 2^i)`. |
| `comp` | The comparator. |
| `query(l, r)` | `(index, value)` of the minimum of `[l, r)`. |

## Examples

### Example: range minimum and maximum

```cpp
std::vector<int> a{3, 1, 4, 1, 5};
SparseTable<int> mn(a.size(), a);
SparseTable<int, std::greater<>> mx(a.size(), a);
auto [i, v] = mn.query(1, 4); // i = 1, v = 1
int hi = mx.query(0, 5).second; // 5
```

### Example: 1-indexed closed queries

```cpp
int n = 5;
std::vector<long long> a{2, 7, 1, 8, 2}; // a[0] is position 1
SparseTable<long long> st(n, a);
auto range_min = [&](int l, int r) { return st.query(l - 1, r).second; }; // [l, r], 1-indexed
```
