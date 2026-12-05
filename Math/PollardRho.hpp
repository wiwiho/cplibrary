#pragma once

#include "MillerRabin.hpp"

// A nontrivial factor of a composite n
inline std::uint64_t pollard_rho(std::uint64_t n) {
    if (n % 2 == 0) return 2;
    const std::uint64_t M = 128;
    auto dist = [](std::uint64_t a, std::uint64_t b) { return a > b ? a - b : b - a; };
    for (std::uint64_t c = 1;; c++) {
        auto f = [&](std::uint64_t x) {
            x = (unsigned __int128)x * x % n;
            return x >= n - c ? x - (n - c) : x + c;
        };
        std::uint64_t x = 0, y = 2, ys = 2, q = 1, g = 1;
        for (std::uint64_t r = 1; g == 1; r <<= 1) {
            x = y;
            for (std::uint64_t i = 0; i < r; i++) y = f(y);
            for (std::uint64_t k = 0; k < r && g == 1; k += M) {
                ys = y;
                for (std::uint64_t i = 0; i < M && i < r - k; i++)
                    y = f(y), q = (unsigned __int128)q * dist(x, y) % n;
                g = std::gcd(q, n);
            }
        }
        if (g == n) {
            do ys = f(ys), g = std::gcd(dist(x, ys), n);
            while (g == 1);
        }
        if (g != n) return g;
    }
}

// (prime, exponent) in increasing order of primes; empty for n = 1
inline std::vector<std::pair<std::uint64_t, int>> factorize(std::uint64_t n) {
    assert(n >= 1);
    std::vector<std::uint64_t> ps;
    auto rec = [&](this auto &&self, std::uint64_t m) -> void {
        if (m == 1) return;
        if (miller_rabin(m)) return void(ps.emplace_back(m));
        std::uint64_t d = pollard_rho(m);
        self(d), self(m / d);
    };
    rec(n);
    std::ranges::sort(ps);
    std::vector<std::pair<std::uint64_t, int>> ret;
    for (auto p : ps) {
        if (ret.empty() || ret.back().first != p) ret.emplace_back(p, 0);
        ret.back().second++;
    }
    return ret;
}
