---
title: Suffix Tree
documentation_of: ../../String/SuffixTree.hpp
---

The suffix tree of a string, built from its [SuffixArray](SuffixArray.hpp.html).

```cpp
SuffixTree(const SuffixArray &sa);
```

* It is the compressed trie of all suffixes, where every suffix also ends at a node (no terminator is added, so a suffix that is a prefix of another one is an internal node). The nodes are the root, the suffixes, and the substrings followed by at least two distinct characters.
* It is exactly the link tree of the [SuffixAutomaton](SuffixAutomaton.hpp.html) of the reversed string, with the same `len`. SA-IS does not depend on the alphabet size, so this is faster when only the tree is needed, especially for large alphabets.
* $O(n)$ after the suffix array, at most $2n$ nodes. Node $0$ is the root; nodes are not in topological order, so use `RootedTree::from_parents(st.par)` for traversals.

## Members

| Member | Description |
| --- | --- |
| `par[v]` | parent, $-1$ for the root |
| `len[v]` | length of the string of $v$ |
| `lo[v]`, `hi[v]` | the suffixes in the subtree of $v$ are `sa[lo[v], hi[v])` |
| `suf[i]` | node of the suffix starting at $i$ |
| `size()` | number of nodes |

The string of $v$ is `s[sa[lo[v]], sa[lo[v]] + len[v])`, and it occurs `hi[v] - lo[v]` times. The edge to $v$ holds the strings with lengths in `(len[par[v]], len[v]]`.

## Examples

### Example: occurrences of every node

```cpp
std::string s = "abab";
SuffixArray sa(s);
SuffixTree st(sa);
for (int v = 1; v < st.size(); v++) {
    std::string t = s.substr(sa.sa[st.lo[v]], st.len[v]);
    int occ = st.hi[v] - st.lo[v];
    if (t == "ab") assert(occ == 2);
}
```

### Example: tree DP on the suffix tree

The longest substring occurring at least $k$ times, with the tree templates.

```cpp
std::vector<int> s{3, 1, 3, 1, 3, 2};
int k = 2;
SuffixArray sa(s);
SuffixTree st(sa);
RootedTree t = RootedTree::from_parents(st.par);
int best = 0;
t.pre_dfs([&](int v, int) { if (st.hi[v] - st.lo[v] >= k) best = std::max(best, st.len[v]); });
assert(best == 3); // 3 1 3
```

### Example: lcp of two suffixes as an LCA

The lcp of suffixes $i$ and $j$ is the `len` of the LCA of their nodes.

```cpp
std::string s = "banana";
SuffixArray sa(s);
SuffixTree st(sa);
RootedTree t = RootedTree::from_parents(st.par);
SparseTableLCA lca(t);
auto lcp = [&](int i, int j) { return st.len[lca.lca(st.suf[i], st.suf[j])]; };
assert(lcp(1, 3) == 3 && lcp(0, 5) == 0);
```
