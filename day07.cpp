#include "day07.hpp"

#include <unordered_map>
#include <utility>
#include "input.hpp"
#include "solve.hpp"

namespace
{

    class Instructions
    {

        std::unordered_map<std::string, int> id_lookup {};
        std::size_t num_ids {};

    public:

        void parse_line(const std::string_view& line)
        {

            auto iter = line.begin();
            while (*iter != ' ') { iter++; }
            const std::string label {std::string_view(line.begin(), iter)};

            std::cout << line << std::endl;
            std::cout << "The current item is \"" << label << "\"" << std::endl;
            std::cout << std::endl;

            id_lookup[label] = num_ids;
            ++num_ids;

        }

        explicit Instructions(Input::PuzzleInput& input)
        {
            for (auto line = input.next_line();
                 line.has_value();
                 line = input.next_line())
            {
                parse_line(line.value());
            }
        }

        ~Instructions() noexcept = default;

        Instructions() noexcept = delete;
        Instructions(Instructions&) noexcept = delete;
        Instructions(Instructions&&) noexcept = delete;
        Instructions& operator=(Instructions&) noexcept = delete;
        Instructions& operator=(Instructions&&) noexcept = delete;

    };

}

namespace Day07
{

    std::pair<int, int> solve(Input::PuzzleInput& input)
    {

        const Instructions instructions {input};

        return {Solve::UNSOLVED, Solve::UNSOLVED};

    }

}
