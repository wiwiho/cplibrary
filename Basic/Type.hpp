#pragma once

struct Empty {};

template<typename T>
concept addable = requires(T a, T b) {
    { a + b } -> std::convertible_to<T>;
};
