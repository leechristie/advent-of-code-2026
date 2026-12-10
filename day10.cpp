#include "day10.hpp"

#include <utility>
#include <iostream>
#include <queue>
#include <vector>

#include "grid.hpp"
#include "input.hpp"
#include "solve.hpp"

namespace
{

    using Point = std::pair<std::size_t, std::size_t>;

    int breadth_first_search(
        const Grid2D::Grid<bool>& grid,
        const Point& root,
        const Point& goal,
        Grid2D::Grid<int>& distances)
    {

        auto queue = std::deque<Point>();
        distances.set(root.first, root.second, 0);
        queue.push_back(root);
        if (root == goal)
        {
            return 0;
        }

        while (!queue.empty())
        {
            const auto [y, x] = queue.front();
            queue.pop_front();
            const int distance = distances.at(y, x);
            if (grid.at(y-1, x) == false && distances.at(y-1, x) == -1)
            {
                distances.set(y-1, x, distance + 1);
                if (goal.first == y-1 && goal.second == x)
                {
                    return distance + 1;
                }
                queue.emplace_back(y-1, x);
            }
            if (grid.at(y+1, x) == false && distances.at(y+1, x) == -1)
            {
                distances.set(y+1, x, distance + 1);
                if (goal.first == y+1 && goal.second == x)
                {
                    return distance + 1;
                }
                queue.emplace_back(y+1, x);
            }
            if (grid.at(y, x-1) == false && distances.at(y, x-1) == -1)
            {
                distances.set(y, x-1, distance + 1);
                if (goal.first == y && goal.second == x-1)
                {
                    return distance + 1;
                }
                queue.emplace_back(y, x-1);
            }
            if (grid.at(y, x+1) == false && distances.at(y, x+1) == -1)
            {
                distances.set(y, x+1, distance + 1);
                if (goal.first == y && goal.second == x+1)
                {
                    return distance + 1;
                }
                queue.emplace_back(y, x+1);
            }
        }

        return -1;

    }

    [[nodiscard]] long process_maze(const std::string_view& maze_string)
    {

        const auto char_maze = Grid2D::Grid<char>(maze_string);

        std::vector<Point> shelters {};
        std::vector<Point> robots {};

        shelters = char_maze.locations_of('S');
        robots = char_maze.locations_of('@');
        assert(shelters.size() == robots.size());
        const std::size_t num_sub_mazes = shelters.size();

        auto bool_maze = char_maze.convert<bool>(std::vector{'.', '#'});

        auto distances = Grid2D::Grid(bool_maze.height(), bool_maze.width(), -1);

        long total_distance = 0;
        for (std::size_t i {}; i < num_sub_mazes; i++)
        {
            total_distance += breadth_first_search(bool_maze, robots[i], shelters[i], distances);
        }

        return total_distance;

    }

}

namespace Day10
{

    std::pair<long, int> solve(Input::PuzzleInput& input)
    {

        auto block = input.next_blank();
        long part1 = 1;
        while (block.has_value())
        {
            const long distance = process_maze(block.value());
            part1 *= distance;
            block = input.next_blank();
        }

        return {part1, Solve::UNSOLVED};

    }

}
