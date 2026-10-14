#include "../Math/ModInt.hpp"

//(2^16)+1, 65537, 3
//7*17*(2^23)+1, 998244353, 3
//1255*(2^20)+1, 1315962881, 3
//51*(2^25)+1, 1711276033, 29
template<int MAXN, signed_integral T, auto MOD, auto RT> //MAXN must be 2^k
struct NTT {
    using modint = ModInt<T, MOD>;
    modint w[MAXN];
    NTT() {
        modint rt(RT);
        modint dw = rt.pow((MOD - 1) / MAXN);
        w[0] = T(1);
        for (int i = 1; i < MAXN; i++) w[i] = w[i - 1] * dw;
    }
    template<ranges::random_access_range R>
    void bitrev(R& a, int n) {
        static_assert(same_as<ranges::range_value_t<R>, modint>);
        int i = 0;
        for (int j = 1; j < n - 1; j++) {
            for (int k = n >> 1; (i ^= k) < k; k >>= 1);
            if (j < i) swap(a[i], a[j]);
        }
    }
    template<ranges::random_access_range R>
    void operator()(R &a, int n, bool inv = false) {
        static_assert(same_as<ranges::range_value_t<R>, modint>);
        bitrev(a, n);
        for (int L = 2; L <= n; L <<= 1) {
            int dx = MAXN / L, dl = L >> 1;
            for (int i = 0; i < n; i += L) {
                for (int j = i, x = 0; j < i + dl; j++, x += dx) {
                    modint tmp = a[j + dl] * w[x];
                    a[j + dl] = a[j] - tmp;
                    a[j] += tmp;
                }
            }
        }
        if (inv) {
            ranges::reverse(a.begin() + 1, a.begin() + n);
            modint invn = modint(n).inv();
            for (int i = 0; i < n; i++) a[i] = a[i] * invn;
        }
    }

    template<ranges::random_access_range R1, ranges::random_access_range R2>
    vector<modint> convolution(const R1& _a, const R2& _b) {
        static_assert(same_as<ranges::range_value_t<R1>, modint>);
        static_assert(same_as<ranges::range_value_t<R2>, modint>);
        int m = 1;
        int sz = ranges::ssize(_a) + ranges::ssize(_b) - 1;
        while (m < sz) m <<= 1;
        assert(m <= MAXN);
        vector<modint> a(m), b(m);
        ranges::copy(_a, a.begin());
        ranges::copy(_b, b.begin());
        operator()(a, m);
        operator()(b, m);
        for (int i = 0; i < m; i++)
            a[i] = a[i] * b[i];
        operator()(a, m, true);
        a.resize(sz);
        return a;
    }
};
