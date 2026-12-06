#include "day5.hpp"

#include <algorithm>
#include <ios>
#include <numeric>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>
#include "aoc2026.hpp"

namespace aoc2026 {
Day5::Day5(std::filesystem::path&& inputs_dir) : Solver{std::move(inputs_dir)} {
}

auto Day5::solve_part1(bool test) const noexcept -> void {
    const auto input = trim(get_text(test));
    const auto buttons = input | std::views::split(std::string_view{" "}) |
                         std::views::transform([](const auto s) {
                             const auto sv = std::string_view{s};
                             return sv.substr(1, sv.size() - 2);
                         }) |
                         std::ranges::to<std::vector>();

    std::unordered_set<i32> numbers{0};

    for (auto i = 0; i < 3; i++) {
        std::unordered_set<i32> new_numbers;
        for (const auto& button : buttons) {
            for (const auto num : numbers) {
                if (button.starts_with('*')) {
                    const auto mul = str_to_int<i32>(button.substr(1));
                    new_numbers.emplace(num * mul);
                } else if (button.starts_with('/')) {
                    const auto div = str_to_int<i32>(button.substr(1));
                    new_numbers.emplace(num / div);
                } else if (button.contains("->")) {
                    const auto first = button.substr(0, button.find_first_of('-'))[0];
                    const auto end = button.substr(button.find_first_of('>') + 1)[0];
                    auto str = std::to_string(num);
                    std::ranges::replace(str, first, end);
                    new_numbers.emplace(str_to_int<i32>(str));
                } else if (button == "oct") {
                    std::stringstream ss;
                    ss << std::oct << num;
                    new_numbers.emplace(str_to_int<i32>(ss.str()));
                } else if (button == "bksp") {
                    new_numbers.emplace(num / 10);
                } else {
                    new_numbers.emplace(num * 10 + str_to_int<i32>(button));
                }
            }
        }
        numbers.merge(std::move(new_numbers));
    }

    std::println("{}", std::accumulate(numbers.begin(), numbers.end(), 0));
}

auto Day5::solve_part2(bool test) const noexcept -> void {
    const auto input = trim(get_text(test));
    const auto buttons = input | std::views::split(std::string_view{" "}) |
                         std::views::transform([](const auto s) {
                             const auto sv = std::string_view{s};
                             return sv.substr(1, sv.size() - 2);
                         }) |
                         std::ranges::to<std::vector>();

    std::unordered_set<i32> numbers{0};
    auto modified = false;

    do {
        std::unordered_set<i32> new_numbers;
        for (const auto& button : buttons) {
            for (const auto num : numbers) {
                if (button.starts_with('*')) {
                    const auto mul = str_to_int<i32>(button.substr(1));
                    const auto res = num * mul;
                    if (res > 9999) {
                        new_numbers.emplace(num * mul);
                    }
                } else if (button.starts_with('/')) {
                    const auto div = str_to_int<i32>(button.substr(1));
                    new_numbers.emplace(num / div);
                } else if (button.contains("->")) {
                    const auto first = button.substr(0, button.find_first_of('-'))[0];
                    const auto end = button.substr(button.find_first_of('>') + 1)[0];
                    auto str = std::to_string(num);
                    std::ranges::replace(str, first, end);
                    new_numbers.emplace(str_to_int<i32>(str));
                } else if (button == "oct") {
                    std::stringstream ss;
                    ss << std::oct << num;
                    const auto res = str_to_int<i32>(ss.str());
                    if (res > 9999) {
                        new_numbers.emplace(res);
                    }
                } else if (button == "bksp") {
                    new_numbers.emplace(num / 10);
                } else {
                    const auto res = num * 10 + str_to_int<i32>(button);
                    if (res > 9999) {
                        new_numbers.emplace(res);
                    }
                }
            }
        }
        modified = !new_numbers.empty();
        numbers.merge(std::move(new_numbers));
    } while (modified);

    std::println("{}", std::accumulate(numbers.begin(), numbers.end(), 0));
}

auto Day5::get_day() const noexcept -> i32 {
    return 5;
}
} // namespace aoc2026
