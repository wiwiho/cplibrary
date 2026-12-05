---
title: Manacher
documentation_of: ../../String/Manacher.hpp
status: stable
---

The longest palindrome at every center of a string, both odd and even.

:::function[$O(n)$]{name="manacher"}

```cpp
std::vector<int> manacher(const auto &s);
```

Returns $2n - 1$ values (none for an empty `s`). `res[i]` is the length of the longest palindrome centered at $i / 2$: at the character `s[i / 2]` for even $i$, and between `s[(i - 1) / 2]` and `s[(i + 1) / 2]` for odd $i$ (it can be $0$).

`s[l, r)` is a palindrome iff `res[l + r - 1] >= r - l`.

- `s`: any random access range compared with `==`.
:::

## Examples

### Example: palindrome queries and the longest palindrome

```cpp
std::string s = "abacaba";
auto res = manacher(s);
auto is_pal = [&](int l, int r) { return res[l + r - 1] >= r - l; }; // s[l, r), l < r
assert(is_pal(0, 7) && is_pal(1, 2) && !is_pal(0, 2));
int i = std::ranges::max_element(res) - res.begin();
int l = (i + 1 - res[i]) / 2; // the longest palindrome is s[l, l + res[i])
assert(l == 0 && res[i] == 7);
```

### Example: number of palindromic substrings

A palindrome of length $L$ at a center contains $\lceil L / 2 \rceil$ palindromes there.

```cpp
std::string s = "aaa";
long long cnt = 0;
for (int x : manacher(s)) cnt += (x + 1) / 2;
assert(cnt == 6);
```
