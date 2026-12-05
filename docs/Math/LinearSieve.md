---
title: Linear Sieve
documentation_of: ../../Math/LinearSieve.hpp
status: stable
---

The linear sieve: the primes up to $n$ and the least prime factor of every number up to $n$, used for primality tests and factorization of small numbers. For numbers too large to sieve, use [MillerRabin](MillerRabin.hpp) and [PollardRho](PollardRho.hpp).

::::struct{name="LinearSieve"}

- `int n`: the upper bound.
- `std::vector<int> lpf`: `lpf[x]` is the least prime factor of `x` for $2 \le x \le n$, and `lpf[0] = lpf[1] = 1`.
- `std::vector<int> primes`: the primes up to $n$ in increasing order.

:::function[$O(n)$]{name="LinearSieve"}

```cpp
LinearSieve(int n);
```

> [!NOTE]
> `lpf` takes $4(n + 1)$ bytes, e.g. 40 MB for $n = 10^7$.

:::

:::function[$O(1)$]{name="is_prime"}

```cpp
bool is_prime(int x) const;
```

Requires $0 \le x \le n$.
:::

:::function[$O(\log x)$]{name="factorize"}

```cpp
std::vector<std::pair<int, int>> factorize(int x) const;
```

The pairs (prime, exponent) of `x` in increasing order of primes; empty for `x = 1`. Requires $1 \le x \le n$.
:::

::::

## Examples

### Example: factorize every input

```cpp
LinearSieve sieve(10'000'000);
int a = 360;
for (auto [p, e] : sieve.factorize(a)) {
    // (2, 3), (3, 2), (5, 1)
}
```

### Example: Euler's totient of every number via lpf

With $p$ the least prime factor of $x$ and $y = x / p$, $\varphi(x) = \varphi(y) \cdot p$ if $p \mid y$, and $\varphi(y) \cdot (p - 1)$ otherwise.

```cpp
LinearSieve sieve(100);
std::vector<int> phi(101, 1);
for (int x = 2; x <= 100; x++) {
    int p = sieve.lpf[x], y = x / p;
    phi[x] = phi[y] * (sieve.lpf[y] == p ? p : p - 1);
}
assert(phi[72] == 24 && phi[97] == 96);
```
