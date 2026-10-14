#pragma once

#include "Concepts.hpp"

template<multiplicable T>
T fast_pow(T a, integral auto b, T identity) {
    T ans = move(identity);
    while (b > 0) {
        if (b & 1) ans = ans * a;
        a = a * a;
        b >>= 1;
    }
    return ans;
}
