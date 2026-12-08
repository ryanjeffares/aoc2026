#ifndef SOLVER_HPP
#define SOLVER_HPP

#include "aoc2026.hpp"

#include <filesystem>
#ifdef __cpp_lib_generator
#include <generator>
#endif
#include <string>
#include <vector>

namespace aoc2026 {
class Solver {
public:
    Solver(std::filesystem::path&& inputs_dir);
    virtual ~Solver() = default;

    auto solve(bool test) const noexcept -> void;

protected:
    virtual auto solve_part1(bool test) const noexcept -> void = 0;
    virtual auto solve_part2(bool test) const noexcept -> void = 0;
    [[nodiscard]] virtual auto get_day() const noexcept -> i32 = 0;

    [[nodiscard]] auto get_text(bool test) const noexcept -> std::string;
#ifdef __cpp_lib_generator
    [[nodiscard]] auto get_lines(bool test) const noexcept -> std::generator<const std::string&>;
#else
    [[nodiscard]] auto get_lines(bool test) const noexcept -> std::vector<std::string>;
#endif
    [[nodiscard]] auto get_all_lines(bool test) const noexcept -> std::vector<std::string>;

private:
    [[nodiscard]] auto get_path(bool test) const noexcept -> std::filesystem::path;

    std::filesystem::path m_inputs_dir;
}; // class Solver
} // namespace aoc2026

#endif // #ifndef SOLVER_HPP
