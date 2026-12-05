---
title: Dynamic Bitset
documentation_of: ../../DataStructure/DynamicBitset.hpp
status: stable
---

A bitset whose size is chosen at run time. It is used like `std::bitset`, with the same string order, plus `find_next` and friends (GCC's `_Find_next` family), `resize`, and `+` / `-` as $n$-bit integers.

::::struct{name="DynamicBitset"}

- `int n`: the number of bits.
- `std::vector<std::uint64_t> a`: the words; bit `i` is bit `i % 64` of `a[i / 64]`. Bits $\ge n$ of the last word are always $0$; call `trim()` after writing to `a` directly.

> [!WARNING]
> As in `std::bitset`, strings put the highest bit first: `s[0]` is bit $n - 1$ and `s[n - 1]` is bit $0$, for the constructor, `to_string` and `>>` / `<<` on streams. For input where `s[j]` means column `j` (e.g. a row of a 0/1 grid), reverse the string or set the bits in a loop.

:::function[$O(n / w)$]{name="DynamicBitset"}

```cpp
explicit DynamicBitset(int n = 0);
DynamicBitset(int n, std::uint64_t val);
explicit DynamicBitset(std::string_view s, char zero = '0', char one = '1');
```

All zeros; the low bits of `val` (truncated to $n$ bits); or $n = |s|$ with bit `i` set iff `s[n - 1 - i] == one`. Every character of `s` must be `zero` or `one` (checked with `assert`; `std::bitset` throws).
:::

:::function[$O(1)$]{name="operator[], test, set, reset, flip" pattern="Reference operator\[\]"}

```cpp
Reference operator[](int i);
bool operator[](int i) const;
bool test(int i) const;
DynamicBitset &set(int i, bool v = true);
DynamicBitset &reset(int i);
DynamicBitset &flip(int i);
```

No bounds check. The non-const `operator[]` returns a proxy, so `b[i] = true` and `b[i] = c[j]` work.
:::

:::function[$O(n / w)$]{name="set, reset, flip" pattern="DynamicBitset &set\(\) "}

```cpp
DynamicBitset &set();
DynamicBitset &reset();
DynamicBitset &flip();
```

On all bits.
:::

:::function[$O(n / w)$]{name="size, count, any, none, all, to_ullong" pattern="int size"}

```cpp
int size() const;
int count() const;
bool any() const;
bool none() const;
bool all() const;
std::uint64_t to_ullong() const;
```

`to_ullong` requires every bit $\ge 64$ to be $0$ (checked with `assert`).
:::

:::function[$O(n / w)$]{name="resize"}

```cpp
void resize(int n);
```

New bits are $0$.
:::

:::function[$O(n / w)$]{name="find_next, find_prev, find_first, find_last" pattern="int find_next"}

```cpp
int find_next(int i) const; // first set bit > i, or n
int find_prev(int i) const; // last set bit < i, or -1
int find_first() const;     // find_next(-1)
int find_last() const;      // find_prev(n)
```

Any `i` is allowed, e.g. `find_next(-1)` and `find_prev(n)`. Time is proportional to the distance to the found bit.
:::

:::function[$O(n / w)$]{name="operator&, operator|, operator^, operator~" pattern="operator&="}

```cpp
DynamicBitset &operator&=(const DynamicBitset &o); // also |=, ^=
DynamicBitset operator&(DynamicBitset l, const DynamicBitset &r); // also |, ^
DynamicBitset operator~() const;
```

The sizes must be equal (checked with `assert`).
:::

:::function[$O(n / w)$]{name="operator+, operator-" pattern="operator\+="}

```cpp
DynamicBitset &operator+=(const DynamicBitset &o); // also -=
DynamicBitset operator+(DynamicBitset l, const DynamicBitset &r); // also -
```

Adds or subtracts as $n$-bit unsigned integers with bit $0$ the least significant, modulo $2^n$. The sizes must be equal.
:::

:::function[$O(n / w)$]{name="operator<<, operator>>" pattern="operator<<="}

```cpp
DynamicBitset &operator<<=(int k); // bit i moves to i + k
DynamicBitset &operator>>=(int k); // bit i moves to i - k
DynamicBitset operator<<(DynamicBitset l, int k); // also >>
```

Bits moved out of $[0, n)$ are dropped, as in `std::bitset`. Requires $k \ge 0$.
:::

:::function[$O(n / w)$]{name="operator==, to_string, operator<<, operator>>" pattern="operator=="}

```cpp
friend bool operator==(const DynamicBitset &, const DynamicBitset &);
std::string to_string(char zero = '0', char one = '1') const;
friend std::ostream &operator<<(std::ostream &o, const DynamicBitset &b);
friend std::istream &operator>>(std::istream &i, DynamicBitset &b);
```

`>>` reads one token and resizes `b` to its length (`std::bitset` reads at most $N$ characters instead).
:::

::::

## Examples

### Example: read a 0/1 grid

`s[j]` is column `j`, so set the bits one by one rather than `in >> row`.

```cpp
int n = 2, m = 4;
std::istringstream in("0010\n1011");
std::vector<DynamicBitset> g(n, DynamicBitset(m));
for (auto &row : g) {
    std::string s;
    in >> s;
    for (int j = 0; j < m; j++) row[j] = s[j] == '1';
}
bool b = g[0][2]; // true
```

### Example: iterate over set bits

```cpp
DynamicBitset b(7, 0b0011010);
std::vector<int> ones;
for (int i = b.find_first(); i < b.size(); i = b.find_next(i)) ones.emplace_back(i); // {1, 3, 4}
```

### Example: subset sum

```cpp
std::vector<int> w{3, 5, 7};
int s = 15;
DynamicBitset dp(s + 1);
dp.set(0);
for (int x : w) dp |= dp << x;
bool ok = dp[12]; // 5 + 7
```

### Example: bit-parallel LCS

`+` and `-` carry across words, which the standard bit-parallel LCS needs.

```cpp
std::string s = "abcbdab", t = "bdcaba";
int m = s.size();
std::array<DynamicBitset, 26> match;
match.fill(DynamicBitset(m));
for (int i = 0; i < m; i++) match[s[i] - 'a'].set(i);
DynamicBitset row(m);
for (char c : t) {
    DynamicBitset x = row | match[c - 'a'], y = row << 1;
    y.set(0);
    row = x & (x ^ (x - y));
}
int lcs = row.count(); // 4
```
