#include "solver.hpp"

#include <chrono>
#include <format>
#include <fstream>
#include <print>
#include <sstream>

namespace aoc2026 {
Solver::Solver(std::filesystem::path&& inputs_dir) : m_inputs_dir{std::move(inputs_dir)} {
}

auto Solver::solve(bool test) const noexcept -> void {
    {
        const auto start = std::chrono::steady_clock::now();
        solve_part1(test);
        const auto end = std::chrono::steady_clock::now();
        const auto duration =
            std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
        std::println("Completed part 1 in {} ns", duration);
    }

    {
        const auto start = std::chrono::steady_clock::now();
        solve_part2(test);
        const auto end = std::chrono::steady_clock::now();
        const auto duration =
            std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
        std::println("Completed part 2 in {} ns", duration);
    }
}

auto Solver::get_text(bool test) const noexcept -> std::string {
    std::ifstream stream{get_path(test)};
    std::stringstream string_stream;
    string_stream << stream.rdbuf();
    return string_stream.str();
}

auto Solver::get_lines(bool test) const noexcept -> std::generator<const std::string&> {
    std::ifstream stream{get_path(test)};
    for (std::string line; std::getline(stream, line);) {
        co_yield line;
    }
}

auto Solver::get_all_lines(bool test) const noexcept -> std::vector<std::string> {
    std::vector<std::string> vec;
    for (const auto& line : get_lines(test)) {
        vec.push_back(line);
    }
    return vec;
}

auto Solver::get_path(bool test) const noexcept -> std::filesystem::path {
    return m_inputs_dir / (std::format("day{}", get_day()) + (test ? ".test.txt" : ".txt"));
}
} // namespace aoc2026
