#pragma once

#include <filesystem>
#include <iostream>
#include <ostream>
#include <sstream>

namespace Input
{

    class PuzzleInput
    {

        std::string m_input;
        std::string::const_iterator m_iter;

    public:

        explicit PuzzleInput(std::string&& input)
        {
            m_input = std::move(input);
            m_iter = m_input.cbegin();
            if (m_input.empty() || m_input.cend()[-1] != '\n')
            {
                throw std::runtime_error("missing trailing new line character");
            }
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
            if (const std::size_t chars_read = fread(&m_input[0], sizeof(char), size, file);
                chars_read != size)
            {
                throw std::runtime_error("unable to read correct number of chars");
            }
            std::fclose(file);
            m_iter = m_input.cbegin();
            if (m_input.empty() || m_input.cend()[-1] != '\n')
            {
                throw std::runtime_error("missing trailing new line character");
            }
        }

        int read_int(const char term, const int sentinal)
        {
            int rv = 0;
            bool read_digit = false;
            while (true) {
                const char current = *m_iter;
                ++m_iter;
                if (current == term || current == '\0')
                {
                    break;
                }
                rv *= 10;
                rv += current - '0';
                read_digit = true;
            }

            return read_digit ? rv : sentinal;

        }

        void reset()
        {
            m_iter = m_input.cbegin();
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

        std::optional<std::string_view> next_line()
        {
            return next('\n');
        }

        std::optional<std::string_view> next(const char sep)
        {
            const auto begin = m_iter;
            while (m_iter != m_input.cend())
            {
                if (*m_iter == sep || *m_iter == '\n')
                {
                    const auto end = m_iter;
                    ++m_iter;
                    return std::string_view(begin, end);
                }
                ++m_iter;
            }
            return std::nullopt;
        }

        [[nodiscard]] std::string create_new_string_without_line_breaks() const
        {
            std::string rv {};
            rv.reserve(m_input.length());
            for (const char& c: m_input)
            {
                if (c != '\n')
                {
                    rv += c;
                }
            }
            return rv;
        }

        [[nodiscard]] std::optional<std::string_view> next_blank()
        {
            const auto begin = m_iter;
            while (m_iter < m_input.cend())
            {
                if (*m_iter == '\n')
                {
                    ++m_iter;
                    if (m_iter == m_input.cend() || *m_iter == '\n')
                    {
                        const auto end = m_iter;
                        ++m_iter;
                        return std::string_view(begin, end);
                    }
                    --m_iter;
                }
                ++m_iter;
            }
            return std::nullopt;
        }

    };

}
