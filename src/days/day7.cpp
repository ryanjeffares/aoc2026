#include <format>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <variant>
#include <vector>

#include "aoc2026.hpp"
#include "day7.hpp"

namespace aoc2026 {
struct Point {
    i32 x{};
    i32 y{};
};

struct RelativePoint {
    std::string from;
    i32 x_offset{};
    i32 y_offset{};
};

struct BetweenPoint {
    std::string a, b;
};

using PointVariant = std::variant<aoc2026::Point, aoc2026::RelativePoint, aoc2026::BetweenPoint>;
using PointMap = std::unordered_map<std::string, std::vector<PointVariant>>;

Day7::Day7(std::filesystem::path&& inputs_dir) : Solver{std::move(inputs_dir)} {
}

[[maybe_unused]] static auto print_map(const PointMap& map) noexcept -> void {
    for (const auto& [name, variants] : map) {
        std::print("{{{}, [", name);

        for (auto i = 0_uz; i < variants.size(); i++) {
            std::print(
                "{}",
                std::visit(
                    [](auto&& arg) {
                        using T = std::decay_t<decltype(arg)>;
                        if constexpr (std::is_same_v<T, aoc2026::Point>) {
                            return std::format("Point{{x={}, y={}}}", arg.x, arg.y);
                        } else if constexpr (std::is_same_v<T, aoc2026::RelativePoint>) {
                            return std::format(
                                "RelativePoint{{from={}, x_offset={}, y_offset={}}}",
                                arg.from,
                                arg.x_offset,
                                arg.y_offset);
                        } else if constexpr (std::is_same_v<T, aoc2026::BetweenPoint>) {
                            return std::format("BetweenPoint{{a={}, b={}}}", arg.a, arg.b);
                        }
                    },
                    variants[i]));
            if (i < variants.size() - 1) {
                std::print(", ");
            }
        }

        std::println("]}}");
    }
}

static auto find_point(const std::string& name, const PointMap& map) noexcept
    -> std::optional<Point> {
    if (!map.contains(name)) {
        return std::nullopt;
    }

    for (const auto& point : map.at(name)) {
        if (const auto p = std::visit(
                [&](auto&& arg) -> std::optional<Point> {
                    using T = std::decay_t<decltype(arg)>;
                    if constexpr (std::is_same_v<T, aoc2026::Point>) {
                        return arg;
                    } else if constexpr (std::is_same_v<T, aoc2026::RelativePoint>) {
                        const auto& from = find_point(arg.from, map);
                        if (from.has_value()) {
                            return Point{.x = from->x + arg.x_offset, .y = from->y + arg.y_offset};
                        }
                        return std::nullopt;
                    } else if constexpr (std::is_same_v<T, aoc2026::BetweenPoint>) {
                        const auto& a = find_point(arg.a, map);
                        const auto& b = find_point(arg.b, map);
                        if (a.has_value() && b.has_value()) {
                            return Point{.x = (a->x + b->x) / 2, .y = (a->y + b->y) / 2};
                        }
                        return std::nullopt;
                    }
                },
                point);
            p.has_value()) {
            return p;
        }
    }

    return std::nullopt;
}

[[maybe_unused]] static auto simplify_map(PointMap& map) noexcept -> void {
    for (auto& [name, variants] : map) {
        auto point = find_point(name, map);
        if (point.has_value()) {
            variants.clear();
            variants.emplace_back(point.value());
        }
    }
}

#ifdef __cpp_lib_generator
static auto get_map(std::generator<const std::string&> vec) noexcept -> PointMap {
#else
static auto get_map(std::vector<std::string>&& vec) noexcept -> PointMap {
#endif
    PointMap map;

    for (const auto& line : vec) {
        const auto name = line.substr(0, line.find_first_of(' '));
        const auto line_view = std::string_view{line};

        switch (line[name.size() + 4]) {
            case 'a': {
                const auto x = line_view.substr(
                    name.size() + 7, line_view.find_first_of(',') - name.size() + 7);
                const auto y = line_view.substr(line_view.find_first_of(',') + 1);
                map[name].emplace_back(Point{.x = str_to_int<i32>(x), .y = str_to_int<i32>(y)});
                break;
            }
            case 'b': {
                const auto points = line_view.substr(name.size() + 12);
                const auto a = points.substr(0, points.find_first_of(' '));
                const auto b = points.substr(a.size() + 5);
                map[name].emplace_back(BetweenPoint{.a = std::string{a}, .b = std::string{b}});
                break;
            }
            default: {
                const auto rest = line_view.substr(name.size() + 4);
                const auto offsets = rest.substr(0, rest.find_first_of(' '));
                const auto from = rest.substr(offsets.size() + 6);
                const auto x_offset_str = offsets.substr(0, offsets.find_first_of(','));
                const auto y_offset_str = offsets.substr(offsets.find_first_of(',') + 1);
                const auto x_offset = str_to_int<i32>(x_offset_str.substr(1)) *
                                      (x_offset_str.starts_with('-') ? -1 : 1);
                const auto y_offset = str_to_int<i32>(y_offset_str.substr(1)) *
                                      (y_offset_str.starts_with('-') ? -1 : 1);
                map[name].emplace_back(
                    RelativePoint{
                        .from = std::string{from}, .x_offset = x_offset, .y_offset = y_offset});
                break;
            }
        }
    }

    return map;
}

auto Day7::solve_part1(bool test) const noexcept -> void {
    const auto map = get_map(get_lines(test));
    const auto point = find_point("SHOVEL", map);
    std::println("{},{}", point->x, point->y);
}

auto Day7::solve_part2(bool test) const noexcept -> void {
    auto map = get_map(get_lines(test));
    simplify_map(map);
    print_map(map);
}

auto Day7::get_day() const noexcept -> i32 {
    return 7;
}
} // namespace aoc2026
