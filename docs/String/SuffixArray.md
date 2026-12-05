---
title: Suffix Array
documentation_of: ../../String/SuffixArray.hpp
status: stable
---

The suffix array of a string with its rank and LCP arrays, by SA-IS.

::::struct{name="SuffixArray"}

```cpp
struct SuffixArray;
```

There is no sentinel: `sa` is a permutation of $0, \dots, n - 1$. [SuffixTree](SuffixTree.hpp) builds the suffix tree from it.

- `int n`: the length.
- `std::vector<int> sa`: `sa[i]` is the start of the $i$-th smallest suffix.
- `std::vector<int> rank`: `rank[i]` is the position of the suffix $i$ in `sa`, `rank[sa[i]] = i`.
- `std::vector<int> lcp`: `lcp[i]` is the lcp of the suffixes `sa[i]` and `sa[i + 1]`, $n - 1$ values.

:::function{name="SuffixArray"}

```cpp
template<std::ranges::random_access_range R> requires std::integral<std::ranges::range_value_t<R>>
SuffixArray(const R &s);
```

$O(n)$ for `char`, and $O(n + K)$ time and memory for integers in $[0, K)$.

- `s`: a string of `char`, or of non-negative integers, which are used as buckets directly. Compress other values first, e.g. with [Discretizer](DataStructure/Discretizer.hpp).

> [!WARNING]
> Integers are not compressed: a large value such as $10^9$ allocates that many buckets. Negative values fail an `assert`.

:::

::::

:::function[$O(n)$]{name="sa_is"}

```cpp
std::vector<int> sa_is(const std::vector<int> &s);
```

The raw SA-IS. Its result includes the sentinel, so it starts with `s.size() - 1`.

- `s`: `s.back()` $= 0$ and every other value $\ge 1$. It uses `max(s) + 1` buckets, so keep the values small.
:::

## Examples

### Example: lcp of any two suffixes

The lcp of two suffixes is the minimum of `lcp` between their ranks, with a [SparseTable](DataStructure/SparseTable.hpp).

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

Small non-negative integers can be used directly. Compress others with [Discretizer](DataStructure/Discretizer.hpp), which keeps their order.

```cpp
std::vector<int> a{2, 0, 2, 1};
SuffixArray sa(a);
assert((sa.sa == std::vector{1, 3, 0, 2}));

std::vector<long long> b{5, -3, 1000000000000, -3};
SuffixArray sb(Discretizer<long long>(b).compress(b));
assert((sb.sa == std::vector{3, 1, 0, 2}));
```
