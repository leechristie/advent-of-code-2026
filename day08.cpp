#include "day08.hpp"

#include <cassert>
#include <numeric>
#include <string>
#include <utility>

#include "input.hpp"

namespace
{

    std::uint64_t triangle(const std::uint64_t x)
    {
        return x * (x + 1) / 2;
    }

    // solves floor((sqrt(8 * y + 1) - 1) / 2)
    std::uint64_t i_triangle_root(const std::uint64_t y)
    {
        if (y == 0)
        {
            return 0;
        }
        std::uint64_t x = 1;
        while (triangle(x) < y)
        {
            x *= 2;
            assert(previous_x * 2 == x);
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

    char password_character_at_index(const std::string_view& seed, const std::uint64_t index)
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
        const std::string_view& seed,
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

namespace Day08
{

    std::pair<std::string, std::string> solve(Input::PuzzleInput& input)
    {

        input.next(' ');
        const std::string_view seed = input.next_line().value();

        input.next(' ');
        input.next(' ');
        const uint64_t password_start = input.read_int('\n', 0);

        input.next(' ');
        input.next(' ');
        const uint64_t password_length = input.read_int('\n', 0);

        std::string part1 = find_password(seed, password_start, password_length);
        std::string part2 = find_password(seed, 100000000000000 + password_start, password_length);

        return {std::move(part1), std::move(part2)};

    }

}

