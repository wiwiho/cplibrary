#pragma once

// maps each index i to r[i], by reference; r must outlive the view
template<std::ranges::random_access_range R>
auto index_into(R &r) {
    return std::views::transform([&r](auto i) -> decltype(auto) { return r[i]; });
}

// range | to_vector collects the range into a std::vector
inline constexpr auto to_vector = std::ranges::to<std::vector>();
