#include "day01.hpp"
#include "util.hpp"

#include <utility>
#include <chrono>

namespace Input
{
    class PuzzleInput;
}

namespace
{

    constexpr int NUMBER_LOWER {100};
    constexpr int NUMBER_BOUND {1000};

    using Counter = std::array<int, NUMBER_BOUND>;

}

namespace Day01
{

    std::pair<int, int> solve(Input::PuzzleInput& input)
    {

        auto counter = Counter{};
        while (const int number = input.read_int('\n', 0))
        {
            counter[number]++;
        }
        Util::HiScore<int, 3> highest_counts{};
        Util::HiScore<int, 3, true> lowest_counts{};
        for (int i = NUMBER_LOWER; i < NUMBER_BOUND; i++)
        {
            if (counter[i] != 0)
            {
                highest_counts.add(i, counter[i]);
                lowest_counts.add(i, counter[i]);
            }
        }
        return std::pair {
            highest_counts.key_product(), lowest_counts.key_product()
        };

    }

}
