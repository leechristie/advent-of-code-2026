#include "day03.hpp"

#include "grid.hpp"
#include "input.hpp"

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

    Grid2D::Grid<std::size_t> compute_south_neighbour_x_lookup(const Grid2D::Grid<bool>& grid)
    {
        const std::size_t height = grid.height();
        const std::size_t width = grid.width();
        auto rv = Grid2D::Grid<std::size_t>(height, width);
        for (std::size_t x{}; x < width; x++)
        {
            auto south_neighbour_y = NO_NEIGHBOUR;
            for (std::size_t y = grid.height() - 1uz; y < grid.height(); y--)
            {
                rv.set(y, x, south_neighbour_y);
                if (grid.at(y, x)) south_neighbour_y = y;
            }
        }
        return rv;
    }

    std::pair<int, int> find_rectangles(
        const Grid2D::Grid<bool>& grid,
        const Grid2D::Grid<std::size_t>& east_neighbour_x_lookup,
        const Grid2D::Grid<std::size_t>& south_neighbour_y_lookup,
        std::size_t y,
        std::size_t x)
    {
        int squares{};
        int rects{};
        for (std::size_t east_x = east_neighbour_x_lookup.at(y, x); east_x != NO_NEIGHBOUR; east_x = east_neighbour_x_lookup.at(y, east_x))
        {
            for (std::size_t south_y = south_neighbour_y_lookup.at(y, x); south_y != NO_NEIGHBOUR; south_y = south_neighbour_y_lookup.at(south_y, x))
            {
                const bool is_rect = grid.at(south_y, east_x);
                [[maybe_unused]] bool is_square = false;
                if (is_rect)
                {
                    rects++;
                    is_square = south_y - y == east_x - x;
                    if (is_square)
                    {
                        squares++;
                    }
                }
                // if (is_rect) {
                    // std::cout << "    SW (y=" << south_y << ", x=" << x << ") / NE (y=" << y << ", x=" << east_x << ") rect?" << (is_rect ? "true" : "false") << " square?" << (is_square? "true" : "false") << std::endl;
                // }
            }
        }
        return {squares, rects};
    }


}

namespace Day03
{

    void solve(const Input::PuzzleInput& input)
    {

        // load the grid from the input
        auto grid = Grid2D::Grid<bool>(input, GRID_INPUT_PATTERN);
        const std::size_t height = grid.height();
        const std::size_t width = grid.width();

        // print all the things
        std::cout << "height = " << height << std::endl;
        std::cout << "width = " << width << std::endl;
        // std::cout << "grid (raw):" << std::endl;
        // std::cout << grid;
        std::cout << "grid (via GridPrinter):" << std::endl;
        const auto printer = Grid2D::GridPrinter(&grid, GRID_INPUT_PATTERN, ' ');
        std::cout << printer;

        // find the neighbour x-coordinates
        auto east_neighbour_x_lookup = compute_east_neighbour_x_lookup(grid);
        auto south_neighbour_x_lookup = compute_south_neighbour_x_lookup(grid);

        // print all the things
        // const auto east_printer = Grid2D::GridPrinter(&east_neighbour_x_lookup, "0123456789", '.');
        // std::cout << "east_neighbour_x_lookup (raw):" << std::endl;
        // std::cout << east_printer;
        // const auto south_printer = Grid2D::GridPrinter(&south_neighbour_x_lookup, "0123456789", '.');
        // std::cout << "south_neighbour_x_lookup (raw):" << std::endl;
        // std::cout << south_printer;

        // get the positions of all the trees
        auto all_trees = grid.find_all(TREE);

        // check for rectangles
        int num_squares{};
        [[maybe_unused]] int num_rects{};
        for (const auto& position: all_trees)
        {
            const auto [y, x] = position;
            // std::cout << "considering north-west tree at location (y=" << y << ", x=" << x << ") ..." << std::endl;
            auto [squares, rects] = find_rectangles(grid, east_neighbour_x_lookup, south_neighbour_x_lookup, y, x);
            num_squares += squares;
            num_rects += rects;
            // std::cout << "found " << squares << " squares with this north-west tree." << std::endl;
            // std::cout << "found " << rects << " rectangles with this north-west tree." << std::endl;
            // std::cout << std::endl;
        }
        // std::cout << std::endl << "total squares = " << num_squares << std::endl;
        // std::cout << std::endl << "total rects = " << num_rects << std::endl;

        std::cout << "Part 1: " << num_squares << std::endl;

    }

}
