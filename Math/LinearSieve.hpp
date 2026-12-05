#pragma once

struct LinearSieve {
    int n;
    std::vector<int> lpf, primes; // lpf[0] = lpf[1] = 1
    LinearSieve(int _n): n(_n), lpf(_n + 1, 1) {
        for (int i = 2; i <= n; i++) {
            if (lpf[i] == 1) {
                lpf[i] = i;
                primes.emplace_back(i);
            }
            for (int p : primes) {
                if ((long long)p * i > n) break;
                lpf[p * i] = p;
                if (p == lpf[i]) break;
            }
        }
    }
    bool is_prime(int x) const {
        assert(0 <= x && x <= n);
        return x >= 2 && lpf[x] == x;
    }
    // (prime, exponent) in increasing order of primes; empty for x = 1
    std::vector<std::pair<int, int>> factorize(int x) const {
        assert(1 <= x && x <= n);
        std::vector<std::pair<int, int>> ret;
        while (x > 1) {
            int p = lpf[x], cnt = 0;
            while (x % p == 0) x /= p, cnt++;
            ret.emplace_back(p, cnt);
        }
        return ret;
    }
};
