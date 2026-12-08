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

    [[maybe_unused]] std::uint64_t triangle(const std::uint64_t x)
    {
        return x * (x + 1) / 2;
    }

    // solves floor((sqrt(8 * y + 1) - 1) / 2)
    [[maybe_unused]] std::uint64_t i_triangle_root(const std::uint64_t y)
    {
        if (y == 0)
        {
            return 0;
        }
        std::uint64_t previous_x = 1;
        std::uint64_t x = 1;
        while (triangle(x) < y)
        {
            x *= 2;
            assert(previous_x * 2 == x);
            assert(triangle(x) > triangle(previous_x));
            previous_x = x;
        }
        if (triangle(x) == y)
        {
            return x;
        }
        std::uint64_t lower = x / 2;
        std::uint64_t bound = x;
        assert(lower < bound);
        assert(triangle(lower) < triangle(bound));
        if (lower + 1 == bound)
        {
            return lower;
        }
        assert(lower + 1 < bound);
        assert(triangle(lower) < y);
        assert(triangle(bound) > y);
        std::uint64_t mid = std::midpoint(lower, bound);
        assert(lower < mid && mid < bound);
        while (lower + 1 < bound)
        {
            if (triangle(mid) == y)
            {
                return mid;
            }
            if (triangle(mid) < y)
            {
                lower = mid;
            } else
            {
                assert(triangle(mid) > y);
                bound = mid;
            }
            mid = std::midpoint(lower, bound);
        }
        assert(lower + 1 == bound);
        return lower;
    }

    char password_character_at_index(const std::string& seed, const std::uint64_t index)
    {

        const std::uint64_t seed_length = seed.size();
        if (index < seed_length)
        {
            return seed[index];
        }

        std::uint64_t triangle_index = index - seed_length;
        std::uint64_t which_block_copy = i_triangle_root(triangle_index);
        std::uint64_t length_of_block_copy = which_block_copy + 1;
        std::uint64_t index_within_the_block_copy = triangle_index - triangle(which_block_copy);
        std::uint64_t start_index_of_block_copy = which_block_copy;
        std::uint64_t bound_index_of_block_copy = start_index_of_block_copy + length_of_block_copy;
        std::uint64_t how_many_to_count_back_from_bound = index_within_the_block_copy + 1;
        std::uint64_t final_index_in_string_to_copy = bound_index_of_block_copy - how_many_to_count_back_from_bound;

        return password_character_at_index(seed, final_index_in_string_to_copy);

    }

    std::string find_password(
        const std::string& seed,
        const std::uint64_t password_start,
        const std::uint64_t password_length)
    {
        std::string password {};
        const std::uint64_t password_start_index = password_start - 1;
        for (std::size_t i = password_start_index; i < password_start_index + password_length; i++)
        {
            password += password_character_at_index(seed, i);
        }
        return password;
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

    // std::cout << std::endl << "Day 8 - Word Pass" << std::endl;
    // part1("abcde", 60 - 1, 8);
    // part1("vpfbcgqd", 1400 - 1, 16); // CORRECT: "dqgcpfcbfqgcbvdq"
    // std::cout << std::endl;

    std::cout << "Example: " << find_password("abcde", 60, 8) << std::endl;
    std::cout << "Part 1: " << find_password("vpfbcgqd", 1400, 16) << std::endl;
    std::cout << "Part 2: " << find_password("vpfbcgqd", 100000000000000 + 1400, 16) << std::endl;

}
