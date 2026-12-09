#pragma once

#include <iostream>

#include "benchmark.hpp"
#include "input.hpp"

namespace Solve
{

    [[maybe_unused]] constexpr int UNSOLVED = -1;

    inline void print_part(int part_number, int actual)
    {
        std::cout << "Part " << part_number << ": " << actual << std::endl;
    }

    inline void print_part(int part_number, std::uint64_t actual)
    {
        std::cout << "Part " << part_number << ": " << actual << std::endl;
    }

    inline void print_part(int part_number, const std::string& actual)
    {
        std::cout << "Part " << part_number << ": " << actual << std::endl;
    }

    inline void print_part(int part_number, const std::pair<int, int>& actual)
    {
        std::cout << "Part " << part_number << ": " << actual.first << "," << actual.second << std::endl;
    }

    template <typename Solver>
    [[maybe_unused]] void solve(Solver solver, Input::PuzzleInput& input)
    {
        auto [actual1, _] = solver(input);
        print_part(1, actual1);
        std::cout << "Part 2: " << std::endl;
    }

    template <typename Solver, typename Part1>
    [[maybe_unused]] void solve(Solver solver, Input::PuzzleInput& input, [[maybe_unused]] const Part1 expected1)
    {
        auto [actual1, actual2] = solver(input);
        print_part(1, actual1);
        if (actual1 != expected1)
        {
            throw std::runtime_error("incorrect value for part 1");
        }
        std::cout << "Part 2: " << std::endl;
        Benchmark::benchmark(solver, input, expected1);
    }

    template <typename Solver, typename Part1, typename Part2>
    [[maybe_unused]] void solve(Solver solver, Input::PuzzleInput& input, [[maybe_unused]] const Part1 expected1, [[maybe_unused]] const Part2 expected2)
    {
        auto [actual1, actual2] = solver(input);
        print_part(1, actual1);
        if (actual1 != expected1)
        {
            throw std::runtime_error("incorrect value for part 1");
        }
        print_part(2, actual2);
        if (actual2 != expected2)
        {
            throw std::runtime_error("incorrect value for part 2");
        }
        Benchmark::benchmark(solver, input, expected1, expected2);
    }

}
