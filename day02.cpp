#include "day02.hpp"

#include <utility>
#include <fstream>
#include <iostream>
#include <chrono>
#include <cassert>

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

    // FIXME: improve the benchmarking
    float benchmark_sample(Util::PuzzleInput& input, const int samples)
    {
        const auto start = std::chrono::steady_clock::now();
        [[maybe_unused]] volatile int sink_second;
        [[maybe_unused]] volatile int sink_first;
        for (int i = 0; i < samples; i++)
        {
            auto temp = Day02::solve(input);
            sink_second = temp.first;
            sink_first = temp.second;
        }
        const auto end = std::chrono::steady_clock::now();
        return static_cast<float>(std::chrono::duration_cast<std::chrono::microseconds>(end - start).count()) / static_cast<float>(samples);
    }

}

namespace Day02
{

    std::pair<int, int> solve(Util::PuzzleInput& input)
    {

        auto instructions = input.view();

        std::array<int, 6> counts_of_instructions {};

        int part1 {};
        for (const char& c: instructions)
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
                        // FIXME: faster using jump by multiples
                    } while (part2 % 6 != remainder);
                }
            }
        }

        return {part1, part2};

    }

    [[maybe_unused]] float benchmark(Util::PuzzleInput& input, const int times, const int samples)
    {
        float best = NAN;
        for (int i = 0; i < times; i++)
        {
            if (const float time = benchmark_sample(input, samples); !(time > best))
            {
                best = time;
            }
        }
        return best;
    }

}