---
title: Palindromic Tree
documentation_of: ../../String/PalindromicTree.hpp
status: stable
---

The palindromic tree (eertree) of a string, built online: one state for every distinct palindromic substring.

::::struct{name="PalindromicTree<Next>"}

```cpp
template<TransitionTable Next> struct PalindromicTree;
```

* State $0$ has `len` $-1$ and is the root; state $1$ is the empty palindrome with `link[1]` $= 0$. So `link` is one tree rooted at $0$, and [`link_tree(pam)`](AutomatonGraph.hpp) works directly. The distinct nonempty palindromes are states $2, \dots$, `size() - 1`.
* New states are appended, so `link[v] < v` and `u > v` for every transition `v -> u`: loop over states in reverse to push values up the links.
* At most $\lvert s \rvert + 2$ states. $O(\sigma \lvert s \rvert)$ time and memory with `ArrayNext`, since every new state builds a table of size $\sigma$, and $O(\lvert s \rvert \log \sigma)$ time with `MapNext`.

- `TransitionTable Next`: the transition table, which sets the alphabet, e.g. `Lower`.
- `std::vector<Next> next`: the transitions. Every transition is stored, so `next[v].get(c)` is the same as `transition(v, c)`.
- `std::vector<int> link`: `link[v]` is the longest proper palindromic suffix, $-1$ for $0$.
- `std::vector<int> len`: the length of the palindrome, $-1$ for $0$.
- `std::vector<int> dif, slink`: `len[v] - len[link[v]]`, and the series link; see [Series links](#series-links).
- `std::vector<Char> s`: the string so far.
- `int last`: the state of the longest palindromic suffix of `s`.

> [!NOTE]
> Only one string is supported.

:::function{name="PalindromicTree"}

```cpp
PalindromicTree();
```

The tree of the empty string, with states $0$ and $1$.
:::

:::function[$O(1)$]{name="size, transition"}

```cpp
int size() const;
int transition(int v, const Char &c) const;
```

The number of states, and the transition. `transition(v, c)` is the palindrome `c + (palindrome of v) + c`; from state $0$ it is the single character `c`.
:::

:::function[amortized $O(1)$ table accesses]{name="add, insert"}

```cpp
int add(const Char &c);
std::vector<int> insert(const auto &t);
```

`add` appends `c` and returns the longest palindromic suffix. `insert` appends `t` and returns `add(c)` for each `c`.

Amortized $O(1)$ table accesses per character, plus creating a table when a new state is created: $O(\sigma)$ with `ArrayNext`.
:::

:::function[$O(\log \lvert v \rvert)$]{name="for_each_series"}

```cpp
void for_each_series(int v, auto f) const;
```

Calls `f(u, d, k)` for each series of palindromic suffixes of $v$; see below.
:::

::::

## Series links

The nonempty palindromic suffixes of a palindrome $v$ (the states $v$, `link[v]`, ..., up to $1$) split into $O(\log \lvert v \rvert)$ series whose lengths are arithmetic progressions. This is the tool for DP over all palindromic suffixes, such as palindrome partition, in $O(n \log n)$.

* `dif[v]` $=$ `len[v] - len[link[v]]`, and `slink[v]` is the first state among `link[v]`, `link[link[v]]`, ... whose `dif` differs from `dif[v]`. Both are defined for $v \ge 2$.
* `for_each_series(v, f)` calls `f(u, d, k)` for each series, longest first: the states `u`, `link[u]`, ... ($k$ of them, the last one's link is `slink[u]`), with lengths `len[u]`, `len[u] - d`, ..., `len[u] - (k - 1) d`. The next series starts at `slink[u]`.
* The standard DP keeps a value `g[u]` per series top: when it is visited at position $i$, the series is the one of `link[u]` at position $i - d$ (which was the last time `link[u]` was visited) plus the shortest palindrome, so `g[u] = dp[i - (len[u] - (k - 1) d)]`, combined with `g[link[u]]` if $k > 1$. See the example below.

## Examples

### Example: occurrences of every palindrome

```cpp
std::string s = "abaaba";
PalindromicTree<Lower> pam;
std::vector<int> lst = pam.insert(s);
std::vector<int> cnt(pam.size());
for (int v : lst) cnt[v]++;
for (int v = pam.size() - 1; v > 1; v--) cnt[pam.link[v]] += cnt[v];
int distinct = pam.size() - 2; // a, b, aa, aba, baab, abaaba
assert(distinct == 6);
```

### Example: number of palindromic suffixes at each position

The number of nonempty palindromic suffixes of a state is its depth in the link tree, minus one for state $1$.

```cpp
std::string s = "aabaa";
PalindromicTree<Lower> pam;
std::vector<int> lst = pam.insert(s);
RootedTree t = link_tree(pam);
std::vector<int> num;
for (int v : lst) num.push_back(t.dpt[v] - 1);
assert((num == std::vector{1, 2, 1, 2, 3}));
```

### Example: minimum palindrome partition

`dp[i]` is the minimum number of palindromes that `s[0, i)` splits into.

```cpp
std::string s = "abaab";
int n = s.size();
PalindromicTree<Lower> pam;
std::vector<int> dp{0}, g;
for (int i = 1; i <= n; i++) {
    int v = pam.add(s[i - 1]);
    g.resize(pam.size());
    int best = INT_MAX;
    pam.for_each_series(v, [&](int u, int d, int k) {
        g[u] = dp[i - (pam.len[u] - (k - 1) * d)];
        if (k > 1) g[u] = std::min(g[u], g[pam.link[u]]);
        best = std::min(best, g[u]);
    });
    dp.push_back(best + 1);
}
assert(dp[n] == 2); // a + baab
```
