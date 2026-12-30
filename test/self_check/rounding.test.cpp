#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Numeric/Rounding.hpp"

using i128 = __int128;

std::mt19937_64 rng(7122);

// a = q * b + r with |r| < |b|: r has the sign of b for floor and the opposite one for ceil
template<typename A, typename B>
void check(A a, B b) {
    auto f = ifloor(a, b);
    auto c = iceil(a, b);
    static_assert(std::is_same_v<decltype(f), decltype(a / b)>);
    static_assert(std::is_same_v<decltype(c), decltype(a / b)>);
    i128 x = a, y = b, rf = x - i128(f) * y, rc = x - i128(c) * y;
    if (y > 0) assert(0 <= rf && rf < y && -y < rc && rc <= 0);
    else assert(y < rf && rf <= 0 && 0 <= rc && rc < -y);
}

// all pairs of values near 0 and the limits, and random ones of every magnitude
template<typename A, typename B>
void check_types() {
    auto values = []<typename T>(T) {
        using L = std::numeric_limits<T>;
        std::vector<T> v;
        for (int i = 0; i <= 20; i++) {
            v.emplace_back(T(i));
            v.emplace_back(T(L::max() - i));
            v.emplace_back(T(L::min() + i));
            if (std::is_signed_v<T>) v.emplace_back(T(-i));
        }
        for (int i = 0; i < 500; i++) v.emplace_back(T(T(rng()) >> (rng() % L::digits)));
        return v;
    };
    using Q = decltype(A() / B());
    for (A a : values(A())) for (B b : values(B())) {
        if (b == 0) continue;
        // the quotient overflows
        if (std::is_signed_v<Q> && i128(a) == std::numeric_limits<Q>::min() && i128(b) == -1) continue;
        check(a, b);
    }
}

int main() {
    assert(ifloor(7, 2) == 3 && iceil(7, 2) == 4);
    assert(ifloor(-7, 2) == -4 && iceil(-7, 2) == -3);
    assert(ifloor(7, -2) == -4 && iceil(7, -2) == -3);
    assert(ifloor(-7, -2) == 3 && iceil(-7, -2) == 4);
    assert(ifloor(-6, 2) == -3 && iceil(-6, 2) == -3);

    for (int a = -300; a <= 300; a++)
        for (int b = -300; b <= 300; b++)
            if (b != 0) check(a, b);

    check_types<short, short>();
    check_types<int, int>();
    check_types<long long, long long>();
    check_types<int, long long>();
    check_types<long long, int>();
    check_types<unsigned, unsigned>();
    check_types<unsigned long long, unsigned long long>();
    check_types<long long, unsigned>(); // unsigned converts to long long

    for (int it = 0; it < 1000000; it++) {
        i128 a = (i128(rng()) << 64 | rng()) >> (2 + rng() % 125);
        i128 b = (i128(rng()) << 64 | rng()) >> (2 + rng() % 125);
        if (b != 0) check(a, b);
    }
}
