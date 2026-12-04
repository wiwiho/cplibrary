---
title: Rolling Hash
documentation_of: ../../String/RollingHash.hpp
---

Polynomial hashes of sequences modulo several primes at once: a hash value that supports concatenation, and prefix hashes for substring queries.

In the complexities below, $K$ is the number of moduli.

::::struct{name="HashVal<MODs...>"}

```cpp
template<int... MODs>
struct HashVal;
```

A [ModInt](Math/ModInt.hpp) for each of `MODs`, with component-wise `+`, `-`, `*`, `==` and `<=>`. Mostly used through `Hash`. `<=>` compares the residues lexicographically, so hashes can be keys of `std::set` and `std::map`. Use `std::get<i>(v)` to read component `i`.

- `int... MODs`: the moduli, at least one. They are `int`, and must be prime for `inv`.
- `static constexpr int K`: the number of moduli.
- `std::tuple<ModInt<int, MODs>...> v`: the residues.

:::function{name="HashVal" line="9-11"}

```cpp
HashVal();                               // 0
explicit HashVal(long long x);           // x modulo each mod, x may be negative
HashVal(ModInt<int, MODs>... x);
```
:::

:::function[$O(K)$]{name="zip"}

```cpp
HashVal zip(const HashVal &b, auto f) const;
```

`f` applied to each pair of components: the result has `f(std::get<i>(v), std::get<i>(b.v))` as component `i`. `+`, `-` and `*` are written with it.
:::

:::function[$O(K \log \mathrm{MOD})$]{name="inv"}

```cpp
HashVal inv() const;
```

The inverse modulo each mod. Requires every mod to be prime and every residue to be nonzero; powers of the base always are.
:::

::::

::::struct{name="Hash<base, MODs...>"}

```cpp
template<int base, int... MODs>
struct Hash;
```

The hash of a sequence $a_0, \dots, a_{\mathrm{len}-1}$: its length and $\sum_i a_i \cdot \mathrm{base}^{\mathrm{len}-1-i}$ modulo each mod. Two hashes are equal only if both the lengths and the values are, so sequences of different lengths never collide, even with elements equal to $0$.

`Hash` is a monoid under `+` (concatenation) with `Hash()` as the identity, so it can be the value of a [SegTree](DataStructure/SegmentTree.hpp) or a [Treap](DataStructure/Treap.hpp) for sequences under modification.

- `int base`: the base, $0 < \mathrm{base} < \mathrm{MOD}$ for every mod. It is fixed at compile time, so anti-hash tests are possible on judges with hacks.
- `int... MODs`: the moduli, as in `HashVal`.
- `int len`: the length of the sequence.
- `Val val`: the hash value, where `Val` is `HashVal<MODs...>`.

> [!WARNING]
> An element is taken modulo each mod, so elements that are congruent modulo every mod hash the same. Compress elements that may reach the mods first.

:::function{name="Hash" line="34-36"}

```cpp
Hash();                                // the empty sequence
explicit Hash(long long x);            // the sequence {x}
Hash(int _len, const Val &_val);
```
:::

:::function[amortized $O(K)$]{name="pw"}

```cpp
static Val pw(int k);
```

$\mathrm{base}^k$. The powers are cached in a static table shared by all hashes of the same type, which grows to $k$ on demand.
:::

:::function[$O(K)$]{name="operator+" line="37-38"}

```cpp
friend Hash operator+(const Hash &a, const Hash &b);
Hash &operator+=(const Hash &b);
```

The hash of `a` followed by `b`.
:::

::::

::::struct{name="SequenceHash<H>"}

```cpp
template<typename H>
struct SequenceHash;
```

Prefix hashes of a fixed sequence. For hashes of reversed substrings, build another one on the reversed sequence (see the palindrome example).

- `typename H`: a `Hash` type, e.g. `Hash<131, 1000000007, 998244353>`.
- `int n`: the length of the sequence.
- `std::vector<Val> pre`: `pre[i]` is the hash value of `s[0, i)`.

:::function[$O(nK)$]{name="SequenceHash"}

```cpp
explicit SequenceHash(const auto &s);
```

- `s`: a random access range whose elements convert to `long long`, e.g. `std::string` or `std::vector<int>`. It is not kept.
:::

:::function[$O(K)$]{name="get"}

```cpp
H get(int l, int r) const;
```

The hash of `s[l, r)`, for $0 \le l \le r \le n$.
:::

::::

## Examples

### Example: compare substrings and find the LCP

```cpp
using H = Hash<131, 1000000007, 998244353>;
std::string s = "abcabcab";
SequenceHash<H> h(s);
assert(h.get(0, 5) == h.get(3, 8));
auto lcp = [&](int i, int j) { // of s[i, n) and s[j, n)
    int lo = 0, hi = int(s.size()) - std::max(i, j);
    while (lo < hi) {
        int mid = (lo + hi + 1) / 2;
        if (h.get(i, i + mid) == h.get(j, j + mid)) lo = mid;
        else hi = mid - 1;
    }
    return lo;
};
assert(lcp(1, 4) == 4);
```

### Example: palindromes

`s[l, r)` reversed is `t[n - r, n - l)`, where `t` is `s` reversed.

```cpp
using H = Hash<131, 1000000007, 998244353>;
std::string s = "xabacaba", t(s.rbegin(), s.rend());
int n = int(s.size());
SequenceHash<H> hs(s), ht(t);
auto get_rev = [&](int l, int r) { return ht.get(n - r, n - l); }; // s[l, r) reversed
auto is_pal = [&](int l, int r) { return hs.get(l, r) == get_rev(l, r); };
assert(is_pal(1, 8) && !is_pal(0, 3));
assert(get_rev(4, 7) == hs.get(2, 5)); // "cab" reversed is "bac"
```

### Example: more moduli, sequences of integers

```cpp
using H = Hash<1000003, 1000000007, 1000000009, 998244353>;
std::vector<int> a{5, 0, 7, 5, 0};
SequenceHash<H> h(a);
assert(h.get(0, 2) == h.get(3, 5));
std::set<H> distinct; // hashes compare with <, so they can be keys
for (int i = 0; i < 5; i++) distinct.emplace(h.get(i, i + 1));
assert(distinct.size() == 3);
```

### Example: concatenation

A hash of a string built from pieces, without building the string.

```cpp
using H = Hash<131, 1000000007, 998244353>;
std::string s = "abcd", t = "xyz";
SequenceHash<H> hs(s), ht(t);
H x = hs.get(1, 3) + ht.get(0, 2) + H('!'); // "bc" + "xy" + "!"
H y;
for (char c : std::string("bcxy!")) y += H(c);
assert(x == y);
```

### Example: string with point updates

`Hash` is a monoid, so a [SegTree](DataStructure/SegmentTree.hpp) maintains the hashes under modification. A second tree on the reversed string answers palindrome queries.

```cpp
using H = Hash<131, 1000000007, 998244353>;
std::string s = "abcba";
int n = int(s.size());
std::vector<H> a, b;
for (int i = 0; i < n; i++) a.emplace_back(s[i]), b.emplace_back(s[n - 1 - i]);
SegTree fwd(a, std::plus<>()), bwd(b, std::plus<>());
auto is_pal = [&](int l, int r) { return fwd.query(l, r) == bwd.query(n - r, n - l); };
assert(is_pal(0, 5));
fwd.set(1, H('x')), bwd.set(n - 1 - 1, H('x')); // s = "axcba"
assert(!is_pal(0, 5) && is_pal(2, 3));
```

### Example: upward paths on a tree, with inverses

Downward paths are prefixes of root paths: `down[v] = down[parent] + Hash(c[v])`. An upward path read from `v` to its ancestor `u` is not, so store $A_v = \sum_w c_w \cdot \mathrm{base}^{\mathrm{depth}(w)}$ over the root path of `v`; the path is then $(A_v - A_{\mathrm{parent}(u)}) / \mathrm{base}^{\mathrm{depth}(u)}$. The division needs `inv`, but only to get a canonical value: to test two such paths for equality, cross multiplying by powers is enough.

```cpp
using H = Hash<131, 1000000007, 998244353>;
// a path 0 - 1 - 2 - 3 rooted at 0, with labels "abca"
std::vector<int> par{-1, 0, 1, 2}, dep{0, 1, 2, 3};
std::string c = "abca";
std::vector<H::Val> A(4);
for (int v = 0; v < 4; v++)
    A[v] = (v ? A[par[v]] : H::Val()) + H::Val(c[v]) * H::pw(dep[v]);
auto up = [&](int v, int u) { // from v up to its ancestor u
    H::Val x = A[v] - (par[u] >= 0 ? A[par[u]] : H::Val());
    return H(dep[v] - dep[u] + 1, x * H::pw(dep[u]).inv());
};
assert(up(3, 1) == H('a') + H('c') + H('b'));
```
