---
title: Miller-Rabin
documentation_of: ../../Math/MillerRabin.hpp
status: stable
---

Deterministic primality test of 64-bit unsigned integers. For many small numbers, [LinearSieve](LinearSieve.hpp) is simpler and faster; to factorize, use [PollardRho](PollardRho.hpp).

:::function[$O(\log n)$]{name="miller_rabin"}

```cpp
bool miller_rabin(std::uint64_t n);
```

Whether `n` is prime; exact for every `n` $< 2^{64}$ (7 fixed bases).
:::

## Examples

### Example: next prime

```cpp
std::uint64_t p = 1'000'000'000'000'000'000ULL;
while (!miller_rabin(p)) p++;
assert(p == 1'000'000'000'000'000'003ULL);
```
