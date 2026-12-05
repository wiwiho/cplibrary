#pragma once

#include "FastPow.hpp"

// Deterministic Miller-Rabin for all n < 2^64
inline bool miller_rabin(std::uint64_t n) {
    if (n < 2) return false;
    for (std::uint64_t p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37})
        if (n % p == 0) return n == p;
    std::uint64_t d = n - 1;
    int s = std::countr_zero(d);
    d >>= s;
    for (std::uint64_t a : {2, 325, 9375, 28178, 450775, 9780504, 1795265022}) {
        std::uint64_t x = fast_pow_mod(a, d, n);
        if (x == 0 || x == 1 || x == n - 1) continue;
        for (int i = 1; i < s && x != n - 1; i++) x = (unsigned __int128)x * x % n;
        if (x != n - 1) return false;
    }
    return true;
}
