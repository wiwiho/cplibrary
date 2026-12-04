#pragma once

#include "FastPow.hpp"

template<std::signed_integral T, auto MOD>
struct ModInt {
    using V = std::conditional_t<(sizeof(T) <= 4), long long, __int128>;
    T val;
    ModInt(): val(0) {}
    ModInt(auto _val): val(_val % MOD) {
        if (val < 0) val += MOD;
    }
    explicit operator T() const { return val; }
    ModInt operator-() const { return ModInt() -= *this; }
    friend ModInt operator+(ModInt lhs, const ModInt &rhs) { return lhs += rhs; }
    friend ModInt operator-(ModInt lhs, const ModInt &rhs) { return lhs -= rhs; }
    friend ModInt operator*(ModInt lhs, const ModInt &rhs) { return lhs *= rhs; }
    friend ModInt operator/(ModInt lhs, const ModInt &rhs) { return lhs /= rhs; }
    ModInt &operator+=(ModInt rhs) { return (val += rhs.val) >= MOD ? val -= MOD : val, *this; }
    ModInt &operator-=(ModInt rhs) { return (val -= rhs.val) < 0 ? val += MOD : val, *this; }
    ModInt &operator*=(ModInt rhs) { return val = val * V(rhs.val) % MOD, *this; }
    ModInt &operator/=(ModInt rhs) { return val = val * V(rhs.inv().val) % MOD, *this; }
    ModInt pow(auto b) const { return fast_pow(*this, b, ModInt(1)); }
    ModInt inv() const { return pow(MOD - 2); }
    friend std::ostream &operator<<(std::ostream &o, const ModInt &v) {
        return o << v.val;
    }
    friend std::istream &operator>>(std::istream &i, ModInt &v) {
        T tmp;
        i >> tmp;
        v = ModInt(tmp);
        return i;
    }
    friend bool operator==(const ModInt &lhs, const ModInt &rhs) { return lhs.val == rhs.val; }
    friend auto operator<=>(const ModInt &lhs, const ModInt &rhs) { return lhs.val <=> rhs.val; }
};
