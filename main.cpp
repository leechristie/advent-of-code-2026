#include <iostream>

#include "solve.hpp"

#include "day01.hpp"
#include "day02.hpp"
#include "day03.hpp"
#include "day04.hpp"
#include "day05.hpp"
#include "day06.hpp"
#include "day07.hpp"
#include "day08.hpp"
#include "day09.hpp"
#include "day10.hpp"
#include "day11.hpp"

int main()
{

    std::cout << "Advent of Code 2026" << std::endl;

    // std::cout << std::endl << "Day 1 - Dusty Shed" << std::endl;
    // auto input1 = Input::PuzzleInput(1);
    // Solve::solve(Day01::solve, input1, 51261734, 317759715);
    //
    // std::cout << std::endl << "Day 2 - Fulminating Farmland" << std::endl;
    // auto input2 = Input::PuzzleInput(2);
    // Solve::solve(Day02::solve, input2, 3625, 6007);
    //
    // std::cout << std::endl << "Day 3 - Foggy Forest" << std::endl;
    // auto input3 = Input::PuzzleInput(3);
    // Solve::solve(Day03::solve, input3, 309, 1321);
    //
    // std::cout << std::endl << "Day 4 - Perilous Pier" << std::endl;
    // auto input4 = Input::PuzzleInput(4);
    // Solve::solve(Day04::solve, input4, 8005, 1965);
    //
    // std::cout << std::endl << "Day 5 - Rhythmic Factory" << std::endl;
    // auto input5 = Input::PuzzleInput(5);
    // Solve::solve(Day05::solve, input5, 17661, 42533537);
    //
    // std::cout << std::endl << "Day 6 - Obscured Airfield" << std::endl;
    // auto input6 = Input::PuzzleInput(6);
    // Solve::solve(Day06::solve, input6, 603, std::pair{27, 45});
    //
    // std::cout << std::endl << "Day 7 - Lava Flows" << std::endl;
    // auto input7 = Input::PuzzleInput(7);
    // Solve::solve(Day07::solve, input7, std::pair{14174, 16656});
    //
    // std::cout << std::endl << "Day 8 - Word Pass" << std::endl;
    // auto input8 = Input::PuzzleInput(8);
    // Solve::solve(Day08::solve, input8, std::string("dqgcpfcbfqgcbvdq"), std::string("pfvdqgbcpfvdqqfb"));
    //
    // std::cout << std::endl << "Day 9 - Peaceful Parlor" << std::endl;
    // auto input9 = Input::PuzzleInput(9);
    // Solve::solve(Day09::solve, input9, static_cast<std::uint64_t>(8039704492));
    //
    // std::cout << std::endl << "Day 10 - Icy Expanse" << std::endl;
    // auto input10 = Input::PuzzleInput(10);
    // Solve::solve(Day10::solve, input10, 26040268800);

    asm volatile("" ::: "memory");
    const auto start = std::chrono::steady_clock::now();
    asm volatile("" ::: "memory");
    std::cout << std::endl << "Day 11 - Sprawling Warehouse" << std::endl;
    auto input11 = Input::PuzzleInput(11);
    Day11::solve(input11);
    asm volatile("" ::: "memory");
    const auto end = std::chrono::steady_clock::now();
    asm volatile("" ::: "memory");
    const std::chrono::duration<float, std::micro> elapsed = end - start;
    std::cout << "Time Taken: " <<  elapsed.count() << " microseconds" << std::endl;

}
