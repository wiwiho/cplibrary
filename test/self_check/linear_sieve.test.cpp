#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Math/LinearSieve.hpp"
#include "Math/PollardRho.hpp"

// Checks LinearSieve against trial division and PollardRho.hpp.
int main() {
    const int N = 2'000'000;
    LinearSieve sieve(N);
    std::vector<int> naive;
    for (int i = 2; i <= 100'000; i++) {
        bool ok = true;
        for (int j = 2; j * j <= i; j++)
            if (i % j == 0) ok = false;
        if (ok) naive.emplace_back(i);
        assert(sieve.is_prime(i) == ok);
    }
    assert(!sieve.is_prime(0) && !sieve.is_prime(1));
    assert(std::ranges::equal(naive, sieve.primes | std::views::take(naive.size())));
    assert(sieve.primes.size() == 148933);
    assert(sieve.factorize(1).empty());
    for (int x = 1; x <= N; x++) {
        auto f = sieve.factorize(x);
        if (x % 97 == 0 || x > N - 1000) {
            auto g = factorize(x);
            assert(std::ranges::equal(f, g, [](auto a, auto b) {
                return std::uint64_t(a.first) == b.first && a.second == b.second;
            }));
        }
        long long prod = 1;
        for (auto [p, e] : f) {
            assert(sieve.is_prime(p));
            while (e--) prod *= p;
        }
        assert(prod == x);
    }
}
