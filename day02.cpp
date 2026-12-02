#include "day02.hpp"

#include <utility>
#include <chrono>
#include <cassert>

#include "util.hpp"
#include "input.hpp"

namespace
{

    int calc_remainder(const char instruction)
    {
        switch (instruction)
        {
        case 'r':
            return 0;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
        default:
            assert(false);
            return 0;
        }
    }


}

namespace Day02
{

    std::pair<int, int> solve(const Input::PuzzleInput& input)
    {

        std::array<int, 6> counts_of_instructions {};

        int part1 {};
        for (const char& c: input.view())
        {
            if (c == '\n')
            {
                break;
            }
            const int remainder = calc_remainder(c);
            counts_of_instructions[remainder]++;
            do
            {
                part1++;
            } while (part1 % 6 != remainder);
        }

        int part2 {};
        for (const int remainder: {0, 5, 4, 3, 2, 1})
        {
            if (const int count = counts_of_instructions[remainder]; count > 0)
            {
                for (int i = 0; i < count; i++)
                {
                    do
                    {
                        part2++;
                    } while (part2 % 6 != remainder);
                }
            }
        }

        return {part1, part2};

    }

}