#include "day04.hpp"

#include <utility>
#include <vector>

#include "input.hpp"
#include "solve.hpp"

namespace
{

    constexpr std::size_t MAX_LINE_LENGTH = 6;

    class BarcodeBuffer
    {

        [[maybe_unused]] std::vector<char> m_data {};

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

        BarcodeBuffer(const std::size_t max_length)
        {
            m_data.resize(max_length);
            reset(max_length);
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

        BarcodeBuffer buffer {MAX_LINE_LENGTH};
        int part1 {};
        for (auto line = input.next_line(); line.has_value(); line = input.next_line())
        {
            const auto& value = line.value();
            const std::size_t minimum_length = buffer.try_wrap(value);
            part1 += static_cast<int>(minimum_length);
        }

        const std::string without_line_breaks = input.create_new_string_without_line_breaks();
        BarcodeBuffer large_buffer {without_line_breaks.length()};
        int part2 = static_cast<int>(large_buffer.try_wrap(without_line_breaks));

        return {part1, part2};

    }

}
