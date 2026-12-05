#ifndef AOC2026_HPP
#define AOC2026_HPP

#include <algorithm>
#include <cctype>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_map>

namespace aoc2026 {
using i8 = std::int8_t;
using i16 = std::int16_t;
using i32 = std::int32_t;
using i64 = std::int64_t;
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

using usize = std::size_t;
using isize = std::ptrdiff_t;

using f32 = float;
using f64 = double;

constexpr auto operator""_i8(unsigned long long int value) noexcept -> i8 {
    return static_cast<i8>(value);
}

constexpr auto operator""_i16(unsigned long long int value) noexcept -> i16 {
    return static_cast<i16>(value);
}

constexpr auto operator""_i32(unsigned long long int value) noexcept -> i32 {
    return static_cast<i32>(value);
}

constexpr auto operator""_i64(unsigned long long int value) noexcept -> i64 {
    return static_cast<i64>(value);
}

constexpr auto operator""_u8(unsigned long long int value) noexcept -> u8 {
    return static_cast<u8>(value);
}

constexpr auto operator""_u16(unsigned long long int value) noexcept -> u16 {
    return static_cast<u16>(value);
}

constexpr auto operator""_u32(unsigned long long int value) noexcept -> u32 {
    return static_cast<u32>(value);
}

constexpr auto operator""_u64(unsigned long long int value) noexcept -> u64 {
    return value;
}

constexpr auto operator""_uz(unsigned long long int value) noexcept -> usize {
    return value;
}

constexpr auto operator""_iz(unsigned long long int value) noexcept -> isize {
    return static_cast<isize>(value);
}

constexpr auto operator""_f32(long double value) noexcept -> f32 {
    return static_cast<f32>(value);
}

constexpr auto operator""_f64(long double value) noexcept -> f64 {
    return static_cast<f64>(value);
}

template<typename T>
[[nodiscard]] inline auto str_to_int(std::string_view s) noexcept -> i32 {
    T num{};
    const auto [ptr, err] = std::from_chars(s.data(), s.data() + s.length(), num);
    if (err != std::errc()) {
        std::println("Couldn't parse ID from {}", s);
    }
    return num;
}

[[nodiscard]] inline auto trim(std::string s) noexcept -> std::string {
    const auto ltrim = [](std::string& s) {
        auto it = std::find_if(s.begin(), s.end(), [](const auto c) { return !std::isspace(c); });
        s.erase(s.begin(), it);
    };

    const auto rtrim = [](std::string& s) {
        auto it = std::find_if(s.rbegin(), s.rend(), [](const auto c) { return !std::isspace(c); });
        s.erase(it.base(), s.end());
    };

    ltrim(s);
    rtrim(s);
    return s;
}

template<std::ranges::random_access_range R, typename Comp>
[[nodiscard]] inline auto sorted(R&& r, Comp comp) noexcept -> R {
    std::ranges::sort(r, comp);
    return std::forward<R>(r);
}

template<typename K, typename V, std::ranges::input_range R, typename F>
[[nodiscard]] inline auto group(R&& r, F f) noexcept -> std::unordered_map<K, V> {
    return std::ranges::fold_left(std::forward<R>(r), std::unordered_map<K, V>{}, f);
}
} // namespace aoc2026

#endif // #ifndef AOC2026_HPP
