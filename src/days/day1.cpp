#include "day1.hpp"

#include <generator>
#include <print>
#include <ranges>
#include <unordered_map>
#include <vector>

namespace aoc2026 {
Day1::Day1(std::filesystem::path&& inputs_dir) : Solver{std::move(inputs_dir)} {
}

struct Item {
    i32 value{};
    i32 count{};
};

static auto get_pairs(std::generator<const std::string&> gen) noexcept -> std::vector<Item> {
    std::unordered_map<i32, i32> map;
    for (const auto& line : gen) {
        const auto num = str_to_int<i32>(line);
        map[num] += 1;
    }
    return map | std::views::transform([](const auto& pair) {
               return Item{.value = pair.first, .count = pair.second};
           }) |
           std::ranges::to<std::vector>();
}

auto Day1::solve_part1(bool test) const noexcept -> void {
    auto pairs = get_pairs(get_lines(test));
    std::ranges::sort(pairs.begin(), pairs.end(), [](const auto& left, const auto& right) {
        return left.count > right.count;
    });

    std::println("{}", pairs[0].value * pairs[1].value * pairs[2].value);
}

auto Day1::solve_part2(bool test) const noexcept -> void {
    auto pairs = get_pairs(get_lines(test));
    std::ranges::sort(pairs.begin(), pairs.end(), [](const auto& left, const auto& right) {
        return left.count < right.count;
    });

    std::println("{}", pairs[0].value * pairs[1].value * pairs[2].value);
}

auto Day1::get_day() const noexcept -> i32 {
    return 1;
}
} // namespace aoc2026
