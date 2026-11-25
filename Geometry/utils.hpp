#pragma once

#include "Numeric/Fraction.hpp"

template <typename T>
using DefaultFloat = std::conditional_t<std::is_floating_point_v<T>, T, double>;

template<typename T>
inline constexpr T default_eps = []() {
    if constexpr (!std::is_floating_point_v<T>)
        return T(0);
    else if constexpr (std::is_same_v<T, float>)
        return T(1e-6);
    else if constexpr (std::is_same_v<T, double>)
        return T(1e-9);
    else if constexpr (std::is_same_v<T, long double>)
        return T(1e-12);
    else {
        static_assert(false, "Default eps not available for this type.");
        return T{};
    }
}();

template<typename Ret, typename T, T eps>
inline constexpr Ret eps_for = []() {
    if constexpr (std::is_same_v<T, Ret>)
        return eps;
    else
        return default_eps<Ret>;
}();

template<typename T>
using WideInt = std::conditional_t<(sizeof(T) <= 4), long long, __int128>;

// exact type for rational results such as squared distances
template<typename T, typename MulT>
using DefaultRational = std::conditional_t<std::integral<T>, Fraction<WideInt<MulT>>, MulT>;
