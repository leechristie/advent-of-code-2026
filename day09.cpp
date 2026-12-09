#include "day09.hpp"

#include <utility>

#include "grid.hpp"
#include "input.hpp"
#include "solve.hpp"

namespace
{

    enum HasConnection : std::uint8_t
    {
        NO,
        YES,
        MAYBE
    };

    char symbol_for_code(const uint8_t connections_in_base3)
    {
        static constexpr char LOOKUP[81] = {
            '\0', '\0', '\0', '\0',  'L',  'L', '\0',  'L',  'L',
            '\0',  '|',  '|',  'F', '\0',  'F',  'F',  '|',  '.',
            '\0',  '|',  '|',  'F',  'L',  '.',  'F',  '.',  '.',
            '\0',  'J',  'J',  '-', '\0',  '-',  '-',  'J',  '.',
             '7', '\0',  '7', '\0', '\0', '\0',  '7', '\0',  '7',
             '7',  'J',  '.',  '-', '\0',  '-',  '.',  'J',  '.',
            '\0',  'J',  'J',  '-',  'L',  '.',  '-',  '.',  '.',
             '7',  '|',  '.',  'F', '\0',  'F',  '.',  '|',  '.',
             '7',  '.',  '.',  '.',  'L',  '.',  '.',  '.',  '.'
        };
        return LOOKUP[connections_in_base3];
    }

    bool infer_symbol(Grid2D::Grid<char>& grid, const size_t y, const size_t x)
    {

        if (grid.at(y, x) != '.')
            return false;

        const char north = y == 0 ? '#' : grid.at(y-1, x);
        const HasConnection north_connection =
            north == '#' || north == 'L' || north == 'J' || north == '-' ? NO :
            north == 'F' || north == '7' || north == '|' ? YES : MAYBE;

        const char east = x == grid.width() - 1 ? '#' : grid.at(y, x + 1);
        const HasConnection east_connection =
            east == '#' || east == 'L' || east == 'F' || east == '|' ? NO :
            east == 'J' || east == '7' || east == '-' ? YES : MAYBE;

        const char south = y == grid.height() - 1 ? '#' : grid.at(y + 1, x);
        const HasConnection south_connection =
            south == '#' || south == '7' || south == 'F' || south == '-' ? NO :
            south == 'J' || south == 'L' || south == '|' ? YES : MAYBE;

        const char west = x == 0 ? '#' : grid.at(y, x - 1);
        const HasConnection west_connection =
            west == '#' || west == '7' || west == 'J' || west == '|' ? NO :
            west == 'F' || west == 'L' || west == '-' ? YES : MAYBE;

        const char s = symbol_for_code(north_connection
                                       + east_connection * 3
                                       + south_connection * 3 * 3
                                       + west_connection * 3 * 3 * 3);

        assert(s != '\0');
        if (s == '.')
        {
            return false;
        }
        grid.set(y, x, s);
        return true;

    }

    void infer_traces(Grid2D::Grid<char>& grid)
    {

        bool continue_looping;
        do
        {
            continue_looping = false;
            for (std::size_t y {}; y < grid.height(); y++)
            {
                for (std::size_t x {}; x < grid.width(); x++)
                {
                    if (infer_symbol(grid, y, x))
                    {
                        continue_looping = true;
                    }
                }
            }
        } while (continue_looping);

    }

    std::uint64_t calculate_cost(const char trace, const std::size_t y, const std::size_t x)
    {

        std::uint64_t base;
        if (trace == '|') base = 2;
        else if (trace == '-') base = 3;
        else if (trace == 'F') base = 5;
        else if (trace == '7') base = 7;
        else if (trace == 'L') base = 11;
        else if (trace == 'J') base = 13;
        else return 0;

        const std::uint64_t top_position = y;
        const std::uint64_t left_position = x * 1000;

        return base * (1 + top_position + left_position);

    }

    std::uint64_t calculate_cost(const Grid2D::Grid<char>& grid)
    {
        std::uint64_t cost {};
        for (std::size_t y {}; y < grid.height(); y++)
        {
            for (std::size_t x {}; x < grid.width(); x++)
            {
                cost += calculate_cost(grid.at(y, x), y, x);
            }
        }
        return cost;
    }

}

namespace Day09
{

    std::pair<std::uint64_t, int> solve(Input::PuzzleInput& input)
    {

        Grid2D::Grid<char> grid {input};

        infer_traces(grid);

        const std::uint64_t part1 = calculate_cost(grid);

        return {part1, Solve::UNSOLVED};

    }

}
