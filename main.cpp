#include <fstream>
#include <unordered_map>
#include <iostream>
#include <cassert>

#include "day01.hpp"
#include "day02.hpp"
#include "util.hpp"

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
    std::cout << Day01::benchmark(30, 100) << " μs" << std::endl;

    std::cout << std::endl << "Day 2 - Fulminating Farmland" << std::endl;
    auto [day2part1, day2part2] = Day02::solve();
    std::cout << "Part 1: " << day2part1 << std::endl;
    assert(3625 == day2part1);
    std::cout << "Part 2: " << day2part2 << std::endl;
    assert(6007 == day2part2);

    std::cout << "Time Taken: " << std::flush;
    std::cout << Day02::benchmark(30, 100) << " μs" << std::endl;

    std::cout << std::endl;
    auto input1 = Util::PuzzleInput(1);
    std::cout << "Day 1 input length = " << input1 << std::endl;
    std::cout << "    = \"" << input1.view() << "\"";
    auto input2 = Util::PuzzleInput(2);
    std::cout << "Day 2 input length = " << input2 << std::endl;
    std::cout << "    = \"" << input2.view() << "\"";

}
