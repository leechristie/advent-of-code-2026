#include "day07.hpp"

#include <unordered_map>
#include <utility>
#include "input.hpp"
#include "solve.hpp"

namespace
{

    class Instructions
    {

        std::unordered_map<std::string, std::size_t> m_id_lookup;

    public:

        void parse_line(const std::string_view& line)
        {

            auto iter = line.begin();
            while (*iter != ' ') { iter++; }
            const std::string label {std::string_view(line.begin(), iter)};

            std::cout << line << std::endl;
            std::cout << "The current item is \"" << label << "\"" << std::endl;
            std::cout << std::endl;

            m_id_lookup.try_emplace(label, m_id_lookup.size());

        }

        explicit Instructions(Input::PuzzleInput& input)
        {
            for (auto line = input.next_line();
                 line.has_value();
                 line = input.next_line())
            {
                parse_line(line.value());
            }
            std::cout << std::endl;
            for (const auto& entry: m_id_lookup)
            {
                std::cout << entry.first << ": " << entry.second << std::endl;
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
