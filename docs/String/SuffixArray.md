---
title: Suffix Array
documentation_of: ../../String/SuffixArray.hpp
---

The suffix array of a string with its rank and LCP arrays, by SA-IS.

```cpp
SuffixArray(const auto &s);
std::vector<int> sa_is(const std::vector<int> &s); // the raw SA-IS
```

* `s` can be any random access range compared with `<` (e.g. `std::vector<long long>`, with negative or large values): values other than `char` are compressed first, in $O(n \log n)$.
* There is no sentinel: `sa` is a permutation of $0, \dots, n - 1$.
* [SuffixTree](SuffixTree.hpp.html) builds the suffix tree from it.
* $O(n)$ for `std::string`.
* `sa_is(s)` needs `s.back()` $= 0$ and every other value $\ge 1$; it uses `max(s) + 1` buckets, so keep the values small. Its result includes the sentinel, so it starts with `s.size() - 1`.

## Members

| Member | Description |
| --- | --- |
| `n` | the length |
| `sa[i]` | start of the $i$-th smallest suffix |
| `rank[i]` | position of the suffix $i$ in `sa`, `rank[sa[i]] = i` |
| `lcp[i]` | lcp of the suffixes `sa[i]` and `sa[i + 1]`, $n - 1$ values |

## Examples

### Example: lcp of any two suffixes

The lcp of two suffixes is the minimum of `lcp` between their ranks, with a [SparseTable](../DataStructure/SparseTable.hpp.html).

```cpp
std::string s = "banana";
SuffixArray sa(s);
SparseTable<int> st(sa.n - 1, sa.lcp);
auto lcp = [&](int i, int j) { // i != j
    auto [a, b] = std::minmax(sa.rank[i], sa.rank[j]);
    return st.query(a, b).second;
};
assert(lcp(1, 3) == 3 && lcp(0, 5) == 0);
```

### Example: number of distinct substrings

```cpp
std::string s = "abab";
SuffixArray sa(s);
long long n = sa.n, cnt = n * (n + 1) / 2;
for (int x : sa.lcp) cnt -= x;
assert(cnt == 7);
```

### Example: integer strings

```cpp
std::vector<long long> a{5, -3, 1000000000000, -3};
SuffixArray sa(a);
assert((sa.sa == std::vector{3, 1, 0, 2}));
```
