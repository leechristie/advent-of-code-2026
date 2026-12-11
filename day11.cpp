#include "day11.hpp"

#include <unordered_set>
#include <utility>
#include <vector>

#include "input.hpp"
#include "solve.hpp"

namespace
{

    enum ConditionOperator : std::uint8_t
    {
        NO_CONDITION,
        GREATER_THAN,
        LESS_THAN
    };

    class Instruction
    {

        bool m_negate_accumulator;
        std::int64_t m_arithmetic_operand;
        ConditionOperator m_condition_operator;
        std::int64_t m_condition_operand;

    public:

        Instruction(const std::string_view& line)
        {
            auto iter = line.begin();
            assert(iter[0] == 'a');
            assert(iter[1] == 'c');
            assert(iter[2] == 'c');
            assert(iter[3] == ' ');
            assert(iter[4] == '=');
            assert(iter[5] == ' ');
            iter += 6;
            if (*iter == 'a')
            {
                assert(iter[1] == 'c');
                assert(iter[2] == 'c');
                assert(iter[3] == ' ');
                assert(iter[4] == '+');
                assert(iter[5] == ' ');
                iter += 6;
                const bool negative = *iter == '-';
                if (negative)
                {
                    iter++;
                }
                std::int64_t arithmetic_operand = 0;
                while (iter != line.end() && *iter != ' ')
                {
                    assert('0' <= *iter && *iter <= '9');
                    arithmetic_operand *= 10;
                    arithmetic_operand += (*iter - '0');
                    ++iter;
                }
                if (negative)
                {
                    arithmetic_operand = -arithmetic_operand;
                }
                m_negate_accumulator = false;
                m_arithmetic_operand = arithmetic_operand;
            }
            else
            {
                assert(*iter == '-' || ('0' <= *iter && '0' <= *iter));
                const bool negative = *iter == '-';
                if (negative)
                {
                    iter++;
                }
                std::int64_t arithmetic_operand = 0;
                while (iter != line.end() && *iter != ' ')
                {
                    assert('0' <= *iter && *iter <= '9');
                    arithmetic_operand *= 10;
                    arithmetic_operand += (*iter - '0');
                    ++iter;
                }
                if (negative)
                {
                    arithmetic_operand = -arithmetic_operand;
                }
                assert(iter[0] == ' ');
                assert(iter[1] == '-');
                assert(iter[2] == ' ');
                assert(iter[3] == 'a');
                assert(iter[4] == 'c');
                assert(iter[5] == 'c');
                iter += 6;
                m_negate_accumulator = true;
                m_arithmetic_operand = arithmetic_operand;
            }
            if (iter < line.end())
            {
                assert(iter[0] == ' ');
                assert(iter[1] == 'i');
                assert(iter[2] == 'f');
                assert(iter[3] == ' ');
                assert(iter[4] == 'a');
                assert(iter[5] == 'c');
                assert(iter[6] == 'c');
                assert(iter[7] == ' ');
                iter += 8;
                if (*iter == '>')
                {
                    assert(iter[1] == ' ');
                    iter += 2;
                    m_condition_operator = GREATER_THAN;
                } else
                {
                    assert(iter[0] == '<');
                    assert(iter[1] == ' ');
                    iter += 2;
                    m_condition_operator = LESS_THAN;
                }
                assert(*iter == '-' || ('0' <= *iter && '0' <= *iter));
                const bool negative = *iter == '-';
                if (negative)
                {
                    iter++;
                }
                std::int64_t condition_operand = 0;
                while (iter != line.end() && *iter != ' ')
                {
                    assert('0' <= *iter && *iter <= '9');
                    condition_operand *= 10;
                    condition_operand += (*iter - '0');
                    ++iter;
                }
                if (negative)
                {
                    condition_operand = -condition_operand;
                }
                m_condition_operand = condition_operand;
            } else
            {
                m_condition_operator = NO_CONDITION;
                m_condition_operand = 0;
            }
            assert(iter == line.end());
        }

        void forward(std::int64_t& acc) const
        {
            if (m_condition_operator == GREATER_THAN)
            {
                if (acc <= m_condition_operand)
                {
                    return;
                }
            } else if (m_condition_operator == LESS_THAN)
            {
                if (acc >= m_condition_operand)
                {
                    return;
                }
            } else
            {
                assert(m_condition_operator == NO_CONDITION);
            }
            if (m_negate_accumulator)
            {
                acc = m_arithmetic_operand - acc;
            } else
            {
                acc += m_arithmetic_operand;
            }
        }

        void backward(const std::unordered_set<std::int64_t>& outputs,
                      [[maybe_unused]] std::unordered_set<std::int64_t>& inputs) const
        {
            for (const auto& y: outputs)
            {
                if (m_negate_accumulator)
                {
                    if (m_condition_operator == LESS_THAN)
                    {
                        if (y >= m_condition_operand)
                        {
                            inputs.insert(y);
                        }
                        if (y > m_arithmetic_operand - m_condition_operand)
                        {
                            inputs.insert(m_arithmetic_operand - y);
                        }
                    } else if (m_condition_operator == GREATER_THAN)
                    {
                        if (y <= m_condition_operand)
                        {
                            inputs.insert(y);
                        }
                        if (y < m_arithmetic_operand - m_condition_operand)
                        {
                            inputs.insert(m_arithmetic_operand - y);
                        }
                    } else
                    {
                        assert(m_condition_operator == NO_CONDITION);
                        inputs.insert(m_arithmetic_operand - y);
                    }
                } else
                {
                    if (m_condition_operator == LESS_THAN)
                    {
                        if (y >= m_condition_operand)
                        {
                            inputs.insert(y);
                        }
                        if (y < m_condition_operand + m_arithmetic_operand)
                        {
                            inputs.insert(y - m_arithmetic_operand);
                        }
                    } else if (m_condition_operator == GREATER_THAN)
                    {
                        if (y <= m_condition_operand)
                        {
                            inputs.insert(y);
                        }
                        if (y > m_condition_operand + m_arithmetic_operand)
                        {
                            inputs.insert(y - m_arithmetic_operand);
                        }
                    } else
                    {
                        assert(m_condition_operator == NO_CONDITION);
                        inputs.insert(y - m_arithmetic_operand);
                    }
                }
            }
        }
    };

    class Program
    {

        std::vector<Instruction> m_instructions;

    public:

        explicit Program(Input::PuzzleInput& input)
        {
            for (auto line = input.next_line(); line.has_value(); line = input.next_line())
            {
                m_instructions.emplace_back(line.value());
            }
        }

        [[nodiscard]] std::int64_t forward(const std::int64_t input) const
        {
            std::int64_t acc = input;
            for (const auto& instruction: m_instructions)
            {
                instruction.forward(acc);
            }
            return acc;
        }

        [[nodiscard]] std::unordered_set<std::int64_t> backward(const std::int64_t output) const
        {
            std::unordered_set<std::int64_t> result {};
            std::unordered_set<std::int64_t> current {};
            if (m_instructions.empty())
            {
                result.insert(output);
            } else
            {
                current.insert(output);
                assert(m_instructions.size() <= static_cast<std::size_t>(std::numeric_limits<int>::max()));
                for (int i = static_cast<int>(m_instructions.size()) - 1; i >= 0; i--)
                {
                    m_instructions[i].backward(current, result);
                    std::cout << "processed layer id " << i << ", inputs = " << result.size() << std::endl;
                    if (i != 0)
                    {
                        std::swap(current, result);
                        result.clear();
                    }
                }
            }
            return result;
        }

    };

}

namespace Day11
{

    std::pair<std::int64_t, int> solve(Input::PuzzleInput& input)
    {

        const auto program = Program(input);

        std::int64_t part1 = program.forward(2026);

        std::int64_t part2 = static_cast<std::int64_t>(program.backward(2026).size());

        std::cout << "Part 1: " << part1 << std::endl;
        std::cout << "Part 2: " << part2 << std::endl;

        return {part1, part2};

    }

}
