#include <iostream>
#include <numeric>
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

namespace
{

    std::string expand_string(const char * seed, const std::size_t start, const std::size_t length)
    {

        std::string expanded = std::string(seed);

        expanded += expanded[0];

        std::size_t copy_size = 2;
        std::size_t copy_from_begin = 1;

        while (true)
        {
            for (std::size_t i = (copy_from_begin + copy_size) - 1; i >= copy_from_begin; i--)
            {
                expanded += expanded[i];
                if (expanded.size() >= start + length - 1)
                {
                    return expanded;
                }
            }
            copy_size++;
            copy_from_begin++;
        }

    }

    void part1(const char * seed, const std::size_t start, const std::size_t length)
    {

        std::string expanded = expand_string(seed, start, length);

        std::string part1 = expanded.substr(expanded.length() - length, expanded.length());

        std::cout << "Part 1: " << part1 << std::endl;

    }

}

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

    std::cout << std::endl << "Day 8 - Word Pass" << std::endl;
    part1("abcde", 60, 8);
    part1("vpfbcgqd", 1400, 16); // CORRECT: "dqgcpfcbfqgcbvdq"

    std::cout << "uint64_t max: " << std::numeric_limits<std::uint64_t>::max() << std::endl;
    std::cout << "y =            1000000000000001400" << std::endl;
    std::cout << "8y + 1 =       8000000000000011201" << std::endl;
    std::cout << "sqrt(8y + 1) =         ~2828427124.746" << std::endl;
    std::cout << "rnd up, sq =   " << (2828427125 * 2828427125) << std::endl;
    std::cout << "rnd down, sq = " << (2828427124 * 2828427124) << std::endl;

}
