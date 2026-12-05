#include "day2.hpp"
#include <algorithm>
#include <print>
#include <string_view>
#include <unordered_map>
#include <utility>

namespace aoc2026 {
Day2::Day2(std::filesystem::path&& inputs_dir) : Solver{std::move(inputs_dir)} {
}

enum class Colour : i32 {
    R,
    O,
    Y,
    G,
    B,
    V,
};

inline auto char_to_colour(char c) noexcept -> Colour {
    static std::unordered_map<char, Colour> map{
        {'r', Colour::R},
        {'o', Colour::O},
        {'y', Colour::Y},
        {'g', Colour::G},
        {'b', Colour::B},
        {'v', Colour::V},
    };
    return map[c];
};

inline auto get_distance(std::string_view s) noexcept -> i32 {
    return std::ranges::fold_left(
               s,
               std::make_pair(Colour::R, 0),
               [](const auto pair, const auto c) {
                   return [&pair](Colour next_colour, i32 distance) {
                       if (distance == 0) {
                           return std::make_pair(next_colour, pair.second + 6);
                       } else if (distance < 0) {
                           return std::make_pair(next_colour, pair.second + 6 + distance);
                       } else {
                           return std::make_pair(next_colour, pair.second + distance);
                       }
                   }(char_to_colour(c),
                          static_cast<i32>(char_to_colour(c)) - static_cast<i32>(pair.first));
               })
        .second;
}

auto Day2::solve_part1(bool test) const noexcept -> void {
    std::println("{}", get_distance(trim(get_text(test))));
}

auto Day2::solve_part2(bool test) const noexcept -> void {
    std::println("{}", sorted(trim(get_text(test)), [](const auto l, const auto r) {
                     if (l == 'r') {
                         return true;
                     }
                     if (r == 'r') {
                         return false;
                     }
                     return char_to_colour(l) > char_to_colour(r);
                 }));
    std::println("{}", get_distance(sorted(trim(get_text(test)), [](const auto l, const auto r) {
                     if (l == 'r') {
                         return true;
                     }
                     if (r == 'r') {
                         return false;
                     }
                     return char_to_colour(l) > char_to_colour(r);
                 })));
}

auto Day2::get_day() const noexcept -> i32 {
    return 2;
}
} // namespace aoc2026
