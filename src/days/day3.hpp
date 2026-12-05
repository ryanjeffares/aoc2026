#ifndef DAY3_HPP
#define DAY3_HPP

#include "aoc2026.hpp"
#include "solver.hpp"

namespace aoc2026 {
class Day3 : public Solver {
public:
    Day3(std::filesystem::path&& inputs_dir);

protected:
    auto solve_part1(bool test) const noexcept -> void override;
    auto solve_part2(bool test) const noexcept -> void override;
    [[nodiscard]] auto get_day() const noexcept -> i32 override;
};
} // namespace aoc2026

#endif // #ifndef DAY3_HPP
