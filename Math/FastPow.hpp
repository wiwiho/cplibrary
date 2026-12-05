#pragma once

// op must be associative; b < 0 is treated as 0
template<typename T, typename Op = std::multiplies<>>
    requires requires(Op op, T x) { { op(x, x) } -> std::convertible_to<T>; }
T fast_pow(T a, std::integral auto b, Op op = Op(), T identity = T(1)) {
    T ans = std::move(identity);
    while (b > 0) {
        if (b & 1) ans = op(ans, a);
        a = op(a, a);
        b >>= 1;
    }
    return ans;
}

// a^b mod m in [0, m); m >= 1
template<std::integral T>
T fast_pow_mod(T a, std::integral auto b, T m) {
    using W = std::conditional_t<(sizeof(T) <= 4), std::uint64_t, unsigned __int128>;
    a %= m;
    if constexpr (std::is_signed_v<T>) if (a < 0) a += m;
    return fast_pow(a, b, [m](T x, T y) { return T(W(x) * W(y) % W(m)); }, T(1 % m));
}
