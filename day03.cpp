#include "day03.hpp"

#include "grid.hpp"
#include "input.hpp"
#include "solve.hpp"

namespace
{

    [[maybe_unused]] constexpr auto NO_TREE = 0;
    [[maybe_unused]] constexpr auto TREE = 1;
    [[maybe_unused]] constexpr auto GRID_INPUT_PATTERN = ".#";
    [[maybe_unused]] constexpr auto NO_NEIGHBOUR = std::numeric_limits<std::size_t>::max();

    Grid2D::Grid<std::size_t> compute_east_neighbour_x_lookup(const Grid2D::Grid<bool>& grid)
    {
        const std::size_t height = grid.height();
        const std::size_t width = grid.width();
        auto rv = Grid2D::Grid<std::size_t>(height, width);
        for (std::size_t y{}; y < height; y++)
        {
            auto east_neighbour_x = NO_NEIGHBOUR;
            for (std::size_t x = grid.width() - 1uz; x < grid.width(); x--)
            {
                rv.set(y, x, east_neighbour_x);
                if (grid.at(y, x)) east_neighbour_x = x;
            }
        }
        return rv;
    }

    int find_aligned_squares(
        const Grid2D::Grid<bool>& grid,
        const Grid2D::Grid<std::size_t>& east_neighbour_x_lookup,
        std::size_t y,
        std::size_t x)
    {
        int squares{};
        for (std::size_t east_x = east_neighbour_x_lookup.at(y, x); east_x != NO_NEIGHBOUR; east_x = east_neighbour_x_lookup.at(y, east_x))
        {
            const std::size_t width = east_x - x;
            const std::size_t south_y = y + width;
            if (south_y <= grid.height())
            {
                const bool is_square = grid.at(south_y, x) && grid.at(south_y, east_x);
                if (is_square)
                {
                    squares++;
                }
            }
        }
        return squares;
    }

    void rotate_clockwise(int& dy, int& dx)
    {
        const int temp_dy = dy;
        dy = dx;
        dx = - temp_dy;
    }

}

namespace Day03
{

    std::pair<int, int> solve(const Input::PuzzleInput& input)
    {

        auto grid = Grid2D::Grid<bool>(input, GRID_INPUT_PATTERN);

        auto east_neighbour_x_lookup = compute_east_neighbour_x_lookup(grid);
        int part1{};
        auto trees = grid.find_all(TREE);
        for (const auto& position: trees)
        {
            const auto [y, x] = position;
            part1 += find_aligned_squares(grid, east_neighbour_x_lookup, y, x);
        }

        int part2 {part1};
        for (const auto& position1: trees)
        {
            const int y1 = static_cast<int>(position1.first);
            const int x1 = static_cast<int>(position1.second);
            for (const auto& position2: trees)
            {
                const int y2 = static_cast<int>(position2.first);
                const int x2 = static_cast<int>(position2.second);
                if (x2 > x1 && y2 > y1)
                {
                    int dy = y2 - y1;
                    int dx = x2 - x1;
                    rotate_clockwise(dy, dx);
                    const int y3 = y2 + dy;
                    const int x3 = x2 + dx;
                    if (grid.at_or_default(y3, x3, false))
                    {
                        rotate_clockwise(dy, dx);
                        const int y4 = y3 + dy;
                        const int x4 = x3 + dx;
                        if (grid.at_or_default(y4, x4, false))
                        {
                            part2++;
                        }
                    }
                }
            }
        }

        return {part1, part2};

    }

}
