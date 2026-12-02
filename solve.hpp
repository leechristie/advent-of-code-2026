#pragma once

#include <iostream>
#include <cassert>

#include "benchmark.hpp"
#include "input.hpp"

namespace Solve
{

    template <typename Solver>
    [[maybe_unused]] void solve(Solver solver, Input::PuzzleInput& input)
    {
        auto [actual1, _] = solver(input);
        std::cout << "Part 1: " << actual1 << std::endl;
    }

    template <typename Solver>
    [[maybe_unused]] void solve(Solver solver, Input::PuzzleInput& input, [[maybe_unused]] const int expected1)
    {
        auto [actual1, actual2] = solver(input);
        std::cout << "Part 1: " << actual1 << std::endl;
        assert(actual1 == expected1);
        std::cout << "Part 2: " << actual2 << std::endl;
    }

    template <typename Solver>
    [[maybe_unused]] void solve(Solver solver, Input::PuzzleInput& input, [[maybe_unused]] const int expected1, [[maybe_unused]] const int expected2)
    {
        auto [actual1, actual2] = solver(input);
        std::cout << "Part 1: " << actual1 << std::endl;
        assert(actual1 == expected1);
        std::cout << "Part 2: " << actual2 << std::endl;
        assert(actual2 == expected2);
        Benchmark::benchmark(solver, input, expected1, expected2);
    }

}
