#pragma once

// The header contains a lot of AI-generated unreviewed code!!!

// signed integer of 64 * N bits in two's complement, overflow wraps around
// division truncates toward zero like built-in integers
template<int N>
struct BigInt {
    static_assert(N >= 1);
    using u64 = unsigned long long;
    using u128 = unsigned __int128;
    static constexpr u64 TEN19 = 10000000000000000000ULL;

    std::array<u64, N> a{}; // little endian

    constexpr BigInt() {}
    constexpr BigInt(__int128 x) {
        a[0] = u64(x);
        if constexpr (N > 1) a[1] = u64(x >> 64);
        for (int i = 2; i < N; i++) a[i] = x < 0 ? ~0ULL : 0;
    }
    // sign-extended or truncated
    template<int M>
    explicit(M > N) constexpr BigInt(const BigInt<M> &x) {
        for (int i = 0; i < N; i++) a[i] = i < M ? x.a[i] : x.negative() ? ~0ULL : 0;
    }
    // optional sign followed by digits
    explicit constexpr BigInt(std::string_view s) {
        bool neg = !s.empty() && s[0] == '-';
        if (!s.empty() && (s[0] == '-' || s[0] == '+')) s.remove_prefix(1);
        for (std::size_t i = 0; i < s.size();) {
            u64 x = 0, p = 1;
            for (int k = 0; k < 19 && i < s.size(); k++, i++) x = x * 10 + (s[i] - '0'), p *= 10;
            mul_add_small(p, x);
        }
        if (neg) *this = -*this;
    }

    constexpr bool negative() const { return a[N - 1] >> 63; }
    // number of limbs ignoring leading zeros, viewed as unsigned
    constexpr int len() const {
        int n = N;
        while (n > 0 && !a[n - 1]) n--;
        return n;
    }
    // viewed as unsigned: *this = *this * m + c
    constexpr void mul_add_small(u64 m, u64 c) {
        for (int i = 0; i < N; i++) {
            u128 t = u128(a[i]) * m + c;
            a[i] = u64(t), c = u64(t >> 64);
        }
    }
    // viewed as unsigned: *this /= d, returns the remainder
    constexpr u64 div_small(u64 d) {
        u128 r = 0;
        for (int i = len() - 1; i >= 0; i--) {
            r = r << 64 | a[i];
            a[i] = u64(r / d), r %= d;
        }
        return u64(r);
    }

    explicit constexpr operator bool() const { return len() > 0; }
    // truncated to the lowest 128 bits first
    template<typename I> requires std::integral<I> || std::same_as<I, __int128> || std::same_as<I, u128>
    explicit constexpr operator I() const {
        if constexpr (N == 1) return I((long long)a[0]);
        else return I(__int128(u128(a[1]) << 64 | a[0]));
    }
    template<std::floating_point F>
    explicit constexpr operator F() const {
        BigInt x = abs(*this);
        F r = 0;
        for (int i = N - 1; i >= 0; i--) r = r * F(18446744073709551616.0) + F(x.a[i]);
        return negative() ? -r : r;
    }

    constexpr BigInt operator+() const { return *this; }
    constexpr BigInt operator-() const { return ++~*this; }
    constexpr BigInt operator~() const {
        BigInt r;
        for (int i = 0; i < N; i++) r.a[i] = ~a[i];
        return r;
    }
    friend constexpr BigInt abs(const BigInt &x) { return x.negative() ? -x : x; }

    constexpr BigInt &operator++() {
        for (int i = 0; i < N && !++a[i]; i++);
        return *this;
    }
    constexpr BigInt &operator--() {
        for (int i = 0; i < N && !a[i]--; i++);
        return *this;
    }
    constexpr BigInt operator++(int) { BigInt r = *this; ++*this; return r; }
    constexpr BigInt operator--(int) { BigInt r = *this; --*this; return r; }

    constexpr BigInt &operator+=(const BigInt &b) {
        u64 c = 0;
        for (int i = 0; i < N; i++) {
            u128 t = u128(a[i]) + b.a[i] + c;
            a[i] = u64(t), c = u64(t >> 64);
        }
        return *this;
    }
    constexpr BigInt &operator-=(const BigInt &b) {
        u64 c = 0;
        for (int i = 0; i < N; i++) {
            u128 t = u128(a[i]) - b.a[i] - c;
            a[i] = u64(t), c = u64(t >> 64) & 1;
        }
        return *this;
    }
    // fixed loop bounds are faster than skipping zero limbs since they can be unrolled
    friend constexpr BigInt operator*(const BigInt &x, const BigInt &y) {
        BigInt r;
        for (int i = 0; i < N; i++) {
            u64 c = 0;
            for (int j = 0; i + j < N; j++) {
                u128 t = u128(x.a[i]) * y.a[j] + r.a[i + j] + c;
                r.a[i + j] = u64(t), c = u64(t >> 64);
            }
        }
        return r;
    }

    // u, v viewed as unsigned, v != 0 (Knuth's algorithm D)
    static constexpr std::pair<BigInt, BigInt> udivmod(const BigInt &u, const BigInt &v) {
        int m = u.len(), n = v.len();
        assert(n > 0);
        BigInt q, r;
        if (m < n) return {q, u};
        if (n == 1) {
            q = u, r.a[0] = q.div_small(v.a[0]);
            return {q, r};
        }
        int s = std::countl_zero(v.a[n - 1]);
        auto hi = [&](u64 x) { return s ? x >> (64 - s) : 0; };
        std::array<u64, N + 1> un{};
        std::array<u64, N> vn{};
        for (int i = 0; i < n; i++) vn[i] = v.a[i] << s | (i ? hi(v.a[i - 1]) : 0);
        for (int i = 0; i < m; i++) un[i] = u.a[i] << s | (i ? hi(u.a[i - 1]) : 0);
        un[m] = hi(u.a[m - 1]);
        for (int j = m - n; j >= 0; j--) {
            u128 num = u128(un[j + n]) << 64 | un[j + n - 1];
            u128 qh = num / vn[n - 1], rh = num % vn[n - 1];
            while (qh >> 64 || qh * vn[n - 2] > (rh << 64 | un[j + n - 2])) {
                qh--, rh += vn[n - 1];
                if (rh >> 64) break;
            }
            u64 mc = 0, bc = 0;
            for (int i = 0; i < n; i++) {
                u128 p = qh * vn[i] + mc;
                mc = u64(p >> 64);
                u128 t = u128(un[i + j]) - u64(p) - bc;
                un[i + j] = u64(t), bc = u64(t >> 64) & 1;
            }
            u128 t = u128(un[j + n]) - mc - bc;
            un[j + n] = u64(t);
            if (t >> 64) { // qh was one too large
                qh--;
                u64 c = 0;
                for (int i = 0; i < n; i++) {
                    u128 w = u128(un[i + j]) + vn[i] + c;
                    un[i + j] = u64(w), c = u64(w >> 64);
                }
                un[j + n] += c;
            }
            q.a[j] = u64(qh);
        }
        for (int i = 0; i < n; i++) r.a[i] = un[i] >> s | (s ? un[i + 1] << (64 - s) : 0);
        return {q, r};
    }
    static constexpr std::pair<BigInt, BigInt> divmod(const BigInt &x, const BigInt &y) {
        auto [q, r] = udivmod(abs(x), abs(y));
        return {x.negative() != y.negative() ? -q : q, x.negative() ? -r : r};
    }

    constexpr BigInt &operator*=(const BigInt &b) { return *this = *this * b; }
    constexpr BigInt &operator/=(const BigInt &b) { return *this = divmod(*this, b).first; }
    constexpr BigInt &operator%=(const BigInt &b) { return *this = divmod(*this, b).second; }
    friend constexpr BigInt operator+(BigInt x, const BigInt &y) { return x += y; }
    friend constexpr BigInt operator-(BigInt x, const BigInt &y) { return x -= y; }
    friend constexpr BigInt operator/(const BigInt &x, const BigInt &y) { return divmod(x, y).first; }
    friend constexpr BigInt operator%(const BigInt &x, const BigInt &y) { return divmod(x, y).second; }

    constexpr BigInt &operator&=(const BigInt &b) {
        for (int i = 0; i < N; i++) a[i] &= b.a[i];
        return *this;
    }
    constexpr BigInt &operator|=(const BigInt &b) {
        for (int i = 0; i < N; i++) a[i] |= b.a[i];
        return *this;
    }
    constexpr BigInt &operator^=(const BigInt &b) {
        for (int i = 0; i < N; i++) a[i] ^= b.a[i];
        return *this;
    }
    friend constexpr BigInt operator&(BigInt x, const BigInt &y) { return x &= y; }
    friend constexpr BigInt operator|(BigInt x, const BigInt &y) { return x |= y; }
    friend constexpr BigInt operator^(BigInt x, const BigInt &y) { return x ^= y; }

    // 0 <= k < 64 * N
    friend constexpr BigInt operator<<(const BigInt &x, int k) {
        BigInt r;
        int w = k / 64, b = k % 64;
        for (int i = N - 1; i >= w; i--)
            r.a[i] = x.a[i - w] << b | (b && i > w ? x.a[i - w - 1] >> (64 - b) : 0);
        return r;
    }
    // arithmetic shift, 0 <= k < 64 * N
    friend constexpr BigInt operator>>(const BigInt &x, int k) {
        BigInt r;
        int w = k / 64, b = k % 64;
        auto get = [&](int i) { return i < N ? x.a[i] : x.negative() ? ~0ULL : 0; };
        for (int i = 0; i < N; i++)
            r.a[i] = get(i + w) >> b | (b ? get(i + w + 1) << (64 - b) : 0);
        return r;
    }
    constexpr BigInt &operator<<=(int k) { return *this = *this << k; }
    constexpr BigInt &operator>>=(int k) { return *this = *this >> k; }

    friend constexpr bool operator==(const BigInt &, const BigInt &) = default;
    friend constexpr std::strong_ordering operator<=>(const BigInt &x, const BigInt &y) {
        if (x.a[N - 1] != y.a[N - 1]) return (long long)x.a[N - 1] <=> (long long)y.a[N - 1];
        for (int i = N - 2; i >= 0; i--)
            if (x.a[i] != y.a[i]) return x.a[i] <=> y.a[i];
        return std::strong_ordering::equal;
    }

    constexpr std::string to_string() const {
        BigInt x = abs(*this);
        std::string s;
        while (true) {
            u64 r = x.div_small(TEN19);
            bool last = !x;
            for (int i = 0; i < 19 && (!last || r); i++) s += char('0' + r % 10), r /= 10;
            if (last) break;
        }
        if (s.empty()) s = "0";
        if (negative()) s += '-';
        std::ranges::reverse(s);
        return s;
    }
    friend std::istream &operator>>(std::istream &i, BigInt &x) {
        std::string s;
        i >> s;
        x = BigInt(s);
        return i;
    }
    friend std::ostream &operator<<(std::ostream &o, const BigInt &x) { return o << x.to_string(); }
};
