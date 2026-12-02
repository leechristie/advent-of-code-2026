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
            std::size_t i {};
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

    std::pair<int, int> solve01()
    {
        // FIXME: error checking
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

    // FIXME: split days to separate file
    std::pair<int, int> solve02()
    {

        // FIXME: error checking
        auto file = std::fstream{"input02.txt"};
        auto instructions = std::string{};

        std::array<int, 6> counts_of_instructions {};

        file >> instructions;
        int part1 {};
        for (const char& c: instructions)
        {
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

    // FIXME: improve the benchmarking
    float benchmark1_sample(const int samples)
    {
        const auto start = std::chrono::steady_clock::now();
        [[maybe_unused]] volatile int sink_second;
        [[maybe_unused]] volatile int sink_first;
        for (int i = 0; i < samples; i++)
        {
            auto temp = solve01();
            sink_second = temp.first;
            sink_first = temp.second;
        }
        const auto end = std::chrono::steady_clock::now();
        return static_cast<float>(std::chrono::duration_cast<std::chrono::microseconds>(end - start).count()) / static_cast<float>(samples);
    }

    // FIXME: improve the benchmarking
    float benchmark2_sample(const int samples)
    {
        const auto start = std::chrono::steady_clock::now();
        [[maybe_unused]] volatile int sink_second;
        [[maybe_unused]] volatile int sink_first;
        for (int i = 0; i < samples; i++)
        {
            auto temp = solve02();
            sink_second = temp.first;
            sink_first = temp.second;
        }
        const auto end = std::chrono::steady_clock::now();
        return static_cast<float>(std::chrono::duration_cast<std::chrono::microseconds>(end - start).count()) / static_cast<float>(samples);
    }

    [[maybe_unused]] float benchmark1(const int times, const int samples)
    {
        float best = NAN;
        for (int i = 0; i < times; i++)
        {
            if (const float time = benchmark1_sample(samples); !(time > best))
            {
                best = time;
            }
        }
        return best;
    }

    [[maybe_unused]] float benchmark2(const int times, const int samples)
    {
        float best = NAN;
        for (int i = 0; i < times; i++)
        {
            if (const float time = benchmark2_sample(samples); !(time > best))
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

    std::cout << std::endl << "Day 1 - Dusty Shed" << std::endl;
    auto [day1part1, day1part2] = solve01();
    std::cout << "Part 1: " << day1part1 << std::endl;
    assert(51261734 == day1part1);
    std::cout << "Part 2: " << day1part2 << std::endl;
    assert(317759715 == day1part2);

    std::cout << "Time Taken: " << std::flush;
    std::cout << benchmark1(30, 100) << " μs" << std::endl;

    std::cout << std::endl << "Day 2 - Fulminating Farmland" << std::endl;
    auto [day2part1, day2part2] = solve02();
    std::cout << "Part 1: " << day2part1 << std::endl;
    assert(3625 == day2part1);
    std::cout << "Part 2: " << day2part2 << std::endl;
    assert(6007 == day2part2);

    std::cout << "Time Taken: " << std::flush;
    std::cout << benchmark2(30, 100) << " μs" << std::endl;

}
