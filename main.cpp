#include <iostream>
#include <vector>

#include "solve.hpp"
#include "grid.hpp"

#include "day01.hpp"
#include "day02.hpp"
#include "day03.hpp"
#include "day04.hpp"
#include "day05.hpp"
#include "day06.hpp"
#include "day07.hpp"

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

    std::cout << std::endl << "Day 7 - Lava Flows" << std::endl;
    auto example7 = Input::PuzzleInput("A is at 10606,13707\nB is +17,-161 from A\nC is -91,+60 from D\nE is at 10379,13888\nG is +0,-0 from H\nSHOVEL is between F and C\nF is at 9960,13817\nD is between E and B\n");
    Day07::solve(example7);
    // auto input7 = Input::PuzzleInput(7);
    // Day07::solve(input7);

}
