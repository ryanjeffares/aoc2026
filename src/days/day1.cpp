#include "day1.hpp"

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

#ifdef __cpp_lib_generator
static auto get_pairs(std::generator<const std::string&> gen) noexcept -> std::vector<Item> {
#else
static auto get_pairs(std::vector<std::string> gen) noexcept -> std::vector<Item> {
#endif
    return group<i32, i32>(
               std::move(gen),
               [](std::unordered_map<i32, i32>&& map, const std::string& s) {
                   map[str_to_int<i32>(s)] += 1;
                   return map;
               }) |
           std::views::transform(
               [](const auto& pair) { return Item{.value = pair.first, .count = pair.second}; }) |
           std::ranges::to<std::vector>();
}

auto Day1::solve_part1(bool test) const noexcept -> void {
    std::println(
        "{}",
        std::ranges::fold_left(
            sorted(
                get_pairs(get_lines(test)),
                [](const auto& left, const auto& right) { return left.count > right.count; }) |
                std::views::transform([](const auto& item) { return item.value; }) |
                std::views::take(3),
            1,
            [](const auto l, const auto r) { return l * r; }));
}

auto Day1::solve_part2(bool test) const noexcept -> void {
    std::println(
        "{}",
        std::ranges::fold_left(
            sorted(
                get_pairs(get_lines(test)),
                [](const auto& left, const auto& right) { return left.count < right.count; }) |
                std::views::transform([](const auto& item) { return item.value; }) |
                std::views::take(3),
            1,
            [](const auto l, const auto r) { return l * r; }));
}

auto Day1::get_day() const noexcept -> i32 {
    return 1;
}
} // namespace aoc2026
