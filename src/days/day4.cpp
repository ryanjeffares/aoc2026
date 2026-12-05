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
    const auto len =
        std::ranges::max(strs | std::views::transform([](const auto& s) { return s.size(); }));

    for (auto i = 0_uz; i < len; i++) {
        const auto chars = strs | std::views::transform([i](const auto& s) {
                               if (i >= s.size()) {
                                   return '?';
                               } else {
                                   return s[i];
                               }
                           }) |
                           std::ranges::to<std::set>();
        if (chars.size() > 2 || (chars.size() >= 2 && !chars.contains('?'))) {
            return false;
        }
    }

    return true;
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
    auto total = 0_uz;

    for (const auto& line : get_lines(test)) {
        total += shortest_repeating_substring(line);
    }

    std::println("{}", total);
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
