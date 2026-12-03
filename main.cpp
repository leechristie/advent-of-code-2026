#include <iostream>
#include <vector>

#include "solve.hpp"
#include "grid.hpp"

#include "day01.hpp"
#include "day02.hpp"
#include "day03.hpp"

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

    std::cout << std::endl << "Day 3 - Foggy Forest" << std::endl;
    auto input3 = Input::PuzzleInput("#.###\n.##.#\n##.##\n.#.#.\n.##.#\n.....\n");
    // auto input3 = Input::PuzzleInput("#.#.#\n.....\n#.#.#\n.....\n#.#.#\n");
    // auto input3 = Input::PuzzleInput("#####\n#####\n#####\n#####\n#####\n");
    // auto input3 = Input::PuzzleInput(3);
    Day03::solve(input3);

}
