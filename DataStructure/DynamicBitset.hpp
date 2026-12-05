#pragma once

struct DynamicBitset {
    int n;
    std::vector<std::uint64_t> a; // bit i is bit i % 64 of a[i / 64]; bits >= n are 0
    explicit DynamicBitset(int _n = 0): n(_n), a((_n + 63) >> 6) {}
    DynamicBitset(int _n, std::uint64_t val): DynamicBitset(_n) {
        if (n > 0) a[0] = val;
        trim();
    }
    // as std::bitset: s[0] is the highest bit n - 1
    explicit DynamicBitset(std::string_view s, char zero = '0', char one = '1'): DynamicBitset(int(s.size())) {
        for (int i = 0; i < n; i++) {
            assert(s[i] == zero || s[i] == one);
            if (s[i] == one) set(n - 1 - i);
        }
    }
    struct Reference {
        std::uint64_t &w;
        int b;
        operator bool() const { return w >> b & 1; }
        Reference &operator=(bool v) { return w = (w & ~(1ULL << b)) | std::uint64_t(v) << b, *this; }
        Reference &operator=(const Reference &o) { return *this = bool(o); }
    };
    Reference operator[](int i) { return {a[i >> 6], i & 63}; }
    bool operator[](int i) const { return a[i >> 6] >> (i & 63) & 1; }
    bool test(int i) const { return (*this)[i]; }
    DynamicBitset &set(int i, bool v = true) { return (*this)[i] = v, *this; }
    DynamicBitset &reset(int i) { return set(i, false); }
    DynamicBitset &flip(int i) { return a[i >> 6] ^= 1ULL << (i & 63), *this; }
    DynamicBitset &set() { return std::ranges::fill(a, ~0ULL), trim(); }
    DynamicBitset &reset() { return std::ranges::fill(a, 0), *this; }
    DynamicBitset &flip() {
        for (auto &w : a) w = ~w;
        return trim();
    }
    DynamicBitset &trim() {
        if (n & 63) a.back() &= (1ULL << (n & 63)) - 1;
        return *this;
    }
    void resize(int _n) {
        n = _n;
        a.resize((n + 63) >> 6);
        trim();
    }
    int size() const { return n; }
    int count() const {
        int res = 0;
        for (auto w : a) res += std::popcount(w);
        return res;
    }
    bool any() const { return std::ranges::any_of(a, [](auto w) { return w != 0; }); }
    bool none() const { return !any(); }
    bool all() const { return count() == n; }
    std::uint64_t to_ullong() const {
        assert(find_next(63) == n);
        return a.empty() ? 0 : a[0];
    }
    // first set bit > i, or n if none
    int find_next(int i) const {
        if (++i >= n) return n;
        int k = i >> 6;
        std::uint64_t w = a[k] & ~0ULL << (i & 63);
        while (!w) {
            if (++k == std::ssize(a)) return n;
            w = a[k];
        }
        return k * 64 + std::countr_zero(w);
    }
    // last set bit < i, or -1 if none
    int find_prev(int i) const {
        if ((i = std::min(i, n) - 1) < 0) return -1;
        int k = i >> 6;
        std::uint64_t w = a[k] & ~0ULL >> (63 - (i & 63));
        while (!w) {
            if (--k < 0) return -1;
            w = a[k];
        }
        return k * 64 + 63 - std::countl_zero(w);
    }
    int find_first() const { return find_next(-1); }
    int find_last() const { return find_prev(n); }

    DynamicBitset &operator&=(const DynamicBitset &o) {
        assert(n == o.n);
        for (int i = 0; i < std::ssize(a); i++) a[i] &= o.a[i];
        return *this;
    }
    DynamicBitset &operator|=(const DynamicBitset &o) {
        assert(n == o.n);
        for (int i = 0; i < std::ssize(a); i++) a[i] |= o.a[i];
        return *this;
    }
    DynamicBitset &operator^=(const DynamicBitset &o) {
        assert(n == o.n);
        for (int i = 0; i < std::ssize(a); i++) a[i] ^= o.a[i];
        return *this;
    }
    // + and - treat the bitset as an n-bit unsigned integer, modulo 2^n
    DynamicBitset &operator+=(const DynamicBitset &o) {
        assert(n == o.n);
        std::uint64_t c = 0;
        for (int i = 0; i < std::ssize(a); i++) {
            std::uint64_t x = a[i] + o.a[i], c1 = x < a[i];
            a[i] = x + c;
            c = c1 | (a[i] < x);
        }
        return trim();
    }
    DynamicBitset &operator-=(const DynamicBitset &o) {
        assert(n == o.n);
        std::uint64_t c = 0;
        for (int i = 0; i < std::ssize(a); i++) {
            std::uint64_t x = a[i] - o.a[i], c1 = a[i] < o.a[i];
            a[i] = x - c;
            c = c1 | (x < c);
        }
        return trim();
    }
    // bit i moves to i + k
    DynamicBitset &operator<<=(int k) {
        int sz = a.size(), q = k >> 6, r = k & 63;
        if (q >= sz) return reset();
        for (int i = sz - 1; i >= q; i--) {
            a[i] = a[i - q] << r;
            if (r && i > q) a[i] |= a[i - q - 1] >> (64 - r);
        }
        std::fill(a.begin(), a.begin() + q, 0);
        return trim();
    }
    // bit i moves to i - k
    DynamicBitset &operator>>=(int k) {
        int sz = a.size(), q = k >> 6, r = k & 63;
        if (q >= sz) return reset();
        for (int i = 0; i < sz - q; i++) {
            a[i] = a[i + q] >> r;
            if (r && i + q + 1 < sz) a[i] |= a[i + q + 1] << (64 - r);
        }
        std::fill(a.end() - q, a.end(), 0);
        return *this;
    }
    friend DynamicBitset operator&(DynamicBitset l, const DynamicBitset &r) { return l &= r; }
    friend DynamicBitset operator|(DynamicBitset l, const DynamicBitset &r) { return l |= r; }
    friend DynamicBitset operator^(DynamicBitset l, const DynamicBitset &r) { return l ^= r; }
    friend DynamicBitset operator+(DynamicBitset l, const DynamicBitset &r) { return l += r; }
    friend DynamicBitset operator-(DynamicBitset l, const DynamicBitset &r) { return l -= r; }
    friend DynamicBitset operator<<(DynamicBitset l, int k) { return l <<= k; }
    friend DynamicBitset operator>>(DynamicBitset l, int k) { return l >>= k; }
    DynamicBitset operator~() const { return DynamicBitset(*this).flip(); }
    friend bool operator==(const DynamicBitset &, const DynamicBitset &) = default;

    // as std::bitset: s[0] is the highest bit n - 1
    std::string to_string(char zero = '0', char one = '1') const {
        std::string s(n, zero);
        for (int i = find_first(); i < n; i = find_next(i)) s[n - 1 - i] = one;
        return s;
    }
    friend std::ostream &operator<<(std::ostream &o, const DynamicBitset &b) { return o << b.to_string(); }
    friend std::istream &operator>>(std::istream &i, DynamicBitset &b) {
        std::string s;
        if (i >> s) b = DynamicBitset(s);
        return i;
    }
};
