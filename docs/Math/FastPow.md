---
title: Fast Power
documentation_of: ../../Math/FastPow.hpp
status: stable
---

Exponentiation by squaring, for any associative operation, and a modular power of integers.

:::function[$O(\log b)$ ops]{name="fast_pow"}

```cpp
template<typename T, typename Op = std::multiplies<>>
    requires requires(Op op, T x) { { op(x, x) } -> std::convertible_to<T>; }
T fast_pow(T a, std::integral auto b, Op op = Op(), T identity = T(1));
```

$a \cdot a \cdots a$ ($b$ times) under `op`. It returns `identity` for $b = 0$ (so $0^0=1$).

- `typename T`: the value type, e.g. an integer, [ModInt](ModInt.hpp) or a matrix.
- `a`: the base.
- `b`: the exponent; $b < 0$ is treated as $0$.
- `Op op`: an associative binary operation on `T`. It need not be commutative.
- `T identity`: the identity of `op`. The default `T(1)` only fits multiplication of numbers; pass it explicitly for anything else.

> [!WARNING]
> With the default `op` and an integer `T`, nothing is reduced modulo anything: use `fast_pow_mod` instead.

:::

:::function[$O(\log b)$]{name="fast_pow_mod"}

```cpp
template<std::integral T>
T fast_pow_mod(T a, std::integral auto b, T m);
```

$a^b \bmod m$ in $[0, m)$, for a negative `a` too. Requires $m \ge 1$. Products are taken in `std::uint64_t` for `T` of at most 32 bits and in `unsigned __int128` otherwise, so any `m` that fits in `T` works, including `std::uint64_t` up to $2^{64} - 1$.

`a` and `m` must have the same type, e.g. `fast_pow_mod(x, n, 1'000'000'007LL)` for a `long long x`.
:::

## Examples

### Example: modular power and inverse

```cpp
const long long MOD = 1'000'000'007;
long long x = fast_pow_mod(2LL, 1'000'000'000'000LL, MOD);
long long inv3 = fast_pow_mod(3LL, MOD - 2, MOD); // MOD is prime
assert(3 * inv3 % MOD == 1);
```

### Example: matrix power

`Matrix` from [Matrix](Matrix.hpp), whose identity is not `T(1)`.

```cpp
using mint = ModInt<long long, 998244353>;
Matrix<mint> fib(2, 2);
fib[0][0] = fib[0][1] = fib[1][0] = 1;
auto f = fast_pow(fib, 90, std::multiplies<>(), Matrix<mint>::identity(2));
assert(f[0][1] == mint(2880067194370816120LL));
```

### Example: other associative operations

```cpp
std::string s = fast_pow(std::string("ab"), 3, std::plus<>(), std::string()); // "ababab"
// composing a permutation with itself k times
std::vector<int> p{1, 2, 0};
auto comp = [](const std::vector<int> &f, const std::vector<int> &g) {
    std::vector<int> h(f.size());
    for (int i = 0; i < std::ssize(f); i++) h[i] = f[g[i]];
    return h;
};
auto q = fast_pow(p, 4, comp, std::vector<int>{0, 1, 2}); // p^4 = p: {1, 2, 0}
```
