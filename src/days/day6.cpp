#include "day6.hpp"

#include <algorithm>
#include <ranges>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include "aoc2026.hpp"

namespace aoc2026 {
Day6::Day6(std::filesystem::path&& inputs_dir) : Solver{std::move(inputs_dir)} {
}

auto Day6::solve_part1(bool test) const noexcept -> void {
    const auto grid = group<i32, std::unordered_set<i32>>(
        get_lines(test),
        [](std::unordered_map<i32, std::unordered_set<i32>>&& map, const std::string& line) {
            const auto key = str_to_int<i32>(line.substr(0, line.find_first_of('-')));
            const auto values = line.substr(line.find_first_of('-') + 1) |
                                std::views::split(std::string_view{","}) |
                                std::views::transform([](const auto split) {
                                    return str_to_int<i32>(std::string_view{split});
                                }) |
                                std::ranges::to<std::unordered_set>();

            std::ranges::for_each(values, [&](const auto v) {
                map[key].emplace(v);
                map[v].emplace(key);
            });

            return std::move(map);
        });
    std::println("{}", grid);
}

auto Day6::solve_part2(bool) const noexcept -> void {
}

auto Day6::get_day() const noexcept -> i32 {
    return 6;
}
} // namespace aoc2026
