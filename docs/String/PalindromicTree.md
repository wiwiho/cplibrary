---
title: Palindromic Tree
documentation_of: ../../String/PalindromicTree.hpp
---

The palindromic tree (eertree) of a string, built online: one state for every distinct palindromic substring.

```cpp
template<NextTable Next> struct PalindromicTree;
PalindromicTree();
int add(const Char &c); // appends c, returns the longest palindromic suffix
std::vector<int> insert(const auto &t); // appends t, returns add(c) for each c
void for_each_series(int v, auto f) const; // f(u, d, k) for each series of palindromic suffixes of v
```

* State $0$ has `len` $-1$ and is the root; state $1$ is the empty palindrome with `link[1]` $= 0$. So `link` is one tree rooted at $0$, and [`link_tree(pam)`](AutomatonGraph.hpp.html) works directly. The distinct nonempty palindromes are states $2, \dots$, `size() - 1`.
* `go(v, c)` is the palindrome `c + (palindrome of v) + c`; from state $0$ it is the single character `c`.
* `link[v]` is the longest proper palindromic suffix. New states are appended, so `link[v] < v` and `u > v` for every transition `v -> u`: loop over states in reverse to push values up the links.
* At most $\lvert s \rvert + 2$ states. $O(\lvert s \rvert)$ amortized time with `ArrayNext` (times $O(\log \sigma)$ with `MapNext`).
* The string is stored in `s`, and `last` is the state of its longest palindromic suffix. Only one string is supported.

## Series links

The nonempty palindromic suffixes of a palindrome $v$ (the states $v$, `link[v]`, ..., up to $1$) split into $O(\log \lvert v \rvert)$ series whose lengths are arithmetic progressions. This is the tool for DP over all palindromic suffixes, such as palindrome partition, in $O(n \log n)$.

* `dif[v]` $=$ `len[v] - len[link[v]]`, and `slink[v]` is the first state among `link[v]`, `link[link[v]]`, ... whose `dif` differs from `dif[v]`. Both are defined for $v \ge 2$.
* `for_each_series(v, f)` calls `f(u, d, k)` for each series, longest first: the states `u`, `link[u]`, ... ($k$ of them, the last one's link is `slink[u]`), with lengths `len[u]`, `len[u] - d`, ..., `len[u] - (k - 1) d`. The next series starts at `slink[u]`.
* The standard DP keeps a value `g[u]` per series top: when it is visited at position $i$, the series is the one of `link[u]` at position $i - d$ (which was the last time `link[u]` was visited) plus the shortest palindrome, so `g[u] = dp[i - (len[u] - (k - 1) d)]`, combined with `g[link[u]]` if $k > 1$. See the example below.

## Members

| Member | Description |
| --- | --- |
| `next[v]` | transitions |
| `link[v]` | longest proper palindromic suffix, $-1$ for $0$ |
| `len[v]` | length of the palindrome, $-1$ for $0$ |
| `dif[v]`, `slink[v]` | `len[v] - len[link[v]]`, and the series link |
| `s`, `last` | the string so far and its longest palindromic suffix |
| `size()` | number of states |
| `add(c)`, `insert(t)` | appends characters |
| `for_each_series(v, f)` | the series of palindromic suffixes of $v$ |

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
