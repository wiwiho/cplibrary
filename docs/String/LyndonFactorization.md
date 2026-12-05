---
title: Lyndon Factorization
documentation_of: ../../String/LyndonFactorization.hpp
status: stable
---

The Lyndon factorization (Duval's algorithm) and the minimum rotation.

A Lyndon word is strictly smaller than all its proper suffixes (e.g. `aab`, `abac`, but not `aba` or `aa`). Every string is uniquely $w_0 w_1 \cdots w_{k-1}$ with each $w_i$ Lyndon and $w_0 \ge w_1 \ge \cdots \ge w_{k-1}$.

In both functions, `s` can be any random access range compared with `<`.

:::function[$O(n)$]{name="lyndon_factorization"}

```cpp
std::vector<int> lyndon_factorization(const auto &s);
```

Returns $0 = a_0 < a_1 < \dots < a_k = n$ with $w_i$ `= s[a_i, a_{i+1})`.
:::

:::function[$O(n)$]{name="min_rotation"}

```cpp
int min_rotation(const auto &s);
```

The smallest $i$ such that `s[i, n) + s[0, i)` is the smallest rotation ($0$ for an empty `s`).
:::

## Examples

### Example: factors

```cpp
std::string s = "abaabaab";
auto a = lyndon_factorization(s);
std::vector<std::string> w;
for (int i = 0; i + 1 < std::ssize(a); i++) w.push_back(s.substr(a[i], a[i + 1] - a[i]));
assert((w == std::vector<std::string>{"ab", "aab", "aab"}));
```

### Example: minimum rotation

```cpp
std::string s = "baca";
int i = min_rotation(s);
std::string r = s.substr(i) + s.substr(0, i);
assert(r == "abac");
```
