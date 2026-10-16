#pragma once

template<typename T>
T fast_pow(T a, std::integral auto b, T identity) {
    T ans = std::move(identity);
    while (b > 0) {
        if (b & 1) ans = ans * a;
        a = a * a;
        b >>= 1;
    }
    return ans;
}
