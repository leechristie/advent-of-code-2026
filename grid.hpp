#pragma once
#include <cstddef>
#include <ostream>
#include <vector>

namespace Grid2D
{

    template <typename Type>
    class Grid
    {

        std::size_t m_height;
        std::size_t m_width;
        std::vector<Type> m_data;

    public:

        [[nodiscard]] std::size_t height() const
        {
            return m_height;
        }

        [[nodiscard]] std::size_t width() const
        {
            return m_width;
        }

        [[nodiscard]] Type at(const std::size_t y, const std::size_t x) const
        {
            return m_data[y * m_width + x];
        }

        void set(const std::size_t y, const std::size_t x, Type value)
        {
            m_data[y * m_width + x] = value;
        }

        std::vector<std::pair<std::size_t, std::size_t>> find_all(Type target)
        {
            std::vector<std::pair<std::size_t, std::size_t>> result{};

            for (std::size_t y{}; y < m_height; y++)
            {
                for (std::size_t x{}; x < m_width; x++)
                {
                    if (m_data[y * m_width + x] == target)
                    {
                        result.emplace_back(y, x);
                    }
                }
            }
            return result;
        }

        [[nodiscard]] bool at_or_default(const int y, const int x, const bool value) const
        {
            if (y < 0 || x < 0 || static_cast<std::size_t>(y) >= m_height || static_cast<std::size_t>(x) >= m_width)
            {
                return value;
            }
            return at(static_cast<std::size_t>(y), static_cast<std::size_t>(x));
        }

        template <typename ToType>
        Grid<ToType> convert() const
        {
            auto result = Grid<ToType>(m_height, m_width);
            for (std::size_t y {}; y < m_height; y++)
            {
                for (std::size_t x {}; x < m_width; x++)
                {
                    result.set(y, x, static_cast<ToType>(at(y, x)));
                }
            }
            return result;
        }

        template <typename ToType>
        Grid<ToType> convert(const std::vector<Type>& lookup) const
        {
            auto result = Grid<ToType>(m_height, m_width);
            for (std::size_t y {}; y < m_height; y++)
            {
                for (std::size_t x {}; x < m_width; x++)
                {
                    Type old_value = at(y, x);
                    ToType new_value {};
                    for (std::size_t i {}; i < lookup.size(); i++)
                    {
                        if (lookup[i] == old_value)
                        {
                            new_value = static_cast<ToType>(i);
                        }
                    }
                    result.set(y, x, new_value);
                }
            }
            return result;
        }

        std::vector<std::pair<std::size_t, std::size_t>> locations_of(const Type& needle) const
        {
            std::vector<std::pair<std::size_t, std::size_t>> result {};
            for (std::size_t y {}; y < m_height; y++)
            {
                for (std::size_t x {}; x < m_width; x++)
                {
                    if (at(y, x) == needle)
                    {
                        result.emplace_back(y, x);
                    }
                }
            }
            return result;
        }

        Grid(const std::size_t height, const std::size_t width)
        {
            m_height = height;
            m_width = width;
            m_data = std::vector<Type>{};
            m_data.resize(height * width);
        }

        Grid(const std::size_t height, const std::size_t width, const Type fill)
        {
            m_height = height;
            m_width = width;
            m_data = std::vector<Type>(height * width, fill);
        }

        Grid(const Input::PuzzleInput& input)
        {
            const auto file_size = input.size();
            const auto view = input.view();
            std::size_t width{};
            while (view[width] != '\n') { width++; }
            const std::size_t height = file_size / (width + 1);
            m_height = height;
            m_width = width;
            m_data = std::vector<Type>{};
            m_data.resize(height * width);
            std::size_t y{};
            std::size_t x{};
            for (std::size_t i{}; i < file_size; i++)
            {
                if (view[i] == '\n')
                {
                    x = 0;
                    y++;
                } else
                {
                    m_data[y * width + x] = static_cast<Type>(view[i]);
                    x++;
                }
            }
        }

        Grid(const std::string_view& view)
        {
            const auto file_size = view.size();
            std::size_t width{};
            while (view[width] != '\n') { width++; }
            const std::size_t height = file_size / (width + 1);
            m_height = height;
            m_width = width;
            m_data = std::vector<Type>{};
            m_data.resize(height * width);
            std::size_t y{};
            std::size_t x{};
            for (std::size_t i{}; i < file_size; i++)
            {
                if (view[i] == '\n')
                {
                    x = 0;
                    y++;
                } else
                {
                    m_data[y * width + x] = static_cast<Type>(view[i]);
                    x++;
                }
            }
        }

        Grid(const Input::PuzzleInput& input, const std::string_view& pattern)
        {
            const auto file_size = input.size();
            const auto view = input.view();
            std::size_t width{};
            while (view[width] != '\n') { width++; }
            const std::size_t height = file_size / (width + 1);
            m_height = height;
            m_width = width;
            m_data = std::vector<Type>{};
            m_data.resize(height * width);
            std::size_t y{};
            std::size_t x{};
            for (std::size_t i{}; i < file_size; i++)
            {
                if (view[i] == '\n')
                {
                    x = 0;
                    y++;
                } else
                {
                    auto pos = pattern.find(view[i]);
                    if (pos == std::string_view::npos)
                    {
                        throw std::runtime_error("failed to parse grid");
                    }
                    m_data[y * width + x] = static_cast<Type>(pos);
                    x++;
                }
            }
        }

        friend std::ostream& operator<<(std::ostream& os, const Grid& grid)
        {
            for (std::size_t y{}; y < grid.m_height; y++)
            {
                for (std::size_t x{}; x < grid.m_width; x++)
                {
                    if (x)
                    {
                        os << ' ';
                    }
                    const auto symbol_index_type = grid.at(y, x);
                    os << symbol_index_type;
                }
                os << std::endl;
            }
            return os;
        }

    };

    template <typename Type>
    class GridPrinter
    {

        Grid<Type> * m_grid {nullptr};
        const char * m_pattern {nullptr};
        char m_other;

    public:

        GridPrinter(Grid<Type> * grid, const char * pattern, const char other)
        {
            m_grid = grid;
            m_pattern = pattern;
            m_other = other;
        }

        friend std::ostream& operator<<(std::ostream& os, const GridPrinter& printer)
        {
            if (printer.m_grid == nullptr || printer.m_pattern == nullptr)
            {
                os << "invalid grid printer state" << std::endl;
                return os;
            }
            const std::size_t pattern_len = std::strlen(printer.m_pattern);
            for (std::size_t y{}; y < printer.m_grid->height(); y++)
            {
                for (std::size_t x{}; x < printer.m_grid->width(); x++)
                {
                    const auto symbol_index_type = printer.m_grid->at(y, x);
                    const auto symbol_index_uz = static_cast<std::size_t>(symbol_index_type);
                    if (symbol_index_uz >= pattern_len)
                    {
                        os << printer.m_other;
                    } else
                    {
                        const char symbol = printer.m_pattern[symbol_index_uz];
                        os << symbol;
                    }
                }
                os << std::endl;
            }
            return os;
        }

    };

}
