#include "day04.hpp"

#include <utility>

#include "input.hpp"
#include "solve.hpp"

namespace
{

    constexpr std::size_t MAX_LINE_LENGTH = 6;

    class BarcodeBuffer
    {

        [[maybe_unused]] std::array<char, MAX_LINE_LENGTH> m_data {};

        bool try_wrap(const std::string_view& barcode, const std::size_t width)
        {
            std::size_t buffer_position {};
            for (const char& color: barcode)
            {
                if (m_data[buffer_position] != '?'
                    && color != '?'
                    && m_data[buffer_position] != color)
                {
                    return false;
                }
                if (color != '?')
                {
                    m_data[buffer_position] = color;
                }
                buffer_position++;
                if (buffer_position >= width)
                {
                    buffer_position = 0uz;
                }
            }
            return true;
        }

        [[maybe_unused]] void reset(const std::size_t width)
        {
            for (std::size_t i{}; i < width; i++)
            {
                m_data[i] = '?';
            }
        }

    public:

        BarcodeBuffer()
        {
            reset(MAX_LINE_LENGTH);
        }

        std::size_t try_wrap(const std::string_view& barcode)
        {
            const size_t max_width = barcode.length();
            assert(max_width <= MAX_LINE_LENGTH);
            for (std::size_t width {1uz}; width <= max_width; width++)
            {
                reset(width);
                if (try_wrap(barcode, width))
                {
                    reset(width);
                    return width;
                }
            }
            throw std::runtime_error("filed to find wrap length for barcode");
        }

    };

}

namespace Day04
{

    std::pair<int, int> solve(Input::PuzzleInput& input)
    {

        BarcodeBuffer buffer{};

        int part1 {};
        for (auto line = input.next_line(); line.has_value(); line = input.next_line())
        {
            const auto& value = line.value();
            std::size_t minimum_length = buffer.try_wrap(value);
            part1 += static_cast<int>(minimum_length);
        }

        return {part1, Solve::UNSOLVED};

    }

}
