---
title: Pollard's Rho
documentation_of: ../../Math/PollardRho.hpp
status: stable
---

Factorization of 64-bit unsigned integers by Pollard's rho (Brent's variant). It includes [MillerRabin](MillerRabin.hpp), so `miller_rabin` is available too. For many small numbers, [LinearSieve](LinearSieve.hpp) is simpler and faster.

:::function[$O(n^{1/4})$ expected]{name="pollard_rho"}

```cpp
std::uint64_t pollard_rho(std::uint64_t n);
```

A nontrivial factor of `n`, not necessarily prime.

> [!WARNING]
> `n` must be composite; on a prime it never returns.

:::

:::function[$O(n^{1/4} \log n)$ expected]{name="factorize"}

```cpp
std::vector<std::pair<std::uint64_t, int>> factorize(std::uint64_t n);
```

The pairs (prime, exponent) of `n` in increasing order of primes; empty for `n = 1`. Requires `n` $\ge 1$.
:::

## Examples

### Example: primality and factorization

```cpp
bool p = miller_rabin(1'000'000'007);                  // true
auto f = factorize(1'000'000'016'000'000'063ULL);      // {(1000000007, 1), (1000000009, 1)}
```

### Example: all divisors

```cpp
std::vector<std::uint64_t> divs{1};
for (auto [p, e] : factorize(720)) {
    int sz = divs.size();
    std::uint64_t pk = 1;
    for (int k = 1; k <= e; k++) {
        pk *= p;
        for (int i = 0; i < sz; i++) divs.emplace_back(divs[i] * pk);
    }
}
assert(divs.size() == 30); // not sorted
```
