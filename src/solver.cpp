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
    const auto time = [](i32 day, i32 part, auto f) {
        const auto start = std::chrono::steady_clock::now();
        f();
        const auto end = std::chrono::steady_clock::now();
        const auto duration =
            std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

        if (duration < 1000) {
            std::println("Completed day {} part {} in {} ns", day, part, duration);
        } else if (duration < 1000000) {
            std::println(
                "Completed day {} part {} in {} us",
                day,
                part,
                static_cast<f32>(duration) / 1000.0f);
        } else if (duration < 1000000000) {
            std::println(
                "Completed day {} part {} in {} ms",
                day,
                part,
                static_cast<f32>(duration) / 1000000.0f);
        } else if (duration < 1000000000000) {
            std::println(
                "Completed day {} part {} in {} s",
                day,
                part,
                static_cast<f32>(duration) / 1000000000.0f);
        }
    };

    time(get_day(), 1, [test, this] { solve_part1(test); });
    time(get_day(), 2, [test, this] { solve_part2(test); });
}

auto Solver::get_text(bool test) const noexcept -> std::string {
    std::ifstream stream{get_path(test)};
    std::stringstream string_stream;
    string_stream << stream.rdbuf();
    return string_stream.str();
}

#ifdef __cpp_lib_generator
auto Solver::get_lines(bool test) const noexcept -> std::generator<const std::string&> {
    std::ifstream stream{get_path(test)};
    for (std::string line; std::getline(stream, line);) {
        co_yield line;
    }
}
#else
auto Solver::get_lines(bool test) const noexcept -> std::vector<std::string> {
    std::vector<std::string> v;
    std::ifstream stream{get_path(test)};
    for (std::string line; std::getline(stream, line);) {
        v.push_back(std::move(line));
    }
    return v;
}
#endif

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
