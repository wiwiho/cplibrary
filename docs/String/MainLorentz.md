---
title: Main-Lorentz
documentation_of: ../../String/MainLorentz.hpp
status: stable
---

All tandem repeats (squares $ww$) of a string, grouped, by the Main-Lorentz divide and conquer.

:::struct{name="TandemRepeats"}

```cpp
struct TandemRepeats { int l, r, len; };
```

A group of tandem repeats: `s[p, p + len) == s[p + len, p + 2 len)` for every $p \in [l, r]$.
:::

:::function[$O(n \log n)$]{name="main_lorentz"}

```cpp
std::vector<TandemRepeats> main_lorentz(const auto &s);
```

Every tandem repeat $(p, \mathit{len})$ is in exactly one group. There are $O(n \log n)$ groups, but the number of tandem repeats itself can be $\Theta(n^2)$, e.g. for `aaa...a`.

- `s`: any random access range compared with `==`.
:::

## Examples

### Example: counting tandem repeats

```cpp
std::string s = "aabaab";
long long cnt = 0;
for (auto [l, r, len] : main_lorentz(s)) cnt += r - l + 1;
assert(cnt == 3); // "aa" at 0 and 3, "aabaab" at 0
```

### Example: the shortest square starting at each position

```cpp
std::string s = "abcabcaa";
std::vector<int> best(s.size(), INT_MAX);
for (auto [l, r, len] : main_lorentz(s))
    for (int p = l; p <= r; p++) best[p] = std::min(best[p], len);
assert(best[0] == 3 && best[6] == 1 && best[7] == INT_MAX);
```

### Example: runs

For a fixed `len`, merging the groups gives the maximal intervals with period `len`. An interval found for several `len` is a run of the smallest one.

```cpp
std::string s = "aabaabaa";
auto g = main_lorentz(s);
std::ranges::sort(g, {}, [](auto &x) { return std::pair(x.len, x.l); });
std::map<std::pair<int, int>, int> runs; // [l, r) -> period
for (int i = 0; i < std::ssize(g);) {
    int p = g[i].len, l = g[i].l, r = g[i].r;
    for (i++; i < std::ssize(g) && g[i].len == p && g[i].l <= r + 1; i++) r = std::max(r, g[i].r);
    runs.try_emplace({l, r + 2 * p}, p);
}
assert(runs.at({0, 8}) == 3);
```
