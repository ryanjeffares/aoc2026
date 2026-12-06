#include "day4.hpp"

#include <algorithm>
#include <ranges>
#include <set>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc2026 {
Day4::Day4(std::filesystem::path&& inputs_dir) : Solver{std::move(inputs_dir)} {
}

static auto substrings_match(const std::vector<std::string_view>& strs) noexcept -> bool {
    return std::ranges::all_of(
        std::views::iota(0_uz, std::ranges::max(strs | std::views::transform([](const auto& s) {
                                                    return s.size();
                                                }))),
        [&strs](const auto i) {
            return [](const std::set<char>& set) -> bool {
                return set.size() == 1 || (set.size() == 2 && set.contains('?'));
            }(strs | std::views::transform([i](const auto& s) {
                       if (i >= s.size()) {
                           return '?';
                       } else {
                           return s[i];
                       }
                   }) | std::ranges::to<std::set>());
        });
}

static auto shortest_repeating_substring(std::string_view s) noexcept -> usize {
    for (auto len = 1_uz; len < s.size(); len++) {
        std::vector<std::string_view> chunks;
        for (auto start = 0_uz; start < s.size(); start += len) {
            chunks.push_back(s.substr(start, len));
        }

        if (substrings_match(chunks)) {
            return len;
        }
    }

    return s.size();
}

auto Day4::solve_part1(bool test) const noexcept -> void {
    std::println(
        "{}", std::ranges::fold_left(get_lines(test), 0_uz, [](const auto count, const auto& line) {
            return count + shortest_repeating_substring(line);
        }));
}

auto Day4::solve_part2(bool test) const noexcept -> void {
    std::println(
        "{}",
        shortest_repeating_substring(
            std::ranges::fold_left(get_lines(test), std::string{}, std::plus<>())));
}

auto Day4::get_day() const noexcept -> i32 {
    return 4;
}
} // namespace aoc2026
