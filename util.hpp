#pragma once

#include <array>
#include <cstddef>
#include <filesystem>
#include <sstream>
#include <string>

namespace Util
{

    class PuzzleInput
    {

        std::string m_input;

    public:

        explicit PuzzleInput(std::string&& input)
        {
            m_input = std::move(input);
        }

        explicit PuzzleInput(const int day)
        {
            auto filename = std::stringstream{};
            if (day < 10)
            {
                filename << "input0" << day << ".txt";
            } else
            {
                filename << "input" << day << ".txt";
            }
            const auto filename_str = filename.str();
            const auto size = std::filesystem::file_size(filename_str);
            m_input = std::string(size, '\0');
            const auto file = std::fopen(filename_str.c_str(), "rb");
            if (file == nullptr)
            {
                throw std::runtime_error("unable to open file");
            }
            const std::size_t chars_read = fread(&m_input[0], sizeof(char), size, file);
            if (chars_read != size)
            {
                throw std::runtime_error("unable to read correct number of chars");
            }
            std::fclose(file);
        }

        [[nodiscard]] std::size_t size() const
        {
            return m_input.size();
        }

        [[nodiscard]] std::string_view view() const
        {
            return m_input;
        }

        friend std::ostream& operator<<(std::ostream& os, const PuzzleInput& input)
        {
            return os << input.m_input;
        }

    };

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

}
