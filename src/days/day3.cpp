#include "day3.hpp"
#include <algorithm>

namespace aoc2026 {
Day3::Day3(std::filesystem::path&& inputs_dir) : Solver{std::move(inputs_dir)} {
}

auto Day3::solve_part1(bool test) const noexcept -> void {
    const auto grid = get_all_lines(test);
    const auto width = grid[0].size();
    const auto height = grid.size();

    const auto in_range = [&](usize x, usize y) -> bool { return x < width && y < height; };
    auto count = 0;

    for (auto y = 0_uz; y < height; y++) {
        const auto& line = grid[y];

        for (auto x = 0_uz; x < width; x++) {
            if (line[x] != '#') {
                continue;
            }

            for (auto x1 = x + 1; x1 < width; x1++) {
                if (line[x1] != '#') {
                    continue;
                }
                const auto len = x1 - x;
                if (in_range(x, y + len) && grid[y + len][x] == '#' && in_range(x + len, y + len) &&
                    grid[y + len][x + len] == '#') {
                    count += 1;
                }
            }
        }
    }

    std::println("{}", count);
}

auto Day3::solve_part2(bool) const noexcept -> void {
}

auto Day3::get_day() const noexcept -> i32 {
    return 3;
}
} // namespace aoc2026
