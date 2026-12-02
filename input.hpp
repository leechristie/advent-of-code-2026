#pragma once

#include <filesystem>
#include <ostream>
#include <sstream>

namespace Input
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

}
