#pragma once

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

// eps for Ret, reuse eps if Ret is the same as T
template<typename Ret, typename T, T eps>
inline constexpr Ret eps_for = []() {
    if constexpr (std::is_same_v<T, Ret>)
        return eps;
    else
        return default_eps<Ret>;
}();

// integer type twice as wide as T, at most __int128
template<typename T>
using WideInt = std::conditional_t<(sizeof(T) <= 4), long long, __int128>;
