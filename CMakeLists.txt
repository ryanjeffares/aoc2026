cmake_minimum_required(VERSION 4.1)
project(aoc2026)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(
    aoc2026

    src/main.cpp
    src/solver.cpp
    src/days/day1.cpp
    src/days/day2.cpp
    src/days/day3.cpp
    src/days/day4.cpp
    src/days/day5.cpp
    src/days/day6.cpp
    src/days/day7.cpp
)

if (MSVC)
    target_compile_options(aoc2026 PRIVATE /W4 /WX)
else ()
    target_compile_options(aoc2026 PRIVATE -Wall -Wextra -Wpedantic -Werror -Wconversion)
endif ()

target_include_directories(aoc2026 PRIVATE src/)
