#pragma once

#include "Math/ModInt.hpp"

template<int... MODs> requires (sizeof...(MODs) > 0 && ((MODs > 1) && ...))
struct HashVal {
    static constexpr int K = sizeof...(MODs);
    std::tuple<ModInt<int, MODs>...> v;
    HashVal() = default;
    explicit HashVal(long long x): v(ModInt<int, MODs>(x)...) {}
    HashVal(ModInt<int, MODs>... x): v(x...) {}
    HashVal zip(const HashVal &b, auto f) const {
        return [&]<std::size_t... I>(std::index_sequence<I...>) {
            return HashVal(f(std::get<I>(v), std::get<I>(b.v))...);
        }(std::make_index_sequence<K>());
    }
    friend HashVal operator+(const HashVal &a, const HashVal &b) { return a.zip(b, std::plus<>()); }
    friend HashVal operator-(const HashVal &a, const HashVal &b) { return a.zip(b, std::minus<>()); }
    friend HashVal operator*(const HashVal &a, const HashVal &b) { return a.zip(b, std::multiplies<>()); }
    HashVal inv() const { return std::apply([](auto... x) { return HashVal(x.inv()...); }, v); }
    auto operator<=>(const HashVal &) const = default;
};

template<int base, int... MODs> requires ((0 < base && base < MODs) && ...)
struct Hash {
    using Val = HashVal<MODs...>;
    int len = 0;
    Val val;
    inline static std::vector<Val> p{Val(1)};
    static Val pw(int k) {
        while (std::ssize(p) <= k) p.emplace_back(p.back() * Val(base));
        return p[k];
    }
    Hash() = default;
    explicit Hash(long long x): len(1), val(x) {}
    Hash(int _len, const Val &_val): len(_len), val(_val) {}
    friend Hash operator+(const Hash &a, const Hash &b) { return {a.len + b.len, a.val * pw(b.len) + b.val}; }
    Hash &operator+=(const Hash &b) { return *this = *this + b; }
    auto operator<=>(const Hash &) const = default;
};

template<typename H>
struct SequenceHash {
    using Val = typename H::Val;
    int n;
    std::vector<Val> pre; // pre[i]: hash of s[0, i)
    explicit SequenceHash(const auto &s): n(int(std::ssize(s))), pre(n + 1) {
        H::pw(n);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] * H::pw(1) + Val(s[i]);
    }
    // s[l, r)
    H get(int l, int r) const { return {r - l, pre[r] - pre[l] * H::pw(r - l)}; }
};
