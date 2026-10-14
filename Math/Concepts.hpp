#pragma once

template<typename T>
concept multiplicable = requires(T a, T b) {
    { a * b } -> std::convertible_to<T>;
};

template<typename T>
concept Field = requires(T a, T b) {
    { a + b } -> std::convertible_to<T>;
    { a - b } -> std::convertible_to<T>;
    { a * b } -> std::convertible_to<T>;
    { a / b } -> std::convertible_to<T>;
    T(0);
    T(1);
};
