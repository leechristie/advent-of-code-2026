#include "day06.hpp"

#include <unordered_set>
#include <utility>
#include <vector>

#include "input.hpp"
#include "solve.hpp"

namespace
{

    using light_t = std::uint16_t;

    std::size_t isqrt(std::size_t square)
    {
        std::size_t min {};
        std::size_t max = square;
        while (min < max)
        {
            const std::size_t mid = (max + min) / 2;
            if (mid * mid == square)
            {
                return mid;
            }
            if (mid * mid < square)
            {
                min = mid + 1;
            } else
            {
                assert(mid * mid > square);
                max = mid - 1;
            }
        }
        throw std::runtime_error("unable to find isqrt");
    }

    class  Instruction
    {
        light_t m_id {};
        std::vector<light_t> m_wires {};

    public:

        [[maybe_unused]] [[nodiscard]] const light_t& id() const &
        {
            return m_id;
        }

        [[maybe_unused]] [[nodiscard]] const std::vector<light_t>& wires() const &
        {
            return m_wires;
        }

        explicit Instruction(const std::string_view& line)
        {
            m_wires.reserve(4);
            light_t current_integer {};
            for (const char& c: line)
            {
                if (c == '-')
                {
                    m_id = current_integer;
                    current_integer = 0;
                } else if (c == ',')
                {
                    m_wires.push_back(current_integer);
                    current_integer = 0;
                } else
                {
                    assert(c >= '0' && c <= '9');
                    current_integer *= 10;
                    current_integer += static_cast<light_t>(c - '0');
                }
            }
            m_wires.push_back(current_integer);

        }

        [[maybe_unused]] friend std::ostream& operator<<(std::ostream& os, const Instruction& instruction)
        {

            os << instruction.m_id << " -> ";
            bool first = true;
            for (const auto& wire: instruction.m_wires)
            {
                if (!first)
                {
                    os << ", ";
                }
                os << wire;
                first = false;
            }

            return os;

        }
    };

    std::vector<Instruction> parse_instructions(Input::PuzzleInput& input)
    {
        std::vector<Instruction> instructions {};
        for (auto line = input.next_line(); line.has_value(); line = input.next_line())
        {
            instructions.emplace_back(line.value());
        }
        return instructions;
    }

    std::unordered_set<light_t> find_id_unordered_set(const std::vector<Instruction>& instructions)
    {
        std::unordered_set<light_t> id_set {};
        for (const Instruction& instruction: instructions)
        {
            id_set.insert(instruction.id());
            for (const light_t& wire: instruction.wires())
            {
                id_set.insert(wire);
            }
        }
        return id_set;
    }

    std::size_t count_instructed_wires(const std::vector<Instruction>& instructions, const size_t square_size)
    {
        const auto expected_wire_count = (square_size - 1) * square_size * 2;
        std::size_t count {};
        for (const Instruction& instruction: instructions)
        {
            count += instruction.wires().size();
        }
        assert(expected_wire_count == count);
        return count;
    }

    std::pair<light_t, light_t> find_id_range(const std::unordered_set<light_t>& id_unordered_set)
    {
        int minimum = -1;
        int maximum = -1;
        for (const light_t& id: id_unordered_set)
        {
            if (minimum == -1 || static_cast<int>(id) < minimum)
            {
                minimum = static_cast<int>(id);
            }
            if (maximum == -1 || static_cast<int>(id) > maximum)
            {
                maximum = static_cast<int>(id);
            }
        }
        return {minimum, maximum};
    }

    struct Neighbours
    {
        std::array<light_t, 4> neighbours {};
        int num_neighbours {};
    };

    std::vector<bool> generate_light_exists_bool(const std::unordered_set<light_t>& id_unordered_set, const light_t& id_max)
    {
        std::vector<bool> light_exists {};
        light_exists.resize(id_max + 1);
        for (const auto id: id_unordered_set)
        {
            light_exists[id] = true;
        }
        return light_exists;
    }

    std::vector<Neighbours> generate_light_neighbours(const std::vector<Instruction>& instructions, const light_t& id_max)
    {
        std::vector<Neighbours> light_neighbours {};
        light_neighbours.resize(id_max + 1);
        for (const Instruction& instruction: instructions)
        {
            const light_t& id = instruction.id();
            for (const light_t& neighbour: instruction.wires())
            {
                light_neighbours[id].neighbours[light_neighbours[id].num_neighbours++] = neighbour;
                light_neighbours[neighbour].neighbours[light_neighbours[neighbour].num_neighbours++] = id;
                assert(light_neighbours[id].num_neighbours <= 4);
                assert(light_neighbours[neighbour].num_neighbours <= 4);
            }
        }
        return light_neighbours;
    }

    std::array<std::size_t, 3> count_num_by_shapes(const std::vector<bool>& light_exists, const std::vector<Neighbours>& light_neighbours, const light_t& id_min, const light_t& id_max, [[maybe_unused]] const std::size_t square_size)
    {
        std::size_t num_corner {};
        std::size_t num_edge {};
        std::size_t num_middle {};
        for (auto i = id_min; i <= id_max; i++)
        {
            if (light_exists[i])
            {
                const size_t num_neighbours = light_neighbours[i].num_neighbours;
                assert(num_neighbours >= 2 && num_neighbours <= 4);
                if (num_neighbours == 2)
                {
                    num_corner++;
                }
                else if (num_neighbours == 3)
                {
                    num_edge++;
                }
                else if (num_neighbours == 4)
                {
                    num_middle++;
                }
            }
        }
        assert (num_corner == 4);
        assert (num_edge == (square_size - 2) * 4);
        assert (num_middle == (square_size - 2) * (square_size - 2));
        return {num_corner, num_edge, num_middle};
    }

}

namespace Day06
{

    std::pair<int, int> solve(Input::PuzzleInput& input)
    {

        const auto instructions = parse_instructions(input);
        const auto id_unordered_set = find_id_unordered_set(instructions);
        const auto num_ids = id_unordered_set.size();
        const auto square_size = isqrt(num_ids);
        const auto [id_min, id_max] = find_id_range(id_unordered_set);
        const auto wire_count = count_instructed_wires(instructions, square_size);
        const auto light_exists = generate_light_exists_bool(id_unordered_set, id_max);
        const auto light_neighbours = generate_light_neighbours(instructions, id_max);
        const auto [num_corner, num_edge, num_middle] = count_num_by_shapes(light_exists, light_neighbours, id_min, id_max, square_size);

        std::cout << num_ids << " unique IDs" << std::endl;
        std::cout << "range from " << id_min << " to " << id_max << std::endl;
        std::cout << "square is size " << square_size << " by " << square_size << std::endl;
        std::cout << wire_count << " wires" << std::endl;
        std::cout << num_corner << " corner pieces" << std::endl;
        std::cout << num_edge << " edge pieces" << std::endl;
        std::cout << num_middle << " middle pieces" << std::endl;
        
        return {Solve::UNSOLVED, Solve::UNSOLVED};

    }

}
