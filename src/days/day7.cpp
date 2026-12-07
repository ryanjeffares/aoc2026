#include <format>
#include <generator>
#include <string>
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <variant>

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
} // namespace aoc2026

template<>
struct std::formatter<aoc2026::Point> {
    static auto format(const aoc2026::Point& point, std::format_context& context) {
        return std::format_to(context.out(), "Point{{x={}, y={}}}", point.x, point.y);
    }
};

template<>
struct std::formatter<aoc2026::RelativePoint> {
    static auto format(const aoc2026::RelativePoint& point, std::format_context& context) {
        return std::format_to(
            context.out(),
            "RelativePoint{{from={}, x={}, y={}}}",
            point.from,
            point.x_offset,
            point.y_offset);
    }
};

template<>
struct std::formatter<aoc2026::BetweenPoint> {
    static auto format(const aoc2026::BetweenPoint& point, std::format_context& context) {
        return std::format_to(context.out(), "BetweenPoint{{a={}, b={}}}", point.a, point.b);
    }
};

template<>
struct std::formatter<std::variant<aoc2026::Point, aoc2026::RelativePoint, aoc2026::BetweenPoint>> {
    static auto format(
        const std::variant<aoc2026::Point, aoc2026::RelativePoint, aoc2026::BetweenPoint>& variant,
        std::format_context& context) {
        return std::visit(
            [&](auto&& arg) {
                using T = std::decay_t<decltype(arg)>;
                if constexpr (std::is_same_v<T, aoc2026::Point>) {
                    return std::formatter<aoc2026::Point>::format(arg, context);
                } else if constexpr (std::is_same_v<T, aoc2026::RelativePoint>) {
                    return std::formatter<aoc2026::RelativePoint>::format(arg, context);
                } else if constexpr (std::is_same_v<T, aoc2026::BetweenPoint>) {
                    return std::formatter<aoc2026::BetweenPoint>::format(arg, context);
                }
            },
            variant);
    }
};

namespace aoc2026 {
Day7::Day7(std::filesystem::path&& inputs_dir) : Solver{std::move(inputs_dir)} {
}

#if 0
static auto print_map(
    const std::unordered_map<std::string, std::variant<Point, RelativePoint, BetweenPoint>>&
        map) noexcept -> void {
    for (const auto& [name, variant] : map) {
        std::print("{{{}, ", name);
        std::visit(
            [](auto&& arg) {
                using T = std::decay_t<decltype(arg)>;
                if constexpr (std::is_same_v<T, aoc2026::Point>) {
                    std::println("Point{{x={}, y={}}}", arg.x, arg.y);
                } else if constexpr (std::is_same_v<T, aoc2026::RelativePoint>) {
                    std::println(
                        "RelativePoint{{from={}, x_offset={}, y_offset={}}}",
                        arg.from,
                        arg.x_offset,
                        arg.y_offset);
                } else if constexpr (std::is_same_v<T, aoc2026::BetweenPoint>) {
                    std::println("BetweenPoint{{a={}, b={}}}", arg.a, arg.b);
                }
            },
            variant);
    }
}
#endif

static auto find_point(
    const std::string& name,
    const std::unordered_map<std::string, std::variant<Point, RelativePoint, BetweenPoint>>&
        map) noexcept -> Point {
    return std::visit(
        [&](auto&& arg) {
            using T = std::decay_t<decltype(arg)>;
            if constexpr (std::is_same_v<T, aoc2026::Point>) {
                return arg;
            } else if constexpr (std::is_same_v<T, aoc2026::RelativePoint>) {
                const auto& from = find_point(arg.from, map);
                return Point{.x = from.x + arg.x_offset, .y = from.y + arg.y_offset};
            } else if constexpr (std::is_same_v<T, aoc2026::BetweenPoint>) {
                const auto& a = find_point(arg.a, map);
                const auto& b = find_point(arg.b, map);
                return Point{.x = (a.x + b.x) / 2, .y = (a.y + b.y) / 2};
            }
        },
        map.at(name));
}

static auto get_map(std::vector<std::string>&& vec) noexcept
    -> std::unordered_map<std::string, std::variant<Point, RelativePoint, BetweenPoint>> {
    std::unordered_map<std::string, std::variant<Point, RelativePoint, BetweenPoint>> map;

    for (const auto& line : vec) {
        auto name = line.substr(0, line.find_first_of(' '));
        const auto line_view = std::string_view{line};

        switch (line[name.size() + 4]) {
            case 'a': {
                const auto x = line_view.substr(
                    name.size() + 7, line_view.find_first_of(',') - name.size() + 7);
                const auto y = line_view.substr(line_view.find_first_of(',') + 1);
                map.emplace(
                    std::move(name), Point{.x = str_to_int<i32>(x), .y = str_to_int<i32>(y)});
                break;
            }
            case 'b': {
                const auto points = line_view.substr(name.size() + 12);
                const auto a = points.substr(0, points.find_first_of(' '));
                const auto b = points.substr(a.size() + 5);
                map.emplace(
                    std::move(name), BetweenPoint{.a = std::string{a}, .b = std::string{b}});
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
                map.emplace(
                    std::move(name),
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
    std::println("{},{}", point.x, point.y);
}

auto Day7::solve_part2(bool test) const noexcept -> void {
    const auto map = get_map(get_lines(test));
    const auto point = find_point("X", map);
    std::println("{},{}", point.x, point.y);
}

auto Day7::get_day() const noexcept -> i32 {
    return 7;
}
} // namespace aoc2026
