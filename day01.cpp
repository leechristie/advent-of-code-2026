#include "day01.hpp"
#include "util.hpp"

#include <utility>
#include <fstream>
#include <iostream>
#include <chrono>

namespace
{

    constexpr int NUMBER_LOWER {100};
    constexpr int NUMBER_BOUND {1000};

    using Counter = std::array<int, NUMBER_BOUND>;

    // FIXME: improve the benchmarking
    float benchmark_sample(const int samples)
    {
        for (int i = 0; i < 10; i++)
        {
            Util::do_not_optimize(Day01::solve());
        }
        const auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < samples; i++)
        {
            Util::do_not_optimize(Day01::solve());
        }
        const auto end = std::chrono::steady_clock::now();
        return static_cast<float>(std::chrono::duration_cast<std::chrono::microseconds>(end - start).count()) / static_cast<float>(samples);
    }

}

// FIXME: change Day 1 to split out the disk read
namespace Day01
{

    std::pair<int, int> solve()
    {

        // FIXME: error checking
        auto file = std::fstream{"input01.txt"};
        auto counter = Counter{};
        int number;
        while (file >> number)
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

    [[maybe_unused]] float benchmark(const int times, const int samples)
    {
        float best = NAN;
        for (int i = 0; i < times; i++)
        {
            if (const float time = benchmark_sample(samples); !(time > best))
            {
                best = time;
            }
        }
        return best;
    }

}
