---
title: KMP
documentation_of: ../../String/KMP.hpp
status: stable
---

The failure function of a pattern, viewed as an automaton whose state is the number of matched characters.

::::struct{name="KMP<S>"}

```cpp
template<typename S = std::string> struct KMP;
```

States are $0, \dots, n$, where $n = \lvert s \rvert$. State $n$ is a full match, and `transition` from it continues as if from `link[n]`.

- `typename S`: any random access range compared with `==`, e.g. `std::vector<int>`; no alphabet is needed.
- `S s`, `int n`: the pattern and its length.
- `std::vector<int> link`: `link[i]` is the length of the longest proper border of `s[0, i)`, with `link[0]` $= -1$. Its tree is the border tree: [`link_tree(kmp)`](AutomatonGraph.hpp), rooted at $0$.

> [!TIP]
> For $O(1)$ `transition` from any state (e.g. DP over the automaton), use [`AhoCorasick<Next, true>`](AhoCorasick.hpp) with the single word $s$; its states and `link` are the same.

:::function[$O(n)$]{name="KMP"}

```cpp
KMP(const S &s);
```

:::

:::function[$O(1)$]{name="size"}

```cpp
int size() const;
```

The number of states, $n + 1$.
:::

:::function[amortized $O(1)$]{name="transition"}

```cpp
int transition(int st, const Char &c) const;
```

The state after reading `c` in state `st`. Amortized $O(1)$ when reading a text in order.
:::

:::function[$O(\lvert t \rvert)$]{name="match"}

```cpp
std::vector<int> match(const auto &t) const;
```

The starting positions of the occurrences of `s` in `t`. Requires $n \ge 1$.
:::

::::

## Examples

### Example: occurrences and the shortest period

```cpp
std::string s = "abab", t = "abababab";
KMP kmp(s);
std::vector<int> pos = kmp.match(t); // {0, 2, 4}
int period = kmp.n - kmp.link[kmp.n]; // 2
```

### Example: occurrences of every prefix

The prefix of length $i$ occurs in $s$ once for every prefix of length $j$ having it as a border, i.e. for every $j$ in the subtree of $i$ in the border tree.

```cpp
std::string s = "aabaa";
KMP kmp(s);
std::vector<int> occ(kmp.size(), 1);
occ[0] = 0;
for (int i = kmp.n; i > 0; i--) occ[kmp.link[i]] += occ[i]; // link[i] < i
// occ[1] = 4 ("a"), occ[2] = 2 ("aa")
```

### Example: longest common border of two prefixes

Borders of a prefix are its proper ancestors in the border tree.

```cpp
std::string s = "aabaabaa";
KMP kmp(s);
RootedTree t = link_tree(kmp);
SparseTableLCA lca(t);
auto common_border = [&](int p, int q) { return lca.lca(kmp.link[p], kmp.link[q]); };
assert(common_border(5, 8) == 2);
```
