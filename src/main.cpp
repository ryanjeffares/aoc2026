#include "aoc2026.hpp"

#include "days/day1.hpp"
#include "days/day2.hpp"
#include "days/day3.hpp"
#include "days/day4.hpp"
#include "days/day5.hpp"
#include "days/day6.hpp"
#include "days/day7.hpp"
#include "solver.hpp"

#include <algorithm>
#include <array>
#include <charconv>
#include <cstring>
#include <format>
#include <limits>
#include <memory>
#include <print>
#include <ranges>
#include <string_view>
#include <system_error>

auto help() -> void {
    std::println("aoc2026");
    std::println();
    std::println("Usage:");
    std::println("\taoc2026.exe INPUTS_DIR {{1,2,3,...}} [--test]");
}

auto main(aoc2026::i32 argc, const char** argv) -> aoc2026::i32 {
    if (argc != 3 && argc != 4) {
        help();
        return 1;
    }

    if (argc == 4 && std::strcmp(argv[3], "--test") != 0) {
        help();
        return 1;
    }

    const auto inputs_dir = argv[1];
    const std::array<std::unique_ptr<aoc2026::Solver>, 7> solvers{
        std::make_unique<aoc2026::Day1>(inputs_dir),
        std::make_unique<aoc2026::Day2>(inputs_dir),
        std::make_unique<aoc2026::Day3>(inputs_dir),
        std::make_unique<aoc2026::Day4>(inputs_dir),
        std::make_unique<aoc2026::Day5>(inputs_dir),
        std::make_unique<aoc2026::Day6>(inputs_dir),
        std::make_unique<aoc2026::Day7>(inputs_dir),
    };

    const auto test = argc == 4;

    std::ranges::for_each(
        std::string_view{argv[2]} | std::views::split(std::string_view{","}) |
            std::views::transform([](auto&& split) {
                std::string_view str{split};
                aoc2026::usize day;
                const auto [ptr, err] = std::from_chars(str.data(), str.data() + str.size(), day);
                if (err == std::errc()) {
                    return day;
                }

                std::println("Invalid int: {}", str);
                return std::numeric_limits<aoc2026::usize>::max();
            }),
        [&](auto&& day) {
            if (day <= solvers.size()) {
                solvers[day - 1]->solve(test);
            }
        });
}
