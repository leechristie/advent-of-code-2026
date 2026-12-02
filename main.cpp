#include <iostream>
#include <cassert>

#include "day01.hpp"
#include "day02.hpp"
#include "util.hpp"

namespace
{

    template <typename Solver>
    void solve(Solver solver, Util::PuzzleInput& input)
    {
        std::cout << std::endl << "Day 2 - Fulminating Farmland" << std::endl;
        auto [day2part1, day2part2] = solver(input);
        std::cout << "Part 1: " << day2part1 << std::endl;
        assert(3625 == day2part1);
        std::cout << "Part 2: " << day2part2 << std::endl;
        assert(6007 == day2part2);
    }

    template <typename Benchmarker>
    void benchmark(Benchmarker benchmarker, Util::PuzzleInput& input)
    {
        std::cout << "Time Taken: " << std::flush;
        std::cout << benchmarker(input, 30, 100) << " μs (exc. disk read)" << std::endl;
    }

}

int main()
{

    std::cout << "Advent of Code 2026" << std::endl;

    std::cout << std::endl << "Day 1 - Dusty Shed" << std::endl;
    auto [day1part1, day1part2] = Day01::solve();
    std::cout << "Part 1: " << day1part1 << std::endl;
    assert(51261734 == day1part1);
    std::cout << "Part 2: " << day1part2 << std::endl;
    assert(317759715 == day1part2);

    std::cout << "Time Taken: " << std::flush;
    std::cout << Day01::benchmark(30, 100) << " μs (inc. disk read)" << std::endl;

    auto input2 = Util::PuzzleInput(2);
    solve(Day02::solve, input2);
    benchmark(Day02::benchmark, input2);

}
