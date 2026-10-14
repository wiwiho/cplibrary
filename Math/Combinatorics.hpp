#include "Math/Concepts.hpp"

template<Field T>
struct Combinatorics {
    vector<T> fac, invfac;
    Combinatorics(int n): fac(n + 1), invfac(n + 1) {
        fac[0] = invfac[0] = T(1);
        for (int i = 1; i <= n; i++)
            fac[i] = fac[i - 1] * T(i);
        invfac[n] = T(1) / fac[n];
        for (int i = n - 1; i >= 1; i--)
            invfac[i] = invfac[i + 1] * T(i + 1);
    }
    T C(int n, int k) {
        if (k < 0 || k > n) return T(0);
        return fac[n] * invfac[k] * invfac[n - k];
    }
    T P(int n, int k) {
        if (k < 0 || k > n) return T(0);
        return fac[n] * invfac[n - k];
    }
    T H(int n, int k) {
        return C(n + k - 1, k);
    }
};
