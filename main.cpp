#include <fstream>
#include <unordered_map>
#include <iostream>
#include <cassert>
#include <chrono>
#include <cmath>

namespace
{

    template <typename T,
              std::size_t N,
              bool MINIMUM = false>
    class HiScore
    {
        std::size_t m_length {};
        std::array<T, N> m_keys {};
        std::array<int, N> m_values {};
    public:
        void add(T key, int value)
        {
            std::size_t i {0uz};
            while (i < m_length)
            {
                if (MINIMUM)
                {
                    if (value < m_values[i])
                    {
                        std::swap(key, m_keys[i]);
                        std::swap(value, m_values[i]);
                    }
                }
                else
                {
                    if (value > m_values[i])
                    {
                        std::swap(key, m_keys[i]);
                        std::swap(value, m_values[i]);
                    }
                }
                i++;
            }
            if (i < N)
            {
                m_keys[i] = key;
                m_values[i] = value;
                m_length++;
            }
        }
        [[nodiscard]] int key_product()
        {
            int product {1};
            for (std::size_t i {0uz}; i < m_length; i++)
            {
                product *= m_keys[i];
            }
            return product;
        }
    };

    constexpr int NUMBER_LOWER {100};
    constexpr int NUMBER_BOUND {1000};

    using Counter = std::array<int, NUMBER_BOUND>;

    std::pair<int, int> solve()
    {
        auto file = std::fstream{"input01.txt"};
        auto counter = Counter{};
        int number;
        while (file >> number)
        {
            counter[number]++;
        }
        HiScore<int, 3> highest_counts{};
        HiScore<int, 3, true> lowest_counts{};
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

int main()
{

    std::cout << "Advent of Code 2026" << std::endl;
    std::cout << "Day 1 - Dusty Shed" << std::endl;

    auto [part1, part2] = solve();

    std::cout << "Part 1: " << part1 << std::endl;
    assert(51261734 == part1);

    std::cout << "Part 2: " << part2 << std::endl;
    assert(317759715 == part2);
    std::cout << "Time Taken: " << std::flush;

    std::cout << benchmark(30, 1000) << " μs" << std::endl;

}
