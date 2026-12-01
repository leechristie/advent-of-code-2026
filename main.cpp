#include <fstream>
#include <unordered_map>
#include <iostream>
#include <cassert>
#include <chrono>
#include <cmath>

namespace
{

    constexpr int NUMBER_LOWER {100};
    constexpr int NUMBER_BOUND {1000};

    using Counter = std::array<int, NUMBER_BOUND>;

    int find_common(const Counter& counter, const int ignore1, const int ignore2, const int multiplier)
    {
        int common = -1;
        int count = 0;
        for (int i = NUMBER_LOWER; i < NUMBER_BOUND; i++)
        {
            if (i == ignore1 || i == ignore2)
            {
                continue;
            }
            if (counter[i] != 0 && (count == 0 || counter[i] * multiplier > count * multiplier))
            {
                common = i;
                count = counter[i];
            }
        }
        return common;
    }

    std::pair<int, int> solve()
    {
        auto file = std::fstream{"input01.txt"};
        auto counter = Counter{};
        int number;
        while (file >> number)
        {
            counter[number]++;
        }
        const int most_common = find_common(counter, -1, -1, 1);
        const int second_most_common = find_common(counter, most_common, -1, 1);
        const int third_most_common = find_common(counter, most_common, second_most_common, 1);
        const int least_common = find_common(counter, -1, -1, -1);
        const int second_least_common = find_common(counter, least_common, -1, -1);
        const int third_least_common = find_common(counter, least_common, second_least_common, -1);
        return std::pair {
            most_common * second_most_common * third_most_common,
            least_common * second_least_common * third_least_common
        };
    }

    float benchmark_sample(const int samples)
    {
        const auto start = std::chrono::system_clock::now();
        for (int i = 0; i < samples; i++)
        {
            auto [first, second] = solve();
            [[maybe_unused]] volatile int sink_second = first;
            [[maybe_unused]] volatile int sink_first = second;
        }
        const auto end = std::chrono::system_clock::now();
        return static_cast<float>(std::chrono::duration_cast<std::chrono::microseconds>(end - start).count()) / static_cast<float>(samples);
    }

    float benchmark(const int times, const int samples)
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

int main()
{

    std::cout << "Advent of Code 2026" << std::endl;
    std::cout << "Day 1 - Dusty Shed" << std::endl;

    auto [part1, part2] = solve();

    std::cout << "Part 1: " << part1 << std::endl;
    assert(186276 == part1 || 51261734 == part1);

    std::cout << "Part 2: " << part2 << std::endl;
    assert(193050 == part2 || 317759715 == part2);
    std::cout << "Time Taken: " << std::flush;

    std::cout << benchmark(100, 1000) << " μs" << std::endl;

}
