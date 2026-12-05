#include "day05.hpp"

#include <cassert>
#include <unordered_set>
#include <utility>
#include <vector>

#include "input.hpp"
#include "solve.hpp"

namespace
{

    using value_t = std::uint32_t;
    using instruction_t = std::uint8_t;

    instruction_t parse_instruction([[maybe_unused]] const std::string_view& instruction_str) {

        // [0->0] to [9->9] (100 instructions) encode DEC 000 to DEC 099
        // [0] to [9] (10 instructions)        encode DEC 100 to DEC 109
        // [*0] to [*9] (10 instructions)      encode DEC 110 to DEC 119
        // [bksp] (1 instruction)              encode DEC 120
        // [/1] to [/9] (9 instructions)       encode DEC 121 to DEC 129
        // [oct] (1 instruction)               encode DEC 130
        //
        // total instructions: 131 (DEC 000 to 130)

        auto iter = instruction_str.begin();
        assert(*iter == '[');
        ++iter;

        if (*iter == '*')
        {
            ++iter;
            const instruction_t digit = *iter - static_cast<instruction_t>('0');
            assert(digit < 10);
            assert(iter[1] == ']');
            return static_cast<instruction_t>(110) + digit;
        }
        if (*iter == '/')
        {
            ++iter;
            const instruction_t digit = *iter - static_cast<instruction_t>('0');
            assert(digit > 0);
            assert(digit < 10);
            assert(iter[1] == ']');
            return static_cast<instruction_t>(120) + digit;
        }
        if (*iter == 'o')
        {
            assert(instruction_str == "[oct]");
            return 130;
        }
        if (*iter == 'b')
        {
            assert(instruction_str == "[bksp]");
            return 120;
        }
        const instruction_t digit = *iter - static_cast<instruction_t>('0');
        if (*(++iter) == '-')
        {
            ++iter;
            assert(*iter == '>');
            ++iter;
            const instruction_t digit2 = *iter - static_cast<instruction_t>('0');
            assert(iter[1] == ']');
            return digit * static_cast<instruction_t>(10) + digit2;
        }
        assert(digit < 10);
        assert(*iter == ']');
        return static_cast<instruction_t>(100) + digit;
    }

    std::vector<instruction_t> parse_all_buttons(Input::PuzzleInput& input)
    {

        std::vector<instruction_t> buttons {};

        for (std::optional<std::string_view> token = input.next(' ');
             token.has_value();
             token = input.next(' '))
        {
            const std::string_view& instruction_str = token.value();
            const instruction_t instruction = parse_instruction(instruction_str);
            buttons.push_back(instruction);
        }
        return buttons;
    }

    value_t press_button(const value_t value,
                         [[maybe_unused]] const instruction_t instruction)
    {
        if (instruction < 100)
        {
            const instruction_t convert_to = instruction % static_cast<instruction_t>(10);
            const instruction_t convert_from = instruction / static_cast<instruction_t>(10);
            if (convert_to == convert_from)
            {
                return value;
            }
            if (convert_from == 0 && value == 0)
            {
                return convert_to;
            }
            value_t old_value = value;
            value_t new_value {};
            value_t units = 1;
            while (old_value != 0)
            {
                value_t old_digit = old_value % 10;
                if (old_digit == convert_from)
                {
                    old_digit = convert_to;
                }
                old_value /= 10;
                new_value += units * old_digit;
                units *= 10;
            }
            return new_value;
        }
        if (instruction < 110)
        {
            const instruction_t digit = instruction - static_cast<instruction_t>(100);
            assert(digit < 10);
            return value * 10 + digit;
        }
        if (instruction < 120)
        {
            const instruction_t digit = instruction - static_cast<instruction_t>(110);
            assert(digit < 10);
            return value * digit;
        }
        if (instruction < 121)
        {
            return value / 10;
        }
        if (instruction < 130)
        {
            const instruction_t digit = instruction - static_cast<instruction_t>(120);
            assert(digit > 0);
            assert(digit < 10);
            return value / digit;
        }
        if (instruction < 131)
        {
            value_t old_value = value;
            value_t new_value {};
            value_t units = 1;
            while (old_value != 0)
            {
                value_t old_digit = old_value % 8;
                old_value /= 8;
                new_value += units * old_digit;
                units *= 10;
            }
            return new_value;


        }
        return value;
    }

    void press_all_buttons_with_budget(
        const value_t value,
        const std::vector<instruction_t>& buttons,
        std::unordered_set<value_t>& seen,
        const int budget)
    {
        seen.insert(value);
        assert(value <= 9999);
        if (budget == 0)
        {
            return;
        }
        for (const instruction_t& button: buttons)
        {
            press_all_buttons_with_budget(press_button(value, button), buttons, seen, budget - 1);
        }
    }

    void press_all_buttons_forever(
        const std::vector<instruction_t>& buttons,
        std::unordered_set<value_t>& seen)
    {

        std::vector<value_t> frontier {};
        frontier.push_back(0);
        seen.insert(0);

        while (!frontier.empty())
        {

            const value_t current = frontier.back();
            frontier.pop_back();

            for (const auto& button: buttons)
            {
                const value_t next = press_button(current, button);
                if (next <= 9999)
                {
                    if (!seen.contains(next))
                    {
                        frontier.push_back(next);
                        seen.insert(next);
                    }
                }
            }

        }

    }

    int solve_part1(const std::vector<instruction_t>& buttons)
    {

        std::unordered_set<value_t> seen {};

        press_all_buttons_with_budget(0, buttons, seen, 3);

        int result {};
        for (const value_t& value: seen)
        {
            result += static_cast<int>(value);
        }
        return result;

    }

    int solve_part2(const std::vector<instruction_t>& buttons)
    {

        std::unordered_set<value_t> seen {};

        press_all_buttons_forever(buttons, seen);

        int result {};
        for (const value_t& value: seen)
        {
            result += static_cast<int>(value);
        }
        return result;

    }

}

namespace Day05
{

    std::pair<int, int> solve(Input::PuzzleInput& input)
    {

        const auto buttons = parse_all_buttons(input);

        const auto part1 = solve_part1(buttons);
        const auto part2 = solve_part2(buttons);

        return {part1, part2};

    }

}
