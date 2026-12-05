---
title: Z Function
documentation_of: ../../String/ZFunction.hpp
status: stable
---

The Z function: the longest common prefix of a string and each of its suffixes.

:::function[$O(n)$]{name="z_function"}

```cpp
std::vector<int> z_function(const auto &s);
```

`z[i]` is the lcp of `s` and `s[i, n)`, with `z[0]` $= n$.

- `s`: any random access range compared with `==`, e.g. `std::vector<int>`.
:::

## Examples

### Example: occurrences of a pattern

Run it on `p + '#' + t` with a separator that occurs in neither; `p` occurs at `i` iff `z[n + 1 + i] >= n`.

```cpp
std::string p = "aba", t = "abababa";
int n = p.size();
auto z = z_function(p + '#' + t);
std::vector<int> pos;
for (int i = 0; i + n <= std::ssize(t); i++)
    if (z[n + 1 + i] >= n) pos.push_back(i);
assert((pos == std::vector{0, 2, 4}));
```

### Example: lcp of a pattern with every suffix of a text

Without a separator, cap the values at `n`.

```cpp
std::vector<int> p{1, 2}, t{1, 2, 1, 1};
std::vector<int> u = p;
u.insert(u.end(), t.begin(), t.end());
auto z = z_function(u);
std::vector<int> lcp;
for (int i = 0; i < std::ssize(t); i++) lcp.push_back(std::min<int>(z[p.size() + i], p.size()));
assert((lcp == std::vector{2, 0, 1, 1}));
```
