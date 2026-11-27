---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/library_checker/sample/many_aplusb_128bit.test.cpp
    title: test/library_checker/sample/many_aplusb_128bit.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Numeric/BigInt.hpp\"\n\n// The header contains a lot of\
    \ AI-generated unreviewed code!!!\n\n// signed integer of 64 * N bits in two's\
    \ complement, overflow wraps around\n// division truncates toward zero like built-in\
    \ integers\ntemplate<int N>\nstruct BigInt {\n    static_assert(N >= 1);\n   \
    \ using u64 = unsigned long long;\n    using u128 = unsigned __int128;\n    static\
    \ constexpr u64 TEN19 = 10000000000000000000ULL;\n\n    std::array<u64, N> a{};\
    \ // little endian\n\n    constexpr BigInt() {}\n    constexpr BigInt(__int128\
    \ x) {\n        a[0] = u64(x);\n        if constexpr (N > 1) a[1] = u64(x >> 64);\n\
    \        for (int i = 2; i < N; i++) a[i] = x < 0 ? ~0ULL : 0;\n    }\n    //\
    \ sign-extended or truncated\n    template<int M>\n    explicit(M > N) constexpr\
    \ BigInt(const BigInt<M> &x) {\n        for (int i = 0; i < N; i++) a[i] = i <\
    \ M ? x.a[i] : x.negative() ? ~0ULL : 0;\n    }\n    // optional sign followed\
    \ by digits\n    explicit constexpr BigInt(std::string_view s) {\n        bool\
    \ neg = !s.empty() && s[0] == '-';\n        if (!s.empty() && (s[0] == '-' ||\
    \ s[0] == '+')) s.remove_prefix(1);\n        for (std::size_t i = 0; i < s.size();)\
    \ {\n            u64 x = 0, p = 1;\n            for (int k = 0; k < 19 && i <\
    \ s.size(); k++, i++) x = x * 10 + (s[i] - '0'), p *= 10;\n            mul_add_small(p,\
    \ x);\n        }\n        if (neg) *this = -*this;\n    }\n\n    constexpr bool\
    \ negative() const { return a[N - 1] >> 63; }\n    // number of limbs ignoring\
    \ leading zeros, viewed as unsigned\n    constexpr int len() const {\n       \
    \ int n = N;\n        while (n > 0 && !a[n - 1]) n--;\n        return n;\n   \
    \ }\n    // viewed as unsigned: *this = *this * m + c\n    constexpr void mul_add_small(u64\
    \ m, u64 c) {\n        for (int i = 0; i < N; i++) {\n            u128 t = u128(a[i])\
    \ * m + c;\n            a[i] = u64(t), c = u64(t >> 64);\n        }\n    }\n \
    \   // viewed as unsigned: *this /= d, returns the remainder\n    constexpr u64\
    \ div_small(u64 d) {\n        u128 r = 0;\n        for (int i = len() - 1; i >=\
    \ 0; i--) {\n            r = r << 64 | a[i];\n            a[i] = u64(r / d), r\
    \ %= d;\n        }\n        return u64(r);\n    }\n\n    explicit constexpr operator\
    \ bool() const { return len() > 0; }\n    // truncated to the lowest 128 bits\
    \ first\n    template<typename I> requires std::integral<I> || std::same_as<I,\
    \ __int128> || std::same_as<I, u128>\n    explicit constexpr operator I() const\
    \ {\n        if constexpr (N == 1) return I((long long)a[0]);\n        else return\
    \ I(__int128(u128(a[1]) << 64 | a[0]));\n    }\n    template<std::floating_point\
    \ F>\n    explicit constexpr operator F() const {\n        BigInt x = abs(*this);\n\
    \        F r = 0;\n        for (int i = N - 1; i >= 0; i--) r = r * F(18446744073709551616.0)\
    \ + F(x.a[i]);\n        return negative() ? -r : r;\n    }\n\n    constexpr BigInt\
    \ operator+() const { return *this; }\n    constexpr BigInt operator-() const\
    \ { return ++~*this; }\n    constexpr BigInt operator~() const {\n        BigInt\
    \ r;\n        for (int i = 0; i < N; i++) r.a[i] = ~a[i];\n        return r;\n\
    \    }\n    friend constexpr BigInt abs(const BigInt &x) { return x.negative()\
    \ ? -x : x; }\n\n    constexpr BigInt &operator++() {\n        for (int i = 0;\
    \ i < N && !++a[i]; i++);\n        return *this;\n    }\n    constexpr BigInt\
    \ &operator--() {\n        for (int i = 0; i < N && !a[i]--; i++);\n        return\
    \ *this;\n    }\n    constexpr BigInt operator++(int) { BigInt r = *this; ++*this;\
    \ return r; }\n    constexpr BigInt operator--(int) { BigInt r = *this; --*this;\
    \ return r; }\n\n    constexpr BigInt &operator+=(const BigInt &b) {\n       \
    \ u64 c = 0;\n        for (int i = 0; i < N; i++) {\n            u128 t = u128(a[i])\
    \ + b.a[i] + c;\n            a[i] = u64(t), c = u64(t >> 64);\n        }\n   \
    \     return *this;\n    }\n    constexpr BigInt &operator-=(const BigInt &b)\
    \ {\n        u64 c = 0;\n        for (int i = 0; i < N; i++) {\n            u128\
    \ t = u128(a[i]) - b.a[i] - c;\n            a[i] = u64(t), c = u64(t >> 64) &\
    \ 1;\n        }\n        return *this;\n    }\n    // fixed loop bounds are faster\
    \ than skipping zero limbs since they can be unrolled\n    friend constexpr BigInt\
    \ operator*(const BigInt &x, const BigInt &y) {\n        BigInt r;\n        for\
    \ (int i = 0; i < N; i++) {\n            u64 c = 0;\n            for (int j =\
    \ 0; i + j < N; j++) {\n                u128 t = u128(x.a[i]) * y.a[j] + r.a[i\
    \ + j] + c;\n                r.a[i + j] = u64(t), c = u64(t >> 64);\n        \
    \    }\n        }\n        return r;\n    }\n\n    // u, v viewed as unsigned,\
    \ v != 0 (Knuth's algorithm D)\n    static constexpr std::pair<BigInt, BigInt>\
    \ udivmod(const BigInt &u, const BigInt &v) {\n        int m = u.len(), n = v.len();\n\
    \        assert(n > 0);\n        BigInt q, r;\n        if (m < n) return {q, u};\n\
    \        if (n == 1) {\n            q = u, r.a[0] = q.div_small(v.a[0]);\n   \
    \         return {q, r};\n        }\n        int s = std::countl_zero(v.a[n -\
    \ 1]);\n        auto hi = [&](u64 x) { return s ? x >> (64 - s) : 0; };\n    \
    \    std::array<u64, N + 1> un{};\n        std::array<u64, N> vn{};\n        for\
    \ (int i = 0; i < n; i++) vn[i] = v.a[i] << s | (i ? hi(v.a[i - 1]) : 0);\n  \
    \      for (int i = 0; i < m; i++) un[i] = u.a[i] << s | (i ? hi(u.a[i - 1]) :\
    \ 0);\n        un[m] = hi(u.a[m - 1]);\n        for (int j = m - n; j >= 0; j--)\
    \ {\n            u128 num = u128(un[j + n]) << 64 | un[j + n - 1];\n         \
    \   u128 qh = num / vn[n - 1], rh = num % vn[n - 1];\n            while (qh >>\
    \ 64 || qh * vn[n - 2] > (rh << 64 | un[j + n - 2])) {\n                qh--,\
    \ rh += vn[n - 1];\n                if (rh >> 64) break;\n            }\n    \
    \        u64 mc = 0, bc = 0;\n            for (int i = 0; i < n; i++) {\n    \
    \            u128 p = qh * vn[i] + mc;\n                mc = u64(p >> 64);\n \
    \               u128 t = u128(un[i + j]) - u64(p) - bc;\n                un[i\
    \ + j] = u64(t), bc = u64(t >> 64) & 1;\n            }\n            u128 t = u128(un[j\
    \ + n]) - mc - bc;\n            un[j + n] = u64(t);\n            if (t >> 64)\
    \ { // qh was one too large\n                qh--;\n                u64 c = 0;\n\
    \                for (int i = 0; i < n; i++) {\n                    u128 w = u128(un[i\
    \ + j]) + vn[i] + c;\n                    un[i + j] = u64(w), c = u64(w >> 64);\n\
    \                }\n                un[j + n] += c;\n            }\n         \
    \   q.a[j] = u64(qh);\n        }\n        for (int i = 0; i < n; i++) r.a[i] =\
    \ un[i] >> s | (s ? un[i + 1] << (64 - s) : 0);\n        return {q, r};\n    }\n\
    \    static constexpr std::pair<BigInt, BigInt> divmod(const BigInt &x, const\
    \ BigInt &y) {\n        auto [q, r] = udivmod(abs(x), abs(y));\n        return\
    \ {x.negative() != y.negative() ? -q : q, x.negative() ? -r : r};\n    }\n\n \
    \   constexpr BigInt &operator*=(const BigInt &b) { return *this = *this * b;\
    \ }\n    constexpr BigInt &operator/=(const BigInt &b) { return *this = divmod(*this,\
    \ b).first; }\n    constexpr BigInt &operator%=(const BigInt &b) { return *this\
    \ = divmod(*this, b).second; }\n    friend constexpr BigInt operator+(BigInt x,\
    \ const BigInt &y) { return x += y; }\n    friend constexpr BigInt operator-(BigInt\
    \ x, const BigInt &y) { return x -= y; }\n    friend constexpr BigInt operator/(const\
    \ BigInt &x, const BigInt &y) { return divmod(x, y).first; }\n    friend constexpr\
    \ BigInt operator%(const BigInt &x, const BigInt &y) { return divmod(x, y).second;\
    \ }\n\n    constexpr BigInt &operator&=(const BigInt &b) {\n        for (int i\
    \ = 0; i < N; i++) a[i] &= b.a[i];\n        return *this;\n    }\n    constexpr\
    \ BigInt &operator|=(const BigInt &b) {\n        for (int i = 0; i < N; i++) a[i]\
    \ |= b.a[i];\n        return *this;\n    }\n    constexpr BigInt &operator^=(const\
    \ BigInt &b) {\n        for (int i = 0; i < N; i++) a[i] ^= b.a[i];\n        return\
    \ *this;\n    }\n    friend constexpr BigInt operator&(BigInt x, const BigInt\
    \ &y) { return x &= y; }\n    friend constexpr BigInt operator|(BigInt x, const\
    \ BigInt &y) { return x |= y; }\n    friend constexpr BigInt operator^(BigInt\
    \ x, const BigInt &y) { return x ^= y; }\n\n    // 0 <= k < 64 * N\n    friend\
    \ constexpr BigInt operator<<(const BigInt &x, int k) {\n        BigInt r;\n \
    \       int w = k / 64, b = k % 64;\n        for (int i = N - 1; i >= w; i--)\n\
    \            r.a[i] = x.a[i - w] << b | (b && i > w ? x.a[i - w - 1] >> (64 -\
    \ b) : 0);\n        return r;\n    }\n    // arithmetic shift, 0 <= k < 64 * N\n\
    \    friend constexpr BigInt operator>>(const BigInt &x, int k) {\n        BigInt\
    \ r;\n        int w = k / 64, b = k % 64;\n        auto get = [&](int i) { return\
    \ i < N ? x.a[i] : x.negative() ? ~0ULL : 0; };\n        for (int i = 0; i < N;\
    \ i++)\n            r.a[i] = get(i + w) >> b | (b ? get(i + w + 1) << (64 - b)\
    \ : 0);\n        return r;\n    }\n    constexpr BigInt &operator<<=(int k) {\
    \ return *this = *this << k; }\n    constexpr BigInt &operator>>=(int k) { return\
    \ *this = *this >> k; }\n\n    friend constexpr bool operator==(const BigInt &,\
    \ const BigInt &) = default;\n    friend constexpr std::strong_ordering operator<=>(const\
    \ BigInt &x, const BigInt &y) {\n        if (x.a[N - 1] != y.a[N - 1]) return\
    \ (long long)x.a[N - 1] <=> (long long)y.a[N - 1];\n        for (int i = N - 2;\
    \ i >= 0; i--)\n            if (x.a[i] != y.a[i]) return x.a[i] <=> y.a[i];\n\
    \        return std::strong_ordering::equal;\n    }\n\n    constexpr std::string\
    \ to_string() const {\n        BigInt x = abs(*this);\n        std::string s;\n\
    \        while (true) {\n            u64 r = x.div_small(TEN19);\n           \
    \ bool last = !x;\n            for (int i = 0; i < 19 && (!last || r); i++) s\
    \ += char('0' + r % 10), r /= 10;\n            if (last) break;\n        }\n \
    \       if (s.empty()) s = \"0\";\n        if (negative()) s += '-';\n       \
    \ std::ranges::reverse(s);\n        return s;\n    }\n    friend std::istream\
    \ &operator>>(std::istream &i, BigInt &x) {\n        std::string s;\n        i\
    \ >> s;\n        x = BigInt(s);\n        return i;\n    }\n    friend std::ostream\
    \ &operator<<(std::ostream &o, const BigInt &x) { return o << x.to_string(); }\n\
    };\n"
  code: "#pragma once\n\n// The header contains a lot of AI-generated unreviewed code!!!\n\
    \n// signed integer of 64 * N bits in two's complement, overflow wraps around\n\
    // division truncates toward zero like built-in integers\ntemplate<int N>\nstruct\
    \ BigInt {\n    static_assert(N >= 1);\n    using u64 = unsigned long long;\n\
    \    using u128 = unsigned __int128;\n    static constexpr u64 TEN19 = 10000000000000000000ULL;\n\
    \n    std::array<u64, N> a{}; // little endian\n\n    constexpr BigInt() {}\n\
    \    constexpr BigInt(__int128 x) {\n        a[0] = u64(x);\n        if constexpr\
    \ (N > 1) a[1] = u64(x >> 64);\n        for (int i = 2; i < N; i++) a[i] = x <\
    \ 0 ? ~0ULL : 0;\n    }\n    // sign-extended or truncated\n    template<int M>\n\
    \    explicit(M > N) constexpr BigInt(const BigInt<M> &x) {\n        for (int\
    \ i = 0; i < N; i++) a[i] = i < M ? x.a[i] : x.negative() ? ~0ULL : 0;\n    }\n\
    \    // optional sign followed by digits\n    explicit constexpr BigInt(std::string_view\
    \ s) {\n        bool neg = !s.empty() && s[0] == '-';\n        if (!s.empty()\
    \ && (s[0] == '-' || s[0] == '+')) s.remove_prefix(1);\n        for (std::size_t\
    \ i = 0; i < s.size();) {\n            u64 x = 0, p = 1;\n            for (int\
    \ k = 0; k < 19 && i < s.size(); k++, i++) x = x * 10 + (s[i] - '0'), p *= 10;\n\
    \            mul_add_small(p, x);\n        }\n        if (neg) *this = -*this;\n\
    \    }\n\n    constexpr bool negative() const { return a[N - 1] >> 63; }\n   \
    \ // number of limbs ignoring leading zeros, viewed as unsigned\n    constexpr\
    \ int len() const {\n        int n = N;\n        while (n > 0 && !a[n - 1]) n--;\n\
    \        return n;\n    }\n    // viewed as unsigned: *this = *this * m + c\n\
    \    constexpr void mul_add_small(u64 m, u64 c) {\n        for (int i = 0; i <\
    \ N; i++) {\n            u128 t = u128(a[i]) * m + c;\n            a[i] = u64(t),\
    \ c = u64(t >> 64);\n        }\n    }\n    // viewed as unsigned: *this /= d,\
    \ returns the remainder\n    constexpr u64 div_small(u64 d) {\n        u128 r\
    \ = 0;\n        for (int i = len() - 1; i >= 0; i--) {\n            r = r << 64\
    \ | a[i];\n            a[i] = u64(r / d), r %= d;\n        }\n        return u64(r);\n\
    \    }\n\n    explicit constexpr operator bool() const { return len() > 0; }\n\
    \    // truncated to the lowest 128 bits first\n    template<typename I> requires\
    \ std::integral<I> || std::same_as<I, __int128> || std::same_as<I, u128>\n   \
    \ explicit constexpr operator I() const {\n        if constexpr (N == 1) return\
    \ I((long long)a[0]);\n        else return I(__int128(u128(a[1]) << 64 | a[0]));\n\
    \    }\n    template<std::floating_point F>\n    explicit constexpr operator F()\
    \ const {\n        BigInt x = abs(*this);\n        F r = 0;\n        for (int\
    \ i = N - 1; i >= 0; i--) r = r * F(18446744073709551616.0) + F(x.a[i]);\n   \
    \     return negative() ? -r : r;\n    }\n\n    constexpr BigInt operator+() const\
    \ { return *this; }\n    constexpr BigInt operator-() const { return ++~*this;\
    \ }\n    constexpr BigInt operator~() const {\n        BigInt r;\n        for\
    \ (int i = 0; i < N; i++) r.a[i] = ~a[i];\n        return r;\n    }\n    friend\
    \ constexpr BigInt abs(const BigInt &x) { return x.negative() ? -x : x; }\n\n\
    \    constexpr BigInt &operator++() {\n        for (int i = 0; i < N && !++a[i];\
    \ i++);\n        return *this;\n    }\n    constexpr BigInt &operator--() {\n\
    \        for (int i = 0; i < N && !a[i]--; i++);\n        return *this;\n    }\n\
    \    constexpr BigInt operator++(int) { BigInt r = *this; ++*this; return r; }\n\
    \    constexpr BigInt operator--(int) { BigInt r = *this; --*this; return r; }\n\
    \n    constexpr BigInt &operator+=(const BigInt &b) {\n        u64 c = 0;\n  \
    \      for (int i = 0; i < N; i++) {\n            u128 t = u128(a[i]) + b.a[i]\
    \ + c;\n            a[i] = u64(t), c = u64(t >> 64);\n        }\n        return\
    \ *this;\n    }\n    constexpr BigInt &operator-=(const BigInt &b) {\n       \
    \ u64 c = 0;\n        for (int i = 0; i < N; i++) {\n            u128 t = u128(a[i])\
    \ - b.a[i] - c;\n            a[i] = u64(t), c = u64(t >> 64) & 1;\n        }\n\
    \        return *this;\n    }\n    // fixed loop bounds are faster than skipping\
    \ zero limbs since they can be unrolled\n    friend constexpr BigInt operator*(const\
    \ BigInt &x, const BigInt &y) {\n        BigInt r;\n        for (int i = 0; i\
    \ < N; i++) {\n            u64 c = 0;\n            for (int j = 0; i + j < N;\
    \ j++) {\n                u128 t = u128(x.a[i]) * y.a[j] + r.a[i + j] + c;\n \
    \               r.a[i + j] = u64(t), c = u64(t >> 64);\n            }\n      \
    \  }\n        return r;\n    }\n\n    // u, v viewed as unsigned, v != 0 (Knuth's\
    \ algorithm D)\n    static constexpr std::pair<BigInt, BigInt> udivmod(const BigInt\
    \ &u, const BigInt &v) {\n        int m = u.len(), n = v.len();\n        assert(n\
    \ > 0);\n        BigInt q, r;\n        if (m < n) return {q, u};\n        if (n\
    \ == 1) {\n            q = u, r.a[0] = q.div_small(v.a[0]);\n            return\
    \ {q, r};\n        }\n        int s = std::countl_zero(v.a[n - 1]);\n        auto\
    \ hi = [&](u64 x) { return s ? x >> (64 - s) : 0; };\n        std::array<u64,\
    \ N + 1> un{};\n        std::array<u64, N> vn{};\n        for (int i = 0; i <\
    \ n; i++) vn[i] = v.a[i] << s | (i ? hi(v.a[i - 1]) : 0);\n        for (int i\
    \ = 0; i < m; i++) un[i] = u.a[i] << s | (i ? hi(u.a[i - 1]) : 0);\n        un[m]\
    \ = hi(u.a[m - 1]);\n        for (int j = m - n; j >= 0; j--) {\n            u128\
    \ num = u128(un[j + n]) << 64 | un[j + n - 1];\n            u128 qh = num / vn[n\
    \ - 1], rh = num % vn[n - 1];\n            while (qh >> 64 || qh * vn[n - 2] >\
    \ (rh << 64 | un[j + n - 2])) {\n                qh--, rh += vn[n - 1];\n    \
    \            if (rh >> 64) break;\n            }\n            u64 mc = 0, bc =\
    \ 0;\n            for (int i = 0; i < n; i++) {\n                u128 p = qh *\
    \ vn[i] + mc;\n                mc = u64(p >> 64);\n                u128 t = u128(un[i\
    \ + j]) - u64(p) - bc;\n                un[i + j] = u64(t), bc = u64(t >> 64)\
    \ & 1;\n            }\n            u128 t = u128(un[j + n]) - mc - bc;\n     \
    \       un[j + n] = u64(t);\n            if (t >> 64) { // qh was one too large\n\
    \                qh--;\n                u64 c = 0;\n                for (int i\
    \ = 0; i < n; i++) {\n                    u128 w = u128(un[i + j]) + vn[i] + c;\n\
    \                    un[i + j] = u64(w), c = u64(w >> 64);\n                }\n\
    \                un[j + n] += c;\n            }\n            q.a[j] = u64(qh);\n\
    \        }\n        for (int i = 0; i < n; i++) r.a[i] = un[i] >> s | (s ? un[i\
    \ + 1] << (64 - s) : 0);\n        return {q, r};\n    }\n    static constexpr\
    \ std::pair<BigInt, BigInt> divmod(const BigInt &x, const BigInt &y) {\n     \
    \   auto [q, r] = udivmod(abs(x), abs(y));\n        return {x.negative() != y.negative()\
    \ ? -q : q, x.negative() ? -r : r};\n    }\n\n    constexpr BigInt &operator*=(const\
    \ BigInt &b) { return *this = *this * b; }\n    constexpr BigInt &operator/=(const\
    \ BigInt &b) { return *this = divmod(*this, b).first; }\n    constexpr BigInt\
    \ &operator%=(const BigInt &b) { return *this = divmod(*this, b).second; }\n \
    \   friend constexpr BigInt operator+(BigInt x, const BigInt &y) { return x +=\
    \ y; }\n    friend constexpr BigInt operator-(BigInt x, const BigInt &y) { return\
    \ x -= y; }\n    friend constexpr BigInt operator/(const BigInt &x, const BigInt\
    \ &y) { return divmod(x, y).first; }\n    friend constexpr BigInt operator%(const\
    \ BigInt &x, const BigInt &y) { return divmod(x, y).second; }\n\n    constexpr\
    \ BigInt &operator&=(const BigInt &b) {\n        for (int i = 0; i < N; i++) a[i]\
    \ &= b.a[i];\n        return *this;\n    }\n    constexpr BigInt &operator|=(const\
    \ BigInt &b) {\n        for (int i = 0; i < N; i++) a[i] |= b.a[i];\n        return\
    \ *this;\n    }\n    constexpr BigInt &operator^=(const BigInt &b) {\n       \
    \ for (int i = 0; i < N; i++) a[i] ^= b.a[i];\n        return *this;\n    }\n\
    \    friend constexpr BigInt operator&(BigInt x, const BigInt &y) { return x &=\
    \ y; }\n    friend constexpr BigInt operator|(BigInt x, const BigInt &y) { return\
    \ x |= y; }\n    friend constexpr BigInt operator^(BigInt x, const BigInt &y)\
    \ { return x ^= y; }\n\n    // 0 <= k < 64 * N\n    friend constexpr BigInt operator<<(const\
    \ BigInt &x, int k) {\n        BigInt r;\n        int w = k / 64, b = k % 64;\n\
    \        for (int i = N - 1; i >= w; i--)\n            r.a[i] = x.a[i - w] <<\
    \ b | (b && i > w ? x.a[i - w - 1] >> (64 - b) : 0);\n        return r;\n    }\n\
    \    // arithmetic shift, 0 <= k < 64 * N\n    friend constexpr BigInt operator>>(const\
    \ BigInt &x, int k) {\n        BigInt r;\n        int w = k / 64, b = k % 64;\n\
    \        auto get = [&](int i) { return i < N ? x.a[i] : x.negative() ? ~0ULL\
    \ : 0; };\n        for (int i = 0; i < N; i++)\n            r.a[i] = get(i + w)\
    \ >> b | (b ? get(i + w + 1) << (64 - b) : 0);\n        return r;\n    }\n   \
    \ constexpr BigInt &operator<<=(int k) { return *this = *this << k; }\n    constexpr\
    \ BigInt &operator>>=(int k) { return *this = *this >> k; }\n\n    friend constexpr\
    \ bool operator==(const BigInt &, const BigInt &) = default;\n    friend constexpr\
    \ std::strong_ordering operator<=>(const BigInt &x, const BigInt &y) {\n     \
    \   if (x.a[N - 1] != y.a[N - 1]) return (long long)x.a[N - 1] <=> (long long)y.a[N\
    \ - 1];\n        for (int i = N - 2; i >= 0; i--)\n            if (x.a[i] != y.a[i])\
    \ return x.a[i] <=> y.a[i];\n        return std::strong_ordering::equal;\n   \
    \ }\n\n    constexpr std::string to_string() const {\n        BigInt x = abs(*this);\n\
    \        std::string s;\n        while (true) {\n            u64 r = x.div_small(TEN19);\n\
    \            bool last = !x;\n            for (int i = 0; i < 19 && (!last ||\
    \ r); i++) s += char('0' + r % 10), r /= 10;\n            if (last) break;\n \
    \       }\n        if (s.empty()) s = \"0\";\n        if (negative()) s += '-';\n\
    \        std::ranges::reverse(s);\n        return s;\n    }\n    friend std::istream\
    \ &operator>>(std::istream &i, BigInt &x) {\n        std::string s;\n        i\
    \ >> s;\n        x = BigInt(s);\n        return i;\n    }\n    friend std::ostream\
    \ &operator<<(std::ostream &o, const BigInt &x) { return o << x.to_string(); }\n\
    };\n"
  dependsOn: []
  isVerificationFile: false
  path: Numeric/BigInt.hpp
  requiredBy: []
  timestamp: '2026-11-25 22:29:21+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/sample/many_aplusb_128bit.test.cpp
documentation_of: Numeric/BigInt.hpp
layout: document
redirect_from:
- /library/Numeric/BigInt.hpp
- /library/Numeric/BigInt.hpp.html
title: Numeric/BigInt.hpp
---
