---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Math/FastPow.hpp
    title: Math/FastPow.hpp
  - icon: ':heavy_check_mark:'
    path: Math/ModInt.hpp
    title: Math/ModInt.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/library_checker/convolution/convolution_mod.test.cpp
    title: test/library_checker/convolution/convolution_mod.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Math/ModInt.hpp\"\n\n#line 2 \"Math/FastPow.hpp\"\n\ntemplate<typename\
    \ T>\nT fast_pow(T a, std::integral auto b, T identity) {\n    T ans = std::move(identity);\n\
    \    while (b > 0) {\n        if (b & 1) ans = ans * a;\n        a = a * a;\n\
    \        b >>= 1;\n    }\n    return ans;\n}\n#line 4 \"Math/ModInt.hpp\"\n\n\
    template<std::signed_integral T, auto MOD>\nstruct ModInt {\n    using V = std::conditional_t<(sizeof(T)\
    \ <= 4), long long, __int128>;\n    T val;\n    ModInt(): val(0) {}\n    ModInt(auto\
    \ _val): val(_val % MOD) {\n        if (val < 0) val += MOD;\n    }\n    explicit\
    \ operator T() const { return val; }\n    ModInt operator-() const { return ModInt()\
    \ -= *this; }\n    friend ModInt operator+(ModInt lhs, const ModInt &rhs) { return\
    \ lhs += rhs; }\n    friend ModInt operator-(ModInt lhs, const ModInt &rhs) {\
    \ return lhs -= rhs; }\n    friend ModInt operator*(ModInt lhs, const ModInt &rhs)\
    \ { return lhs *= rhs; }\n    friend ModInt operator/(ModInt lhs, const ModInt\
    \ &rhs) { return lhs /= rhs; }\n    ModInt &operator+=(ModInt rhs) { return (val\
    \ += rhs.val) >= MOD ? val -= MOD : val, *this; }\n    ModInt &operator-=(ModInt\
    \ rhs) { return (val -= rhs.val) < 0 ? val += MOD : val, *this; }\n    ModInt\
    \ &operator*=(ModInt rhs) { return val = val * V(rhs.val) % MOD, *this; }\n  \
    \  ModInt &operator/=(ModInt rhs) { return val = val * V(rhs.inv().val) % MOD,\
    \ *this; }\n    ModInt pow(auto b) const { return fast_pow(*this, b, ModInt(1));\
    \ }\n    ModInt inv() const { return pow(MOD - 2); }\n    friend std::ostream\
    \ &operator<<(std::ostream &o, const ModInt &v) {\n        return o << v.val;\n\
    \    }\n    friend std::istream &operator>>(std::istream &i, ModInt &v) {\n  \
    \      T tmp;\n        i >> tmp;\n        v = ModInt(tmp);\n        return i;\n\
    \    }\n    friend bool operator==(const ModInt &lhs, const ModInt &rhs) { return\
    \ lhs.val == rhs.val; }\n};\n#line 2 \"Polynomial/NTT.hpp\"\n\n//(2^16)+1, 65537,\
    \ 3\n//7*17*(2^23)+1, 998244353, 3\n//1255*(2^20)+1, 1315962881, 3\n//51*(2^25)+1,\
    \ 1711276033, 29\ntemplate<int MAXN, std::signed_integral T, auto MOD, auto RT>\
    \ //MAXN must be 2^k\nstruct NTT {\n    using modint = ModInt<T, MOD>;\n    modint\
    \ w[MAXN];\n    NTT() {\n        modint rt(RT);\n        modint dw = rt.pow((MOD\
    \ - 1) / MAXN);\n        w[0] = T(1);\n        for (int i = 1; i < MAXN; i++)\
    \ w[i] = w[i - 1] * dw;\n    }\n    template<std::ranges::random_access_range\
    \ R>\n    void bitrev(R& a, int n) {\n        static_assert(std::same_as<std::ranges::range_value_t<R>,\
    \ modint>);\n        int i = 0;\n        for (int j = 1; j < n - 1; j++) {\n \
    \           for (int k = n >> 1; (i ^= k) < k; k >>= 1);\n            if (j <\
    \ i) std::swap(a[i], a[j]);\n        }\n    }\n    template<std::ranges::random_access_range\
    \ R>\n    void operator()(R &a, int n, bool inv = false) {\n        static_assert(std::same_as<std::ranges::range_value_t<R>,\
    \ modint>);\n        bitrev(a, n);\n        for (int L = 2; L <= n; L <<= 1) {\n\
    \            int dx = MAXN / L, dl = L >> 1;\n            for (int i = 0; i <\
    \ n; i += L) {\n                for (int j = i, x = 0; j < i + dl; j++, x += dx)\
    \ {\n                    modint tmp = a[j + dl] * w[x];\n                    a[j\
    \ + dl] = a[j] - tmp;\n                    a[j] += tmp;\n                }\n \
    \           }\n        }\n        if (inv) {\n            std::ranges::reverse(a.begin()\
    \ + 1, a.begin() + n);\n            modint invn = modint(n).inv();\n         \
    \   for (int i = 0; i < n; i++) a[i] = a[i] * invn;\n        }\n    }\n\n    template<std::ranges::random_access_range\
    \ R1, std::ranges::random_access_range R2>\n    std::vector<modint> convolution(const\
    \ R1& _a, const R2& _b) {\n        static_assert(std::same_as<std::ranges::range_value_t<R1>,\
    \ modint>);\n        static_assert(std::same_as<std::ranges::range_value_t<R2>,\
    \ modint>);\n        int m = 1;\n        int sz = std::ranges::ssize(_a) + std::ranges::ssize(_b)\
    \ - 1;\n        while (m < sz) m <<= 1;\n        assert(m <= MAXN);\n        std::vector<modint>\
    \ a(m), b(m);\n        std::ranges::copy(_a, a.begin());\n        std::ranges::copy(_b,\
    \ b.begin());\n        operator()(a, m);\n        operator()(b, m);\n        for\
    \ (int i = 0; i < m; i++)\n            a[i] = a[i] * b[i];\n        operator()(a,\
    \ m, true);\n        a.resize(sz);\n        return a;\n    }\n};\n"
  code: "#include \"../Math/ModInt.hpp\"\n\n//(2^16)+1, 65537, 3\n//7*17*(2^23)+1,\
    \ 998244353, 3\n//1255*(2^20)+1, 1315962881, 3\n//51*(2^25)+1, 1711276033, 29\n\
    template<int MAXN, std::signed_integral T, auto MOD, auto RT> //MAXN must be 2^k\n\
    struct NTT {\n    using modint = ModInt<T, MOD>;\n    modint w[MAXN];\n    NTT()\
    \ {\n        modint rt(RT);\n        modint dw = rt.pow((MOD - 1) / MAXN);\n \
    \       w[0] = T(1);\n        for (int i = 1; i < MAXN; i++) w[i] = w[i - 1] *\
    \ dw;\n    }\n    template<std::ranges::random_access_range R>\n    void bitrev(R&\
    \ a, int n) {\n        static_assert(std::same_as<std::ranges::range_value_t<R>,\
    \ modint>);\n        int i = 0;\n        for (int j = 1; j < n - 1; j++) {\n \
    \           for (int k = n >> 1; (i ^= k) < k; k >>= 1);\n            if (j <\
    \ i) std::swap(a[i], a[j]);\n        }\n    }\n    template<std::ranges::random_access_range\
    \ R>\n    void operator()(R &a, int n, bool inv = false) {\n        static_assert(std::same_as<std::ranges::range_value_t<R>,\
    \ modint>);\n        bitrev(a, n);\n        for (int L = 2; L <= n; L <<= 1) {\n\
    \            int dx = MAXN / L, dl = L >> 1;\n            for (int i = 0; i <\
    \ n; i += L) {\n                for (int j = i, x = 0; j < i + dl; j++, x += dx)\
    \ {\n                    modint tmp = a[j + dl] * w[x];\n                    a[j\
    \ + dl] = a[j] - tmp;\n                    a[j] += tmp;\n                }\n \
    \           }\n        }\n        if (inv) {\n            std::ranges::reverse(a.begin()\
    \ + 1, a.begin() + n);\n            modint invn = modint(n).inv();\n         \
    \   for (int i = 0; i < n; i++) a[i] = a[i] * invn;\n        }\n    }\n\n    template<std::ranges::random_access_range\
    \ R1, std::ranges::random_access_range R2>\n    std::vector<modint> convolution(const\
    \ R1& _a, const R2& _b) {\n        static_assert(std::same_as<std::ranges::range_value_t<R1>,\
    \ modint>);\n        static_assert(std::same_as<std::ranges::range_value_t<R2>,\
    \ modint>);\n        int m = 1;\n        int sz = std::ranges::ssize(_a) + std::ranges::ssize(_b)\
    \ - 1;\n        while (m < sz) m <<= 1;\n        assert(m <= MAXN);\n        std::vector<modint>\
    \ a(m), b(m);\n        std::ranges::copy(_a, a.begin());\n        std::ranges::copy(_b,\
    \ b.begin());\n        operator()(a, m);\n        operator()(b, m);\n        for\
    \ (int i = 0; i < m; i++)\n            a[i] = a[i] * b[i];\n        operator()(a,\
    \ m, true);\n        a.resize(sz);\n        return a;\n    }\n};\n"
  dependsOn:
  - Math/ModInt.hpp
  - Math/FastPow.hpp
  isVerificationFile: false
  path: Polynomial/NTT.hpp
  requiredBy: []
  timestamp: '2026-10-17 00:36:21+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/library_checker/convolution/convolution_mod.test.cpp
documentation_of: Polynomial/NTT.hpp
layout: document
redirect_from:
- /library/Polynomial/NTT.hpp
- /library/Polynomial/NTT.hpp.html
title: Polynomial/NTT.hpp
---
