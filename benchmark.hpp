#pragma once

#include <cassert>

#include "util.hpp"
#include "input.hpp"

namespace Benchmark
{

    template <typename Solver, typename Part1>
    float benchmark_sample(Solver solver, Input::PuzzleInput& input, const int samples, [[maybe_unused]] const Part1 expected1)
    {

        for (int i = 0; i < 10; i++)
        {
            Util::do_not_optimize(input);
            input.reset();
            auto actual = solver(input);
            assert(actual.first == expected1);
            Util::do_not_optimize(actual);
        }

        asm volatile("" ::: "memory");
        const auto start = std::chrono::steady_clock::now();
        asm volatile("" ::: "memory");

        for (int i = 0; i < samples; i++)
        {
            Util::do_not_optimize(input);
            input.reset();
            Util::do_not_optimize(solver(input));
        }

        asm volatile("" ::: "memory");
        const auto end = std::chrono::steady_clock::now();
        asm volatile("" ::: "memory");

        const std::chrono::duration<float, std::micro> elapsed = end - start;
        return elapsed.count() / static_cast<float>(samples);

    }

    template <typename Solver, typename Part1, typename Part2>
    float benchmark_sample(Solver solver, Input::PuzzleInput& input, const int samples, [[maybe_unused]] const Part1 expected1, [[maybe_unused]] const Part2 expected2)
    {

        for (int i = 0; i < 10; i++)
        {
            Util::do_not_optimize(input);
            input.reset();
            auto actual = solver(input);
            assert(actual.first == expected1);
            assert(actual.second == expected2);
            Util::do_not_optimize(actual);
        }

        asm volatile("" ::: "memory");
        const auto start = std::chrono::steady_clock::now();
        asm volatile("" ::: "memory");

        for (int i = 0; i < samples; i++)
        {
            Util::do_not_optimize(input);
            input.reset();
            Util::do_not_optimize(solver(input));
        }

        asm volatile("" ::: "memory");
        const auto end = std::chrono::steady_clock::now();
        asm volatile("" ::: "memory");

        const std::chrono::duration<float, std::micro> elapsed = end - start;
        return elapsed.count() / static_cast<float>(samples);

    }

    template <typename Solver, typename Part1>
    [[maybe_unused]] void benchmark(Solver solver, Input::PuzzleInput& input, const Part1 expected1)
    {
        constexpr int times = 10;
        std::cout << "Time Taken: " << std::flush;
        float best = NAN;
        for (int i = 0; i < times; i++)
        {
            constexpr int samples = 100;
            if (const float time = benchmark_sample(solver, input, samples, expected1); !(time > best))
            {
                best = time;
            }
        }
        std::cout << best << " μs" << std::endl;
    }

    template <typename Solver, typename Part1, typename Part2>
    [[maybe_unused]] void benchmark(Solver solver, Input::PuzzleInput& input, const Part1 expected1, const Part2 expected2)
    {
        constexpr int times = 10;
        std::cout << "Time Taken: " << std::flush;
        float best = NAN;
        for (int i = 0; i < times; i++)
        {
            constexpr int samples = 100;
            if (const float time = benchmark_sample(solver, input, samples, expected1, expected2); !(time > best))
            {
                best = time;
            }
        }
        std::cout << best << " μs" << std::endl;
    }

}
